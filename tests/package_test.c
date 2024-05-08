// SPDX-License-Identifier: GPL-2.0-only

#include <package.h>
#include "testing.h"

TEST(Package_Parse) {
	pkt_package_t p;
	Pkt_PackageInit(&p, "samples/package.simple.yaml");
}