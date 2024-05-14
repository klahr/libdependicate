// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_DEPENDENCY_RESOLVER_H
#define PKT_DEPENDENCY_RESOLVER_H

#include <vector>
#include <string>
#include "repo.h"
#include "semver.h"
#include "ref.h"

namespace pkt {
	struct Node;
	struct SourcePackage;

	class DependencyResolver {
	public:
		DependencyResolver();
		~DependencyResolver();

		Node* getGraph(const std::vector<std::string>& repos);

	private:
		void traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages);
		void resolve(const std::vector<SourcePackage*>& sourcePackages) const;
		Semver resolveSemver(const std::vector<Semver>& versions, const std::vector<Ref>& refs) const;

		Node* mRoot;
	};
}

#endif
