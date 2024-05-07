// SPDX-License-Identifier: GPL-2.0-only

#include <paket/semver.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int Pkt_SemverInit(pkt_semver_t* s, const char* version) {
	if (!s) {
		return -1;
	}
	memset(s->pre_release, 0, sizeof(s->pre_release));
	int result = sscanf(version, "%d.%d.%d", &s->major,&s->minor, &s->patch);
	if (result != 3) {
		return -2;
	}
	const char* pre_release = strchr(version, '-');
	if (pre_release != NULL) {
		strncpy(s->pre_release, pre_release + 1, sizeof(s->pre_release));
	}
	return 0;
}
