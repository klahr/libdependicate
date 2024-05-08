// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_PACKAGE_H
#define PKT_PACKAGE_H

#include "str.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	char* name;
	char* email;
}pkt_author_t;

typedef struct {
	char* url;
	char* email;
}pkt_support_t;

typedef struct {
	char* key;
	char* value;
}pkt_pair_t;

typedef struct {
	char* name;
	char* description;
	char* package;
	char* url;
	char* readme;
	char* changelog;
	char* documentation;
	char* license;
	char* version;
	pkt_author_t* authors;
	unsigned int authors_count;
	pkt_support_t support;
	pkt_pair_t* languages;
	unsigned int languages_count;
}pkt_package_t;

int Pkt_PackageInit(pkt_package_t* p, const char* filename);
int Pkt_PackageFree(pkt_package_t* p);

#ifdef __cplusplus
}
#endif

#endif


