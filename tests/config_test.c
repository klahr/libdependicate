// SPDX-License-Identifier: GPL-2.0-only

#include "config.h"
#include "file.h"
#include "testing.h"

TEST(Config_Parse) {
	pkt_file_t file;
	Pkt_FileLoad(&file, "samples/config");

	pkt_config_t config;
	Pkt_ConfigInit(&config, file.content);
	Pkt_FileFree(&file);
	
	ASSERT_TRUE(Pkt_StrEquals(&config.core.cache, "~/.cache/paket"), "cache");
	
	Pkt_ConfigFree(&config);
}
