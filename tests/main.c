#include <paket/semver.h>

int main(void) {
	pkt_semver_t ver;
	Pkt_SemverInit(&ver, "1.2.3-alpha");
	return 0;
}
