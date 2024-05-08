// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_STR_H
#define PKT_STR_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	char* str;
}pkt_str_t;

int Pkt_StrInit(pkt_str_t* s, const char* text);
void Pkt_StrFree(pkt_str_t* s);
int Pkt_StrEquals(pkt_str_t* s, const char* t);

#ifdef __cplusplus
}
#endif

#endif
