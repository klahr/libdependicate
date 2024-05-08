// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include "testing.h"

TEST(Uri_Parse) {
	pkt_uri_t uri;
	const char* url = "http://subdomain.example.com:8080/~some/path?param=hello";
	Pkt_UriInit(&uri, url);
	ASSERT_TRUE(Pkt_StrEquals(&uri.uri, url), "uri");
	ASSERT_TRUE(Pkt_StrEquals(&uri.scheme, "http"), "scheme");
	ASSERT_TRUE(Pkt_StrEquals(&uri.host, "subdomain.example.com"), "host");
	ASSERT_TRUE(uri.port == 8080, "port");
	ASSERT_TRUE(Pkt_StrEquals(&uri.authority, "subdomain.example.com:8080/~some/path"), "authority");
	ASSERT_TRUE(Pkt_StrEquals(&uri.query, "param=hello"), "query");
	Pkt_UriFree(&uri);
}
