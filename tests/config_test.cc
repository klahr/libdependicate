// SPDX-License-Identifier: GPL-2.0-only

#include "config.h"
#include "file.h"
#include "filesystem.h"
#include <unit-check/uc.h>

TEST(Config_Parse) {
	dependicate::Config config;
	config.load("samples/config");
	
	std::string cacheDir = "~/.cache/dependicate";
	dependicate::Filesystem::expandHomeDir(cacheDir);
	ASSERT_TRUE(config.core.cache == cacheDir, "cache");
}
