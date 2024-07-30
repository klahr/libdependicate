// SPDX-License-Identifier: GPL-2.0-only

#include "semver.h"
#include <unit-check/uc.h>

TEST(Semver_Parse) {
	dependicate::Semver s;
	s.set("1.2.3-alpha");
	ASSERT_TRUE(s.getMajor() == 1, "major");
	ASSERT_TRUE(s.getMinor() == 2, "minor");
	ASSERT_TRUE(s.getPatch() == 3, "patch");
}

TEST(Semver_Range) {
	dependicate::Semver t;
	dependicate::Semver d;

	t.set("1.5.0");
	d.set("~1.4.0");
	ASSERT_FALSE(d.satisfies(t), "~1.4.0 not satisfies 1.5.0");

	d.set("1.5.0");
	ASSERT_TRUE(d.satisfies(t), "1.5.0 satisfies 1.5.0");

	t.set("1.4.9");
	d.set("~1.4.0");
	ASSERT_TRUE(d.satisfies(t), "~1.4.0 satisfies 1.4.9");

	t.set("1.3.9");
	d.set("~1.4.0");
	ASSERT_FALSE(d.satisfies(t), "~1.4.0 not satisfies 1.3.9");

	ASSERT_TRUE(dependicate::Semver("^1.0.0").satisfies(dependicate::Semver("1.0.13")), "^1.0.0 satisfies 1.0.13");
	ASSERT_TRUE(dependicate::Semver("^0.1.0").satisfies(dependicate::Semver("0.1.13")), "^0.1.0 satisfies 0.1.13");
	ASSERT_FALSE(dependicate::Semver("^0.1.0").satisfies(dependicate::Semver("0.2.13")), "^0.1.0 not satisfies 0.2.13");
}
