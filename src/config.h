// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_CONFIG_H
#define DEPENDICATE_CONFIG_H

#include <string>

namespace dependicate {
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
