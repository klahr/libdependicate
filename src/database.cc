// SPDX-License-Identifier: GPL-2.0-only

#include "database.h"
#include "node.h"

namespace pkt {
	Database::Database()
		: mRoot(nullptr)
	{}

	Database::~Database() {
		delete mRoot;
	}

	int Database::load(const char* /*path*/) {
		return 0;
	}
	
	int Database::insert(const Uri& /*path*/) {
		return 0;
	}

	bool Database::exists(const Uri& /*path*/) {
		return false;
	}

	Node* Database::query(const Uri& /*path*/) {
		return nullptr;
	}
}
