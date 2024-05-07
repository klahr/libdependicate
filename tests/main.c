#include <paket/semver.h>
#include <paket/paket.h>
#include <paket/uri.h>

int main(void) {
	pkt_semver_t ver;
	Pkt_SemverInit(&ver, "1.2.3-alpha");
//	Pkt_Get("https://git.sr.ht/~klahr/nova-r8");
	pkt_uri_t uri;
	Pkt_UriInit(&uri, "https://git.sr.ht/~klahr/nova-r8");
	Pkt_UriFree(&uri);

	return 0;
}
