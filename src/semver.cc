// SPDX-License-Identifier: GPL-2.0-only

#include "semver.h"
#include <cstring>

namespace pkt {
	Semver::Semver(const char* version) {
		int result = sscanf(version, "%d.%d.%d", &mMajor, &mMinor, &mPatch);
		if (result != 3) {
			return;
		}
		const char* preRelease = strchr(version, '-');
		if (preRelease != nullptr) {
			mPreRelease.assign(preRelease + 1);
		}
	}
}
