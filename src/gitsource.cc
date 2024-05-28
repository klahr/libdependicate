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
#include "cmdexecutor.h"
#include <git2.h>
#include <cstring>
#include <vector>
#include <filesystem>
#include "config.h"
#include <algorithm>

namespace pakki {
	int GitSource::install(const Uri& path, const char* cacheDir) {
		std::string ref = path.getFragment();
		ref.erase(std::remove(ref.begin(), ref.end(), '~'), ref.end());
		ref.erase(std::remove(ref.begin(), ref.end(), '^'), ref.end());
		std::string host = path.getHost();
		size_t at = host.find_first_of('@');
		if (at != std::string::npos) {
			host = host.substr(at + 1);
		}
		std::filesystem::path cloneDir = std::filesystem::path(cacheDir) / host / (path.getPath().substr(1) + "#" + ref);

		if (ref == "") {
			return ErrorCode::MissingVersion;
		}

		const std::string cloneUrl = String::getStringBeforeLast(path.getUri(), '#');

		if (std::filesystem::exists(cloneDir)) {
			fprintf(stdout, "pakki: found cached %s %s\n", cloneUrl.c_str(), ref.c_str());
			return ErrorCode::PackageExists;
		}

		fprintf(stdout, "pakki: downloading %s %s\n", cloneUrl.c_str(), ref.c_str());
		git_repository* repo = nullptr;
		init();
		int result = clone(&repo, cloneUrl.c_str(), cloneDir.c_str());
		shutdown();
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

	int credential_callback(git_credential** out, const char* url, const char* username_from_url, unsigned int allowed_types, void* /*payload*/) {
		if (allowed_types & GIT_CREDENTIAL_USERPASS_PLAINTEXT) {
			char command[512];
			snprintf(command, sizeof(command), "echo url=%s | git credential fill", url);

			std::stringstream result;
			if (CmdExecutor::exec(command, result) != 0) {
				if (Logging::verbose) {
					printf("debug: failed executing command: `%s´\n", command);
				}
			}

			char username[128] = {0};
			char password[128] = {0};
			char* output = new char[result.str().size()+1];
			strncpy(output, result.str().c_str(), result.str().size()+1);

			char* line = strtok(output, "\n");
			while (line) {
				if (strncmp(line, "username=", 9) == 0) {
					strcpy(username, line + 9);
				} else if (strncmp(line, "password=", 9) == 0) {
					strcpy(password, line + 9);
				}
				line = strtok(nullptr, "\n");
			}

			delete[] output;

			if (strlen(username) != 0 && strlen(password) != 0) {
				return git_credential_userpass_plaintext_new(out, username, password);
			}
		}

		if (allowed_types & GIT_CREDENTIAL_SSH_KEY) {
			const char* home = getenv("HOME");
			if (!home) {
				if (Logging::verbose) {
					printf("debug: could not get HOME environment variable\n");
				}
				return -1;
			}

			const char* keys[] = {
				"/.ssh/id_rsa",
				"/.ssh/id_dsa",
				"/.ssh/id_ecdsa",
				"/.ssh/id_ed25519",
				nullptr
			};

			char pubKeyPath[512];
			char privKeyPath[512];

			for (int i = 0; keys[i] != NULL; i++) {
				snprintf(pubKeyPath, sizeof(pubKeyPath), "%s%s.pub", home, keys[i]);
				snprintf(privKeyPath, sizeof(privKeyPath), "%s%s", home, keys[i]);
				if (std::filesystem::exists(privKeyPath)) {
					if (Logging::verbose) {
						printf("debug: will attempt key `%s´\n", privKeyPath);
					}
					int err = git_credential_ssh_key_new(out, username_from_url ? username_from_url : "git", pubKeyPath, privKeyPath, nullptr);
					if (err == 0) {
						if (Logging::verbose) {
							printf("debug: server accepts key `%s´\n", privKeyPath);
						}
						return 0;
					} else if (err == GIT_EAUTH) {
						char passphrase[128] = {0};
						printf("pakki: enter passphrase for `%s´: ", passphrase);
						if (fgets(passphrase, sizeof(passphrase), stdin)) {
							passphrase[strcspn(passphrase, "\n")] = 0;
							err = git_credential_ssh_key_new(out, username_from_url ? username_from_url : "git", pubKeyPath, privKeyPath, passphrase);
							if (err == 0) {
								return 0;
							}
						}
					}
				}
			}
		}
		return -1;
	}

	SourcePackage* GitSource::getSourcePackage(const Uri& path) {
		init();
		git_repository* repo = nullptr;
		int err = 0;
		std::string tmp = Filesystem::getTemporaryPath("pakki");
		std::string cloneUrl = String::getStringBeforeLast(path.getUri(), '#');

		if ((err = clone(&repo, cloneUrl.c_str(), tmp.c_str()))) {
			std::filesystem::remove_all(tmp);
			git_repository_free(repo);
			shutdown();
			return nullptr;
		}

		std::filesystem::path packagePath = std::filesystem::path(tmp) / "package.yaml";
		if (!std::filesystem::exists(packagePath)) {
			snprintf(Error::last, sizeof(Error::last), "missing `package.yaml´");
			std::filesystem::remove_all(tmp);
			git_repository_free(repo);
			shutdown();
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
			shutdown();
			return nullptr;
		}

		std::sort(p->refs.begin(), p->refs.end(), compareRefs);

		ReadPackage(packagePath.string().c_str(), p->package);
		if (path.getUri().find("#") != std::string::npos) {
			p->version.set(path.getFragment().c_str());
		}

		std::filesystem::remove_all(tmp);

		git_repository_free(repo);
		shutdown();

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

	int GitSource::clone(git_repository** repo, const char* repoPath, const char* cloneDir) const {
		git_clone_options opts = GIT_CLONE_OPTIONS_INIT;
		opts.checkout_opts.progress_cb = gitProgress;
		opts.fetch_opts.depth = GIT_FETCH_DEPTH_FULL; // TODO: Make shallow.
		opts.fetch_opts.callbacks.credentials = credential_callback;
		int err = git_clone(repo, repoPath, cloneDir, &opts);
		if (err != 0) {
			handleError(err);
			return ErrorCode::Clone;
		}
		return ErrorCode::NoError;
	}

	int GitSource::checkout(const char* cloneDir, const char* tag) const {
		init();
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
			shutdown();
			return ErrorCode::RevParseSingle;
		}

		git_checkout_options checkout_opts = GIT_CHECKOUT_OPTIONS_INIT;
		checkout_opts.checkout_strategy = GIT_CHECKOUT_FORCE;
		err = git_checkout_tree(repo, tagObj, &checkout_opts);
		if (err != 0) {
			git_object_free(tagObj);
			git_repository_free(repo);
			shutdown();
			return ErrorCode::Checkout;
		}

		err = git_repository_set_head_detached(repo, git_object_id(tagObj));
		if (err != 0) {
			git_object_free(tagObj);
			git_repository_free(repo);
			shutdown();
			return ErrorCode::SetHeadDetached;
		}

		git_object_free(tagObj);

		return ErrorCode::NoError;
	}

	void GitSource::handleError(int err) const {
		const git_error* e = git_error_last();
		snprintf(Error::last, sizeof(Error::last), "(%d) %s", err, e->message);
	}
	
	int GitSource::init() const {
		return git_libgit2_init();
	}

	int GitSource::shutdown() const {
		return git_libgit2_shutdown();
	}
}
