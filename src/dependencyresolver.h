// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_DEPENDENCY_RESOLVER_H
#define PKT_DEPENDENCY_RESOLVER_H

#include <vector>
#include <string>
#include "semver.h"
#include "ref.h"

namespace pkt {
	struct SourcePackage;

	class DependencyResolver {
	public:
		int installDependencies(const std::vector<std::string>& repos, const char* cacheDir, const char* lockFilePath);

	private:
		int traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages);
		int resolve(const std::vector<SourcePackage*>& sourcePackages, const char* cacheDir, const char* lockFilePath) const;
		Semver resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const;
	};
}

#endif
