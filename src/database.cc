// SPDX-License-Identifier: GPL-2.0-only

#include "database.h"
#include "node.h"
#include "err.h"

namespace dependicate {
	Database::Database()
		: mRoot(nullptr)
	{}

	Database::~Database() {
		delete mRoot;
	}

	int Database::load(const char* /*path*/) {
		return ErrorCode::NoError;
	}
	
	int Database::insert(const Uri& /*path*/) {
		return ErrorCode::NoError;
	}

	bool Database::exists(const Uri& /*path*/) {
		return false;
	}

	Node* Database::query(const Uri& /*path*/) {
		return nullptr;
	}
}
