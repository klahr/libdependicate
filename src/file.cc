// SPDX-License-Identifier: GPL-2.0-only

#include "file.h"
#include "err.h"
#include <cstring>
#include <cstdio>

namespace dependicate {
	File::File()
		: mContent(nullptr)
		, mLength(0)
	{}

	File::~File() {
		delete[] mContent;
	}

	int File::load(const char* filename) {
		if  (!filename) {
			return ErrorCode::BadArgs;
		}

		FILE* file = fopen(filename, "rb");
		if (file == NULL) {
			return ErrorCode::FileNotFound;
		}

		fseek(file, 0, SEEK_END);
		mLength = ftell(file);
		rewind(file);

		mContent = new char[mLength+1];
		if (mContent == nullptr) {
			fclose(file);
			return ErrorCode::Alloc;
		}
		memset(mContent, 0, mLength + 1);

		long bytes_read = fread(mContent, 1, mLength, file);
		if (bytes_read < mLength) {
			delete[] mContent;
			fclose(file);
			return ErrorCode::ReadFile;
		}
		fclose(file);

		return ErrorCode::NoError;
	}
}
