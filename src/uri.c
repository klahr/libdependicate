// SPDX-License-Identifier: GPL-2.0-only

#include <paket/uri.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int Pkt_UriInit(pkt_uri_t* u, const char* uri) {
	memset(u, 0, sizeof(pkt_uri_t));
	char scheme[32] = {0};
	char authority[256] = {0};
	char query[256] = {0};
	sscanf(uri, "%31[^:]:%254[^?#]?%254[^\n]", scheme, authority, query);
	u->uri = (char*)malloc(strlen(uri) + 1);
	strncpy(u->uri, uri, strlen(uri) + 1);
	if (strlen(scheme) > 0) {
		u->scheme = (char*)malloc(strlen(scheme) + 1);
		strncpy(u->scheme, scheme, strlen(scheme) + 1);
	}
	if (strlen(authority) > 0) {
		char offset = 0;
		size_t length = strlen(authority);
		for (size_t i = 0; i < length; ++i) {
			if (authority[i] == '/') {
				++offset;
			} else {
				break;
			}
		}
		u->authority = malloc(strlen(authority + offset) + 1);
		strncpy(u->authority, authority + offset, strlen(authority + offset) + 1);

		char host[256];
		sscanf(u->authority, "%255[^:]:%hu", host, &u->port);
		u->host = malloc(strlen(host) + 1);
		strncpy(u->host, host, strlen(host) + 1);
	}
	if (strlen(query) > 0) {
		u->query = malloc(strlen(query) + 1);
		strncpy(u->query, query, strlen(query) + 1);
	}
	return 0;
}

void Pkt_UriFree(pkt_uri_t* u) {
	free(u->authority);
	free(u->host);
	free(u->query);
	free(u->scheme);
	free(u->uri);
	memset(u, 0, sizeof(pkt_uri_t));
}
