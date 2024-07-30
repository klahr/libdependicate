// SPDX-License-Identifier: GPL-2.0-only

#include <dependicate/dependicate.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"
#include "err.h"

TEST(libdependicate) {
	dependicate_handle_t* handle = Dependicate_Initialize(".dependicate/config");
	Dependicate_SetVerboseLogging(1);

	int result = Dependicate_Install(".");
	if (result != dependicate::ErrorCode::NoError) {
		printf("%s\n", Dependicate_LastError());
	}

	Dependicate_Release(handle);
}
