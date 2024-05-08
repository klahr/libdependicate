// SPDX-License-Identifier: GPL-2.0-only

#include <semver.h>
#include "testing.h"

TEST(Semver_Parse) {
	pkt_semver_t s;
	Pkt_SemverInit(&s, "1.2.3-alpha");
	ASSERT_TRUE(s.major == 1, "major");
	ASSERT_TRUE(s.minor == 2, "minor");
	ASSERT_TRUE(s.patch == 3, "patch");
	ASSERT_TRUE(Pkt_StrEquals(&s.pre_release, "alpha"), "pre-release");
}