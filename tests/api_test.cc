// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include "testing.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	Pkt_Release(handle);
}
