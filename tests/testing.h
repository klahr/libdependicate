// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_TESTING_H
#define PKT_TESTING_H

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

int Pkt_TestingRun(const char* fn_name, void (*fn)());
void Pkt_TestingAssert(int condition, const char* description, const char* filename, int line);
int Pkt_TestingResults();

#define TEST(fn) \
	__attribute__((constructor)) void fn(); \
	__attribute__((constructor)) void _##fn() { Pkt_TestingRun(#fn, fn); } \
	void fn()

#ifdef ASSERT
#	undef ASSERT
#endif

#define ASSERT(condition, description) Pkt_TestingAssert(condition, description, (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__), __LINE__)
#define ASSERT_TRUE(condition, description) ASSERT((condition) > 0, description)
#define ASSERT_FALSE(condition, description) ASSERT((condition) == 0, description)

#ifdef __cplusplus
}
#endif

#endif

