// SPDX-License-Identifier: GPL-2.0-only

#include "config.h"
#include "file.h"
#include "testing.h"

TEST(Config_Parse) {
	pkt::Config config;
	config.load("samples/config");
	
	ASSERT_TRUE(config.core.cache == "~/.cache/paket", "cache");
}
