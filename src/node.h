// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_NODE_H
#define PKT_NODE_H

#include <string>
#include <list>

namespace pkt {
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
