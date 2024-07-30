#ifndef DEPENDICATE_ERROR_H
#define DEPENDICATE_ERROR_H

namespace dependicate {
	class Error {
	public:
		static char last[256];
	};

	enum ErrorCode {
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
		PackageNotFound = -14,
		FileExists = -15,
		CreateFile = -16,
		Exists = -17,
		InvalidUri = -18,
		OpenPipe = -19,
		NotFound = -20,
	};
}

#endif
