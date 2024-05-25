// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_DATABASE_H
#define PAKKI_DATABASE_H

namespace pakki {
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
