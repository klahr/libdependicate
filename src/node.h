// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_NODE_H
#define DEPENDICATE_NODE_H

#include <string>
#include <list>

namespace dependicate {
	struct Node {
		enum class Type {
			Root,
			Username,
			Project,
			Version
		}type;

		std::string name;
		std::list<Node*> children;
	};
}

#endif
