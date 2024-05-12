// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_DATABASE_H
#define PKT_DATABASE_H

#include <string>

namespace pkt {
	class Uri;
	struct Node;

	class Database {
	public:
		Database();
		~Database();

		int load(const char* path);
		int insert(const Uri& path);
		bool exists(const Uri& path);
		Node* query(const Uri& path);

	private:
		Node* mRoot;
	};
}

#endif
