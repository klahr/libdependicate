// SPDX-License-Identifier: GPL-2.0-only

#include <str.h>
#include "testing.h"

TEST(Str_Zero) {
	pkt_str_t str;
	Pkt_StrInit(&str, "");
	ASSERT_FALSE(strcmp(str.str, ""), "zero");
	Pkt_StrFree(&str);
}

TEST(Str_HelloWorld) {
	pkt_str_t str;
	Pkt_StrInit(&str, "Hello, world!");
	ASSERT_FALSE(strcmp(str.str, "Hello, world!"), "hello_world");
	Pkt_StrFree(&str);
}

TEST(Str_Compare) {
	pkt_str_t str;
	Pkt_StrInit(&str, "Hello");
	ASSERT_TRUE(Pkt_StrEquals(&str, "Hello"), "compare_correct");
	ASSERT_FALSE(Pkt_StrEquals(&str, "World"), "compare_wrong");
	Pkt_StrFree(&str);
}