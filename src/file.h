// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_FILE_H
#define DEPENDICATE_FILE_H

namespace dependicate {
	class File {
	public:
		File();
		~File();

		int load(const char* filename);

		const char* getContent() const {
			return mContent;
		}

		long getLength() const {
			return mLength;
		}

	private:
		char* mContent;
		long mLength;
	};
}

#endif
