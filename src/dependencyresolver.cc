#include "dependencyresolver.h"
#include "uri.h"
#include "repo.h"
#include "gitsource.h"
#include "str.h"
#include "sourcepackage.h"
#include <algorithm>

namespace pkt {
	bool compareSourcePackages(SourcePackage* a, SourcePackage* b) {
		return a->package.package > b->package.package;
	}

	int DependencyResolver::getDependencies(const std::vector<std::string>& repos, const char* cacheDir) {
		std::vector<SourcePackage*> sourcePackages;
		for (auto r : repos) {
			traverse(r, sourcePackages);
		}

		std::sort(sourcePackages.begin(), sourcePackages.end(), compareSourcePackages);
		resolve(sourcePackages);

		ISource* src = new GitSource();
		for (auto p : sourcePackages) {
			printf("cloning: %s %s\n", p->package.package.c_str(), p->version.str().c_str());
			int result = src->get(p->uri, cacheDir);
			if (result < 0) {
				fprintf(stderr, "err: could not clone '%s'", p->uri.getUri().c_str());	
			}
			delete p;
		}
		delete src;
		sourcePackages.clear();

		return 0;
	}
	
	void DependencyResolver::traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages) {
		ISource* src = new GitSource();
		SourcePackage* p = src->getSourcePackage(Uri(repo.c_str()));
		sourcePackages.push_back(p);
		delete src;

		for (auto d : p->package.dependencies) {
			traverse(d.source, sourcePackages);
		}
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
		for (auto p : sourcePackages) {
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
		for (auto r : repos) {
			printf("%s#%s\n", r.uri.getUri().c_str(), r.ref.c_str());
		}
	}

	Semver DependencyResolver::resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const {
		Semver v;

		for (auto r : refs) {
			printf("testing ref: %s\n", r.value.c_str());
			bool found = true;
			Semver refVer;
			for (auto v : versions) {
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
