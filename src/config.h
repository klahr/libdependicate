// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_CONFIG_H
#define PKT_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "str.h"

typedef struct {
	struct {
		pkt_str_t cache;
	}core;
}pkt_config_t;

int Pkt_ConfigInit(pkt_config_t* p, char* toml);
void Pkt_ConfigFree(pkt_config_t* p);

#ifdef __cplusplus
}
#endif

#endif
