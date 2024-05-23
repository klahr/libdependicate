// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"
#include "err.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");
	Pkt_SetVerboseLogging(1);

	int result = Pkt_Install("/home/klarre/dev/sourcehut/~klahr/paket/tests/data/user/library-h");
	if (result != pkt::ErrorCode::NoError) {
		printf("%s\n", Pkt_LastError());
	}

	Pkt_Release(handle);
}
