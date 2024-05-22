// SPDX-License-Identifier: GPL-2.0-only

#include "file.h"
#include "error.h"
#include <cstring>
#include <cstdio>

namespace pkt {
	File::File()
		: mContent(nullptr)
		, mLength(0)
	{}

	File::~File() {
		delete[] mContent;
	}

	int File::load(const char* filename) {
		if  (!filename) {
			return Error::BadArgs;
		}

		FILE* file = fopen(filename, "rb");
		if (file == NULL) {
			return Error::FileNotFound;
		}

		fseek(file, 0, SEEK_END);
		mLength = ftell(file);
		rewind(file);

		mContent = new char[mLength+1];
		if (mContent == nullptr) {
			fclose(file);
			return Error::Alloc;
		}
		memset(mContent, 0, mLength + 1);

		long bytes_read = fread(mContent, 1, mLength, file);
		if (bytes_read < mLength) {
			delete[] mContent;
			fclose(file);
			return Error::ReadFile;
		}
		fclose(file);

		return Error::NoError;
	}
}
