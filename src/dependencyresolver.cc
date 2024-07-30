// SPDX-License-Identifier: GPL-2.0-only

#include "dependencyresolver.h"
#include "uri.h"
#include "gitsource.h"
#include "str.h"
#include "logging.h"
#include "sourcepackage.h"
#include "err.h"
#include "packagelock.h"
#include <cstring>
#include <algorithm>

namespace dependicate {
	bool compareSourcePackages(SourcePackage* a, SourcePackage* b) {
		return a->package.package > b->package.package;
	}

	int DependencyResolver::installDependencies(const std::vector<std::string>& repos, const char* cacheDir, const char* lockFilePath) const {
		std::vector<SourcePackage*> sourcePackages;
		for (const auto& r : repos) {
			int result = traverse(r, sourcePackages);
			switch (result) {
				case ErrorCode::NoError:
					break;
				case ErrorCode::MissingVersion:
					snprintf(Error::last, sizeof(Error::last), "a version is required `%s´", r.c_str());
					return result;
				default:
					for (unsigned int i = 0; i < sourcePackages.size(); ++i) {
						delete sourcePackages[i];
					}
					sourcePackages.clear();
					return result;
			}
		}

		std::sort(sourcePackages.begin(), sourcePackages.end(), compareSourcePackages);
		int result = resolve(sourcePackages, cacheDir, lockFilePath);

		for (unsigned int i = 0; i < sourcePackages.size(); ++i) {
			delete sourcePackages[i];
		}
		sourcePackages.clear();

		return result;
	}

	int DependencyResolver::traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages) const {
		if (repo.find("#") == std::string::npos) {
			return ErrorCode::MissingVersion;
		}
		ISource* src = new GitSource();
		SourcePackage* p = src->getSourcePackage(Uri(repo.c_str()));
		delete src;
		if (p != nullptr) {
			sourcePackages.push_back(p);

			for (const auto& d : p->package.dependencies) {
				int result = traverse(d.source, sourcePackages);
				if (result != ErrorCode::NoError) {
					return result;
				}
			}
		} else {
			return ErrorCode::PackageNotFound;
		}
		return ErrorCode::NoError;
	}

	int DependencyResolver::resolve(const std::vector<SourcePackage*>& sourcePackages, const char* cacheDir, const char* lockFilePath) const {
		std::vector<Uri> repos;

		std::vector<Semver> toResolve;
		std::string last;
		SourcePackage* lastSourcePackage = nullptr;
		for (const auto& p : sourcePackages) {
			if (last != p->package.package) {
				if (last != "") {
					if (Logging::verbose) {
						printf("debug: resolving `%s´\n", lastSourcePackage->package.package.c_str());
					}
					Semver v = resolveSemver(toResolve, lastSourcePackage->refs);
					repos.push_back(Uri(String::getStringBeforeLast(lastSourcePackage->uri.getUri().c_str(), '#') + "#" + v.str()));
				}
				last = p->package.package;
				lastSourcePackage = p;
				toResolve.clear();
			}
			toResolve.push_back(p->version);
		}
		if (toResolve.size() > 0) {
			if (Logging::verbose) {
				printf("debug: resolving `%s´`\n", lastSourcePackage->package.package.c_str());
			}
			Semver v = resolveSemver(toResolve, lastSourcePackage->refs);
			repos.push_back(Uri(String::getStringBeforeLast(lastSourcePackage->uri.getUri().c_str(), '#') + "#" + v.str()));
		}

		int result = fetchRepos(repos, cacheDir);

		if (strlen(lockFilePath) > 0) {
			if (Logging::verbose) {
				printf("debug: writing `%s´\n", lockFilePath);
			}
			WritePackageLock(repos, lockFilePath);
		}

		return result;
	}

	int DependencyResolver::fetchRepos(const std::vector<Uri>& repos, const char* cacheDir) const {
		int result = ErrorCode::NoError;
		for (const auto& r : repos) {
			if (Logging::verbose) {
				printf("debug: fetching `%s´\n", r.getUri().c_str());
			}
			ISource* src = new GitSource();
			bool done = false;
			result = src->install(r, cacheDir);
			switch (result) {
			case ErrorCode::PackageExists:
				result = ErrorCode::NoError;
				break;
			case ErrorCode::MissingVersion:
				snprintf(Error::last, sizeof(Error::last), "a version is required `%s´", r.getUri().c_str());
				done = true;
				break;
			case ErrorCode::Clone:
				snprintf(Error::last, sizeof(Error::last), "could not clone `%s´", r.getUri().c_str());
				done = true;
				break;
			case ErrorCode::Checkout:
				snprintf(Error::last, sizeof(Error::last), "could not checkout `%s´", r.getUri().c_str());
				done = true;
				break;
			default:
				break;
			}

			delete src;

			if (done) {
				break;
			}
		}
		return result;
	}

	Semver DependencyResolver::resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const {
		Semver v;

		bool found = false;
		for (const auto& r : refs) {
			found = true;
			Semver refVer;
			for (const auto& v : versions) {
				refVer.set(r.value.c_str());
				if (v.satisfies(refVer)) {
					if (Logging::verbose) {
						printf("debug: testing `%s´ with `%s´: satisfied\n", v.str().c_str(), r.value.c_str());
					}
				} else {
					if (Logging::verbose) {
						printf("debug: testing `%s´ with `%s´: not satisfied\n", v.str().c_str(), r.value.c_str());
					}
					found = false;
					break;
				}
			}

			if (found) {
				v = refVer;
				break;
			}
		}

		if (Logging::verbose) {
			if (found) {
				printf("debug: resolved with `%s´\n", v.str().c_str());
			} else {
				printf("debug: not resolved\n");
			}
		}

		return v;
	}
}
