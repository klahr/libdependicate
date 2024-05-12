// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_CONFIG_H
#define PKT_CONFIG_H

#include <string>

namespace pkt {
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
