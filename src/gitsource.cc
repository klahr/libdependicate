#include "gitsource.h"
#include "uri.h"
#include "str.h"
#include "node.h"
#include "filesystem.h"
#include "package.h"
#include "sourcepackage.h"
#include <git2.h>
#include <vector>
#include <filesystem>
#include <iostream>

namespace pkt {
	int GitSource::get(const Uri& path, const char* cacheDir) {
		std::filesystem::path cloneDir = std::filesystem::path(cacheDir) / std::filesystem::path(path.getAuthority());

		if (std::filesystem::exists(cloneDir)) {
			return -2;
		}

		clone(String::getStringBeforeLast(path.getUri(), '@').c_str(), cloneDir.c_str());
		checkout(cloneDir.c_str(), String::getStringAfterLast(path.getUri(), '@').c_str());

		return 0;
	}
	
	int tagCallback(const char* name, git_oid* oid, void* payload) {
		printf("Tag: %s\n", name);
		SourcePackage* p = (SourcePackage*)payload;
		p->tags.push_back(name);
		return 0;
	}

	SourcePackage* GitSource::getSourcePackage(const Uri& path) {
		git_libgit2_init();
		git_repository* repo = nullptr;
		int err = 0;
		std::string tmp = Filesystem::getTemporaryPath("paket");

		git_clone_options opts = GIT_CLONE_OPTIONS_INIT;
		opts.fetch_opts.depth = GIT_FETCH_DEPTH_FULL; // TODO: Make shallow.
		if ((err = git_clone(&repo, path.getUri().c_str(), tmp.c_str(), &opts))) {
			handleError(err);
			return nullptr;
		}

		std::filesystem::path packagePath = std::filesystem::path(tmp) / "package.yaml";
		if (!std::filesystem::exists(packagePath)) {
			fprintf(stderr, "err: missing 'package.yaml'\n");
			return nullptr;
		}

		SourcePackage* p = new SourcePackage();
		if ((err = git_tag_foreach(repo, tagCallback, p))) {
			handleError(err);
			return nullptr;
		}

		ReadPackage(packagePath.string().c_str(), p->package);

		std::filesystem::remove_all(tmp);

		git_repository_free(repo);
		git_libgit2_shutdown();

		return p;
	}

	int GitSource::clone(const char* repoPath, const char* cloneDir) const {
		git_libgit2_init();
		git_repository* repo = nullptr;

		int err = git_clone(&repo, repoPath, cloneDir, nullptr);
		if (err != 0) {
			const git_error* e = git_error_last();
			fprintf(stderr, "err: %d: %s\n", err, e && e->message ? e->message : "Unknown");
			return -2;
		}

		git_repository_free(repo);
		git_libgit2_shutdown();

		return 0;
	}

	int GitSource::checkout(const char* cloneDir, const char* tag) const {
		git_libgit2_init();
		git_repository* repo = nullptr;
		
		if (git_repository_open(&repo, cloneDir)) {
			return -2;
		}

		git_object* tagObj = nullptr;
		if (git_revparse_single(&tagObj, repo, ("refs/tags/" + std::string(tag)).c_str())) {
			git_repository_free(repo);
			git_libgit2_shutdown();
			return -3;
		}

		git_checkout_options checkout_opts = GIT_CHECKOUT_OPTIONS_INIT;
		checkout_opts.checkout_strategy = GIT_CHECKOUT_FORCE;
		if (git_checkout_tree(repo, tagObj, &checkout_opts)) {
			git_object_free(tagObj);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return -4;
		}

		if (git_repository_set_head_detached(repo, git_object_id(tagObj))) {
			git_object_free(tagObj);
			git_repository_free(repo);
			git_libgit2_shutdown();
			return -5;
		}

		git_object_free(tagObj);

		return 0;
	}

	void GitSource::handleError(int err) const {
		const git_error *e = git_error_last();
		fprintf(stderr, "err: %s\n", e->message);
	}
}
