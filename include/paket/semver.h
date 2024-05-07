// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_SEMVER_H
#define PKT_SEMVER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	unsigned int major;
	unsigned int minor;
	unsigned int patch;
	char pre_release[32];
}pkt_semver_t;

int Pkt_SemverInit(pkt_semver_t* s, const char* version);

#ifdef __cplusplus
}
#endif

#endif

