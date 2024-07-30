// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_DATABASE_H
#define DEPENDICATE_DATABASE_H

namespace dependicate {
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
