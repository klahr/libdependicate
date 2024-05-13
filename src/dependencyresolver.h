// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_DEPENDENCY_RESOLVER_H
#define PKT_DEPENDENCY_RESOLVER_H

#include <vector>
#include <string>

namespace pkt {
	struct Node;

	class DependencyResolver {
	public:
		DependencyResolver();
		~DependencyResolver();

		Node* getGraph(const std::vector<std::string>& repos);

	private:
		Node* traverse(const std::string& repo);

		Node* mRoot;
	};
}

#endif
