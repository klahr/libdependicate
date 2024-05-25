// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_NODE_H
#define PAKKI_NODE_H

#include <string>
#include <list>

namespace pakki {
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
