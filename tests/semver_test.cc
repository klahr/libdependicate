// SPDX-License-Identifier: GPL-2.0-only

#include <semver.h>
#include "testing.h"

TEST(Semver_Parse) {
	pkt::Semver s("1.2.3-alpha");
	ASSERT_TRUE(s.getMajor() == 1, "major");
	ASSERT_TRUE(s.getMinor() == 2, "minor");
	ASSERT_TRUE(s.getPatch() == 3, "patch");
	ASSERT_FALSE(strcmp(s.getPreRelease(), "alpha"), "pre-release");
}