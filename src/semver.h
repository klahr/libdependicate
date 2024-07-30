// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_SEMVER_H
#define DEPENDICATE_SEMVER_H

#include <string>
#include "semver.hpp"

namespace semver {
	struct version;
}

namespace dependicate {
	class Semver {
	public:
		Semver() {}
		explicit Semver(const char* version);

		void set(const char* version);
		std::string str() const;
		unsigned short getMajor() const;
		unsigned short getMinor() const;
		unsigned short getPatch() const;

		bool satisfies(const Semver& version) const;

	private:
		std::string mRangeVersion;
		semver::version mVersion;
	};
}

#endif
