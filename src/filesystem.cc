// SPDX-License-Identifier: GPL-2.0-only

#include "filesystem.h"
#include <cstdlib>
#include <filesystem>

namespace dependicate {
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

	std::string Filesystem::getTemporaryPath(const char* prefix) {
		auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		std::stringstream time;
		time << std::put_time(std::localtime(&now), "%Y%m%d-%H%M%S");

		std::filesystem::path tmp = std::filesystem::temp_directory_path() / prefix / time.str();

		return tmp.string();
	}
}
