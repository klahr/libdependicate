// SPDX-License-Identifier: GPL-2.0-only

#include "database.h"
#include "node.h"
#include "error.h"

namespace pkt {
	Database::Database()
		: mRoot(nullptr)
	{}

	Database::~Database() {
		delete mRoot;
	}

	int Database::load(const char* /*path*/) {
		return Error::NoError;
	}
	
	int Database::insert(const Uri& /*path*/) {
		return Error::NoError;
	}

	bool Database::exists(const Uri& /*path*/) {
		return false;
	}

	Node* Database::query(const Uri& /*path*/) {
		return nullptr;
	}
}
