// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_PAKET_H
#define PKT_PAKET_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {

}pkt_handle_t;

pkt_handle_t* Pkt_Initialize(const char* config_filename);
void Pkt_Release(pkt_handle_t* h);
int Pkt_Get(const char* repo);
int Pkt_List();

#ifdef __cplusplus
}
#endif

#endif

