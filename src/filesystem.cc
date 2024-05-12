// SPDX-License-Identifier: GPL-2.0-only

#include "filesystem.h"
#include <cstdlib>

namespace pkt {
	void Filesystem::expandHomeDir(std::string& path) {
		if (!path.empty() && path[0] == '~') {
			const char* home = getenv("HOME");
			const char* userProfile = getenv("USERPROFILE");
			if (home) {
				path.replace(0, 1, home);
			} else if (userProfile) {
				path.replace(0, 1, userProfile);
			}
		}
	}
}