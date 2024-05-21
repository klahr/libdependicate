// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	Pkt_Install("git://localhost/user/a");

	Pkt_Release(handle);
}
