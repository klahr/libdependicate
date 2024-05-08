// SPDX-License-Identifier: GPL-2.0-only

#include "config.h"
#include "toml.hpp"

namespace pkt {
	int Config::load(const char* filename) {
		if (!filename) {
			return -1;
		}

		auto package = toml::parse_file(filename);

		core.cache = package["core"]["cache"].value_or("s");

		return 0;
	}
}
