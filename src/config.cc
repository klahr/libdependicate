// SPDX-License-Identifier: GPL-2.0-only

#include "config.h"
#include "toml.hpp"
#include "err.h"
#include "filesystem.h"
#include <filesystem>

namespace pakki {
	int Config::load(const char* filename) {
		if (!filename) {
			loadDefaults();
		} else {
			try {
				auto package = toml::parse_file(filename);
				core.cache = package["core"]["cache"].value_or("s");
			}catch(const toml::parse_error& e) {
				snprintf(Error::last, sizeof(Error::last), "%s", e.description().data());
				loadDefaults();
			}
		}

		Filesystem::expandHomeDir(core.cache);

		if (!std::filesystem::exists(std::filesystem::path(core.cache)) || !std::filesystem::is_directory(core.cache)) {
			if (!std::filesystem::create_directory(std::filesystem::path(core.cache))) {
				return ErrorCode::CreateDirectory;
			}
		}

		return ErrorCode::NoError;
	}

	void Config::loadDefaults() {
		core.cache = "~/.cache/pakki";
	}
}
