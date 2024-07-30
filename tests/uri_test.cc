// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include <unit-check/uc.h>

TEST(Uri_Parse) {
	const char* url = "http://subdomain.example.com:8080/~some/path?param=hello#1.2.3";
	dependicate::Uri uri(url);
	ASSERT_TRUE(uri.getUri() == url, "uri");
	ASSERT_TRUE(uri.getScheme() == "http", "scheme");
	ASSERT_TRUE(uri.getHost() == "subdomain.example.com", "host");
	ASSERT_TRUE(uri.getPort() == 8080, "port");
	ASSERT_TRUE(uri.getAuthority() == "subdomain.example.com:8080", "authority");
	ASSERT_TRUE(uri.getPath() == "/~some/path", "path");
	ASSERT_TRUE(uri.getQuery() == "param=hello", "query");
	ASSERT_TRUE(uri.getFragment() == "1.2.3", "fragment");
}
