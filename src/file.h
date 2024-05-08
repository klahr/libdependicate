// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_FILE_H
#define PKT_FILE_H

namespace pkt {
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
