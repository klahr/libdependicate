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
		printf("  \"%s\" (%s:%d) [\033[1m\033[32mPASSED\033[0m]\n", description, filename, line);
	} else {
		++failed_tests;
		printf("\033[1m\033[31m> \"%s\" (%s:%d) [FAILED]\033[0m\n", description, filename, line);
	}
}

int Pkt_TestingResults() {
	printf("\n%d/%d tests passed\n", passed_tests, passed_tests + failed_tests);
	if (failed_tests == 0) {
		printf("\033[1m\033[32mSUCCESS\033[0m\n");
		return 0;
	} else {
		printf("\033[1m\033[31mFAILED\033[0m\n");
		return 1;
	}
}