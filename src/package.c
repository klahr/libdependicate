// SPDX-License-Identifier: GPL-2.0-only

#include "package.h"
#include <stdio.h>

int Pkt_PackageInit(pkt_package_t* p, const char* filename) {
	if (!p || !filename) {
		return -1;
	}

	return 0;
}

int Pkt_PackageFree(pkt_package_t* p) {
	return 0;
}
