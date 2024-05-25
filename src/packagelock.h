// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_PACKAGE_LOCK_H
#define PAKKI_PACKAGE_LOCK_H

#include <string>
#include <vector>
#include "uri.h"

namespace pakki {
	struct LockDependency {
		std::string source;
	};

	struct PackageLock {
		std::vector<LockDependency> dependencies;
	};

	int ReadPackageLock(const char* filename, PackageLock& pl);
	int WritePackageLock(const std::vector<Uri>& sources, const char* filename);
}

#endif
