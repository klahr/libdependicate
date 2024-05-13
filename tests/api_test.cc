// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include "testing.h"
#include "gitsource.h"
#include "uri.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	//Pkt_Get("git://localhost/user/a@1.0.0");
	//Pkt_List();

	pkt::ISource* str = new pkt::GitSource();
	str->getSourcePackage(pkt::Uri("git://localhost/user/a"));

	delete str;

	Pkt_Release(handle);
}
