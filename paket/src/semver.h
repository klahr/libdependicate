// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_SEMVER_H
#define PKT_SEMVER_H

#include "str.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	unsigned int major;
	unsigned int minor;
	unsigned int patch;
	pkt_str_t pre_release;
}pkt_semver_t;

int Pkt_SemverInit(pkt_semver_t* s, const char* version);
void Pkt_SemverFree(pkt_semver_t* s);

#ifdef __cplusplus
}
#endif

#endif

