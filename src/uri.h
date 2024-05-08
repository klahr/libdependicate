// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_URI_H
#define PKT_URI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "str.h"

typedef struct {
	pkt_str_t uri;
	pkt_str_t scheme;
	pkt_str_t authority;
	pkt_str_t host;
	pkt_str_t query;
	unsigned short port;
}pkt_uri_t;

int Pkt_UriInit(pkt_uri_t* u, const char* uri);
void Pkt_UriFree(pkt_uri_t* u);

#ifdef __cplusplus
}
#endif

#endif

