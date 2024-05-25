// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_FILESYSTEM_H
#define PAKKI_FILESYSTEM_H

#include <string>

namespace pakki {
	class Filesystem {
	public:
		static void expandHomeDir(std::string& path);
		static std::string getTemporaryPath(const char* prefix);
	};
}

#endif
