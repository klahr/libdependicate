#ifndef PKT_ERROR_H
#define PKT_ERROR_H

namespace pkt {
	enum Error {
		NoError = 0,
		CreateDirectory = -1,
		NoRepos = -2,
		MissingVersion = -3,
		PackageExists = -4,
		OpenRepository = -5,
		RevParseSingle = -6,
		Checkout = -7,
		SetHeadDetached = -8,
		FileNotFound = -9,
		Alloc = -10,
		BadArgs = -11,
		ReadFile = -12,
		Clone = -13,
	};
}

#endif
