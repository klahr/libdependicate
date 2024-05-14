// SPDX-License-Identifier: GPL-2.0-only

#include "semver.h"
#include <cstring>
#include <sstream>

namespace pkt {
	void Semver::set(const char* version) {
		if (version[0] == '~') {
			mVersion.from_string(version+1);
			std::stringstream v;
			v << ">=" << mVersion.major << "." << mVersion.minor << "." << mVersion.patch << " <" << mVersion.major << "." << (mVersion.minor + 1) << ".0";
			mRangeVersion = v.str();
		} else {
			mRangeVersion.clear();
			mVersion.from_string(version);
		}
	}
	
	std::string Semver::str() const {
		return mVersion.to_string();
	}

	unsigned short Semver::getMajor() const {
		return mVersion.major;
	}

	unsigned short Semver::getMinor() const {
		return mVersion.minor;
	}

	unsigned short Semver::getPatch() const {
		return mVersion.patch;
	}

	bool Semver::satisfies(const Semver& version) const {
		if (mRangeVersion.size() > 0) {
			return semver::range::satisfies(version.mVersion, mRangeVersion);
		} else {
			return semver::range::satisfies(version.mVersion, mVersion.to_string());
		}
	}
}
