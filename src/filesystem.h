// SPDX-License-Identifier: GPL-2.0-only

#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <string>

namespace pkt {
	class Filesystem {
	public:
		static void expandHomeDir(std::string& path);
		static std::string getTemporaryPath(const char* prefix);
	};
}

#endif
