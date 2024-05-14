// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_SEMVER_H
#define PKT_SEMVER_H

#include <string>
#include "semver.hpp"

namespace semver {
	class version;
}

namespace pkt {
	class Semver {
	public:
		enum class RangeOperator {
			NONE,
			CARET,
			TILDE
		};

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
