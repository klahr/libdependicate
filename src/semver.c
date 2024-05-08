// SPDX-License-Identifier: GPL-2.0-only

#include "semver.h"
#include <string.h>
#include <stdio.h>

int Pkt_SemverInit(pkt_semver_t* s, const char* version) {
	if (!s) {
		return -1;
	}
	memset(s, 0, sizeof(pkt_semver_t));
	int result = sscanf(version, "%d.%d.%d", &s->major,&s->minor, &s->patch);
	if (result != 3) {
		return -2;
	}
	const char* pre_release = strchr(version, '-');
	if (pre_release != NULL) {
		Pkt_StrInit(&s->pre_release, pre_release + 1);
	}
	return 0;
}

void Pkt_SemverFree(pkt_semver_t* s) {
	Pkt_StrFree(&s->pre_release);
}
