// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_CONFIG_H
#define PAKKI_CONFIG_H

#include <string>

namespace pakki {
	class Config {
	public:
		int load(const char* filename);
		struct {
			std::string cache;
		}core;
	
	private:
		void loadDefaults();
	};
}

#endif
