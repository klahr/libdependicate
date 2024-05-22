// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"
#include "err.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	int result = Pkt_Install("git://localhost/user/library-h#2.1.1");
	if (result != pkt::ErrorCode::NoError) {
		printf("%s\n", Pkt_LastError());
	}

	Pkt_Release(handle);
}
