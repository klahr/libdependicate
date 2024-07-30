// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_DEPENDENCY_RESOLVER_H
#define DEPENDICATE_DEPENDENCY_RESOLVER_H

#include <vector>
#include <string>
#include "semver.h"
#include "ref.h"
#include "uri.h"

namespace dependicate {
	struct SourcePackage;

	class DependencyResolver {
	public:
		int installDependencies(const std::vector<std::string>& repos, const char* cacheDir, const char* lockFilePath) const;
		int fetchRepos(const std::vector<Uri>& repos, const char* cacheDir) const;

	private:
		int traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages) const;
		int resolve(const std::vector<SourcePackage*>& sourcePackages, const char* cacheDir, const char* lockFilePath) const;
		Semver resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const;
	};
}

#endif
