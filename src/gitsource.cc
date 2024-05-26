// SPDX-License-Identifier: GPL-2.0-only

#include "gitsource.h"
#include "uri.h"
#include "str.h"
#include "filesystem.h"
#include "package.h"
#include "sourcepackage.h"
#include "ref.h"
#include "err.h"
#include "logging.h"
#include <git2.h>
#include <cstring>
#include <vector>
#include <filesystem>
#include <algorithm>

namespace pakki {
	int GitSource::install(const Uri& path, const char* cacheDir) {
		std::string ref = path.getFragment();
		ref.erase(std::remove(ref.begin(), ref.end(), '~'), ref.end());
		ref.erase(std::remove(ref.begin(), ref.end(), '^'), ref.end());
		std::filesystem::path cloneDir = std::filesystem::path(cacheDir) / path.getHost() / (path.getPath().substr(1) + "#" + ref);

		if (ref == "") {
			return ErrorCode::MissingVersion;
		}

		const std::string repo = String::getStringBeforeLast(path.getUri(), '#');

		if (std::filesystem::exists(cloneDir)) {
			fprintf(stdout, "pakki: found cached %s %s\n", repo.c_str(), ref.c_str());
			return ErrorCode::PackageExists;
		}

		fprintf(stdout, "pakki: downloading %s %s\n", repo.c_str(), ref.c_str());
		int result = clone(repo.c_str(), cloneDir.c_str());
		if (result < 0) {
			return result;
		}
		result = checkout(cloneDir.c_str(), ref.c_str());
		if (result < 0) {
			return result;
		}

		return ErrorCode::NoError;
	}
	
	int tagCallback(const char* name, git_oid* /*oid*/, void* payload) {
		SourcePackage* p = (SourcePackage*)payload;
		Ref ref;
		ref.value = String::getStringAfterLast(name, '/');
		ref.type = Ref::Type::TAG;
		p->refs.push_back(ref);
		if (Logging::verbose) {
			printf("debug: ref: %s\n", name);
		}
		return ErrorCode::NoError;
	}

	bool compareRefs(const Ref& a, const Ref& b) {
		return a.value > b.value;
	}

	void gitProgress(const char* /*path*/, size_t completedSteps, size_t totalSteps, void* /*payload*/) {
		if (Logging::verbose) {
			printf("debug: receiving (%ld/%ld)\n", completedSteps, totalSteps);
		}
	}

	SourcePackage* GitSource::getSourcePackage(const Uri& path) {
		git_libgit2_init();
		git_repository* repo = nullptr;
		int err = 0;
		std::string tmp = Filesystem::getTemporaryPath("pakki");
		std::string cloneUrl = String::getStringBeforeLast(path.getUri(), '#');

		git_clone_options opts = GIT_CLONE_OPTIONS_INIT;
		opts.checkout_opts.progress_cb = gitProgress;
		opts.fetch_opts.depth = GIT_FETCH_DEPTH_FULL; // TODO: Make shallow.
		if ((err = git_clone(&repo, cloneUrl.c_str(), tmp.c_str(), &opts))) {
			handleError(err);
			std::filesystem::remove_all(tmp);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return nullptr;
		}

		std::filesystem::path packagePath = std::filesystem::path(tmp) / "package.yaml";
		if (!std::filesystem::exists(packagePath)) {
			snprintf(Error::last, sizeof(Error::last), "missing `package.yaml´");
			std::filesystem::remove_all(tmp);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return nullptr;
		}

		if (Logging::verbose) {
			printf("debug: getting refs for `%s´\n", cloneUrl.c_str());
		}
		SourcePackage* p = new SourcePackage();
		p->uri = path;
		if ((err = git_tag_foreach(repo, tagCallback, p))) {
			handleError(err);
			std::filesystem::remove_all(tmp);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return nullptr;
		}

		std::sort(p->refs.begin(), p->refs.end(), compareRefs);

		ReadPackage(packagePath.string().c_str(), p->package);
		if (path.getUri().find("#") != std::string::npos) {
			p->version.set(path.getFragment().c_str());
		}

		std::filesystem::remove_all(tmp);

		git_repository_free(repo);
		git_libgit2_shutdown();

		bool hasRef = false;
		for (const auto& p : p->refs) {
			std::string version = path.getFragment();
			if (!version.empty()) {
				if (version.starts_with("~") || version.starts_with("^")) {
					version = version.substr(1);
				}
			}
			if (p.value == version) {
				hasRef = true;
				break;
			}
		}

		if (!hasRef) {
			delete p;
			p = nullptr;
			snprintf(Error::last, sizeof(Error::last), "unknown version `%s´", path.getFragment().c_str());
		}

		return p;
	}

	int GitSource::clone(const char* repoPath, const char* cloneDir) const {
		git_libgit2_init();
		git_repository* repo = nullptr;

		git_clone_options opts = GIT_CLONE_OPTIONS_INIT;
		opts.checkout_opts.progress_cb = gitProgress;
		opts.fetch_opts.depth = GIT_FETCH_DEPTH_FULL; // TODO: Make shallow.
		int err = git_clone(&repo, repoPath, cloneDir, &opts);
		if (err != 0) {
			handleError(err);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return ErrorCode::Clone;
		}

		git_repository_free(repo);
		git_libgit2_shutdown();

		return ErrorCode::NoError;
	}

	int GitSource::checkout(const char* cloneDir, const char* tag) const {
		git_libgit2_init();
		git_repository* repo = nullptr;
		
		int err = git_repository_open(&repo, cloneDir);
		if (err != 0) {
			handleError(err);
			return ErrorCode::OpenRepository;
		}

		git_object* tagObj = nullptr;
		err = git_revparse_single(&tagObj, repo, ("refs/tags/" + std::string(tag)).c_str());
		if (err != 0) {
			git_repository_free(repo);
			git_libgit2_shutdown();
			return ErrorCode::RevParseSingle;
		}

		git_checkout_options checkout_opts = GIT_CHECKOUT_OPTIONS_INIT;
		checkout_opts.checkout_strategy = GIT_CHECKOUT_FORCE;
		err = git_checkout_tree(repo, tagObj, &checkout_opts);
		if (err != 0) {
			git_object_free(tagObj);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return ErrorCode::Checkout;
		}

		err = git_repository_set_head_detached(repo, git_object_id(tagObj));
		if (err != 0) {
			git_object_free(tagObj);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return ErrorCode::SetHeadDetached;
		}

		git_object_free(tagObj);

		return ErrorCode::NoError;
	}

	void GitSource::handleError(int err) const {
		const git_error* e = git_error_last();
		snprintf(Error::last, sizeof(Error::last), "(%d) %s", err, e->message);
	}
}
