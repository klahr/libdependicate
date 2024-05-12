// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include "testing.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	Pkt_Get("git://localhost/user/a@1.0.0");
	Pkt_List();

	Pkt_Release(handle);
}
