// SPDX-License-Identifier: GPL-2.0-only

#include "testing.h"
#include <stdio.h>

int passed_tests = 0;
int failed_tests = 0;

int Pkt_TestingRun(const char* fn_name, void (*fn)()) {
	printf("test: %s\n", fn_name);
	return 0;
}

void Pkt_TestingAssert(int condition, const char* description, const char* filename, int line) {
	if (condition) {
		++passed_tests;
		printf("  \"%s\" (%s:%d) [PASSED]\n", description, filename, line);
	} else {
		++failed_tests;
		printf("> \"%s\" (%s:%d) [FAILED]\n", description, filename, line);
	}
}

int Pkt_TestingResults() {
	printf("\n%d/%d tests passed\n", passed_tests, passed_tests + failed_tests);
	if (failed_tests == 0) {
		printf("SUCCESS\n");
		return 0;
	} else {
		printf("FAILED\n");
		return 1;
	}
}