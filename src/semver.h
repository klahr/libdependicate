// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_SEMVER_H
#define PKT_SEMVER_H

#include <string>

namespace pkt {
	class Semver {
	public:
		explicit Semver(const char* version);

		unsigned int getMajor() const {
			return mMajor;
		}

		unsigned int getMinor() const {
			return mMinor;
		}

		unsigned int getPatch() const {
			return mPatch;
		}

		const std::string& getPreRelease() const {
			return mPreRelease;
		}

	private:
		unsigned int mMajor;
		unsigned int mMinor;
		unsigned int mPatch;
		std::string mPreRelease;
	};
}

#endif
