// SPDX-License-Identifier: GPL-2.0-only

#include <pakki/pakki.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"
#include "err.h"

TEST(libpakki) {
	pakki_handle_t* handle = Pakki_Initialize("samples/config");
	Pakki_SetVerboseLogging(1);

	int result = Pakki_Install("/home/klarre/dev/sourcehut/~klahr/pakki/tests/data/user/library-h");
	if (result != pakki::ErrorCode::NoError) {
		printf("%s\n", Pakki_LastError());
	}

	Pakki_Release(handle);
}
