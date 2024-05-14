// SPDX-License-Identifier: GPL-2.0-only

#include "semver.h"
#include "testing.h"

TEST(Semver_Parse) {
	pkt::Semver s;
	s.set("1.2.3-alpha");
	ASSERT_TRUE(s.getMajor() == 1, "major");
	ASSERT_TRUE(s.getMinor() == 2, "minor");
	ASSERT_TRUE(s.getPatch() == 3, "patch");
}

TEST(Semver_Range) {
	pkt::Semver t;
	pkt::Semver d;

	t.set("1.5.0");
	d.set("~1.4.0");
	ASSERT_FALSE(d.satisfies(t), "~1.4.0 satisfies 1.5.0");

	d.set("1.5.0");
	ASSERT_TRUE(d.satisfies(t), "1.5.0 satisfies 1.5.0");

	t.set("1.4.9");
	d.set("~1.4.0");
	ASSERT_TRUE(d.satisfies(t), "~1.4.0 satisfies 1.4.9");

	t.set("1.3.9");
	d.set("~1.4.0");
	ASSERT_FALSE(d.satisfies(t), "~1.4.0 satisfies 1.3.9");
}