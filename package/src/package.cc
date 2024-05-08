#include <cstdio>
#include <string>

extern "C" {
	void func() {
		std::string s = "hi";
		printf("hi %s\n", s.c_str());
	}
}