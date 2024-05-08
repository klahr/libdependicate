// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int Pkt_UriInit(pkt_uri_t* u, const char* uri) {
	memset(u, 0, sizeof(pkt_uri_t));
	char scheme[32] = {0};
	char authority[256] = {0};
	char query[256] = {0};
	sscanf(uri, "%31[^:]:%254[^?#]?%254[^\n]", scheme, authority, query);
	Pkt_StrInit(&u->uri, uri);
	if (strlen(scheme) > 0) {
		Pkt_StrInit(&u->scheme, scheme);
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
		Pkt_StrInit(&u->authority, authority + offset);

		char host[256];
		sscanf(u->authority.str, "%255[^:]:%hu", host, &u->port);
		Pkt_StrInit(&u->host, host);
	}
	if (strlen(query) > 0) {
		Pkt_StrInit(&u->query, query);
	}
	return 0;
}

void Pkt_UriFree(pkt_uri_t* u) {
	Pkt_StrFree(&u->authority);
	Pkt_StrFree(&u->host);
	Pkt_StrFree(&u->query);
	Pkt_StrFree(&u->scheme);
	Pkt_StrFree(&u->uri);
	memset(u, 0, sizeof(pkt_uri_t));
}
