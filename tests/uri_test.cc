// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include "testing.h"

TEST(Uri_Parse) {
	const char* url = "http://subdomain.example.com:8080/~some/path?param=hello";
	pkt::Uri uri(url);
	ASSERT_FALSE(strcmp(uri.getUri(), url), "uri");
	ASSERT_FALSE(strcmp(uri.getScheme(), "http"), "scheme");
	ASSERT_FALSE(strcmp(uri.getHost(), "subdomain.example.com"), "host");
	ASSERT_TRUE(uri.getPort() == 8080, "port");
	ASSERT_FALSE(strcmp(uri.getAuthority(), "subdomain.example.com:8080/~some/path"), "authority");
	ASSERT_FALSE(strcmp(uri.getQuery(), "param=hello"), "query");
}
