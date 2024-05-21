// SPDX-License-Identifier: GPL-2.0-only

#include "dependencyresolver.h"
#include "uri.h"
#include "repo.h"
#include "gitsource.h"
#include "str.h"
#include "sourcepackage.h"
#include "error.h"
#include <cstring>
#include <algorithm>

namespace pkt {
	extern char last_error[256];

	bool compareSourcePackages(SourcePackage* a, SourcePackage* b) {
		return a->package.package > b->package.package;
	}

	int DependencyResolver::installDependencies(const std::vector<std::string>& repos, const char* cacheDir) {
		std::vector<SourcePackage*> sourcePackages;
		for (const auto& r : repos) {
			int result = traverse(r, sourcePackages);
			switch (result) {
				case -4:
					snprintf(last_error, sizeof(last_error), "a version is required `%s`", r.c_str());
				return result;
				default:
				break;
			}
		}

		std::sort(sourcePackages.begin(), sourcePackages.end(), compareSourcePackages);
		resolve(sourcePackages);

		ISource* src = new GitSource();
		bool done = false;
		int result = 0;
		for (const auto& p : sourcePackages) {
			result = src->install(p->uri, cacheDir);
			switch (result) {
			case -2:
				break;
			case -3:
				snprintf(last_error, sizeof(last_error), "could not clone `%s`", p->uri.getUri().c_str());
				break;
			case -4:
				snprintf(last_error, sizeof(last_error), "a version is required `%s`", p->uri.getUri().c_str());
				done = true;
			default:
				break;
			}

			if (done) {
				break;
			}
		}

		for (unsigned int i = 0; i < sourcePackages.size(); ++i) {
			delete sourcePackages[i];
		}
		sourcePackages.clear();

		delete src;

		return result;
	}

	int DependencyResolver::traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages) {
		if (repo.find("@") == std::string::npos) {
			return -4;
		}
		ISource* src = new GitSource();
		SourcePackage* p = src->getSourcePackage(Uri(repo.c_str()));
		delete src;
		if (p != nullptr) {
			sourcePackages.push_back(p);

			for (const auto& d : p->package.dependencies) {
				int result = traverse(d.source, sourcePackages);
				if (result != 0) {
					return result;
				}
			}
		} else {
			fprintf(stderr, "err: could not get source for repo '%s'\n", repo.c_str());
		}
		return Error::NoError;
	}

	void DependencyResolver::resolve(const std::vector<SourcePackage*>& sourcePackages) const {
		printf("Will resolve\n");
		for (auto p : sourcePackages) {
			printf("  %s\n", p->package.package.c_str());
		}

		std::vector<Repo> repos;

		std::vector<Semver> toResolve;
		std::string last;
		SourcePackage* lastSourcePackage = nullptr;
		for (const auto& p : sourcePackages) {
			if (last != p->package.package) {
				if (last != "") {
					printf("resolving: %s\n", lastSourcePackage->package.package.c_str());
					Semver v = resolveSemver(toResolve, lastSourcePackage->refs);
					Repo r;
					r.ref = v.str();
					r.uri = Uri(String::getStringBeforeLast(lastSourcePackage->uri.getUri().c_str(), '@').c_str());
					repos.push_back(r);
				}
				last = p->package.package;
				lastSourcePackage = p;
				toResolve.clear();
			}
			toResolve.push_back(p->version);
		}
		if (toResolve.size() > 0) {
			printf("resolving: %s\n", lastSourcePackage->package.package.c_str());
			resolveSemver(toResolve, lastSourcePackage->refs);
		}

		printf("result\n");
		printf("Will clone the following\n");
		for (const auto& r : repos) {
			printf("%s#%s\n", r.uri.getUri().c_str(), r.ref.c_str());
		}
	}

	Semver DependencyResolver::resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const {
		Semver v;

		for (const auto& r : refs) {
			printf("testing ref: %s\n", r.value.c_str());
			bool found = true;
			Semver refVer;
			for (const auto& v : versions) {
				printf("ver: %s\n", v.str().c_str());
				refVer.set(r.value.c_str());
				if (v.satisfies(refVer)) {
					printf("satisfied: yes\n");
				} else {
					printf("satisfied: no\n");
					found = false;
					break;
				}
			}

			if (found) {
				v = refVer;
				printf("Found: %s\n", v.str().c_str());
				break;
			}
		}

		return v;
	}
}
