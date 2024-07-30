// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_FILESYSTEM_H
#define DEPENDICATE_FILESYSTEM_H

#include <string>

namespace dependicate {
	class Filesystem {
	public:
		static void expandHomeDir(std::string& path);
		static std::string getTemporaryPath(const char* prefix);
	};
}

#endif
