// SPDX-License-Identifier: GPL-2.0-only

#include <paket/uri.h>
#include "testing.h"

TEST(URI_Parse) {
	pkt_uri_t uri;
	const char* url = "http://subdomain.example.com:8080/~some/path?param=hello";
	Pkt_UriInit(&uri, url);
	ASSERT_FALSE(strcmp(uri.uri, url), "uri");
	ASSERT_FALSE(strcmp(uri.scheme, "http"), "scheme");
	ASSERT_FALSE(strcmp(uri.host, "subdomain.example.com"), "host");
	ASSERT_TRUE(uri.port == 8080, "port");
	ASSERT_FALSE(strcmp(uri.authority, "subdomain.example.com:8080/~some/path"), "authority");
	ASSERT_FALSE(strcmp(uri.query, "param=hello"), "query");
	Pkt_UriFree(&uri);
}
