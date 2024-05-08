// SPDX-License-Identifier: GPL-2.0-only

#include <package.h>
#include "testing.h"

TEST(Package_Parse) {
	pkt::Package p;
	pkt::ReadPackage("samples/package.yaml", p);
}