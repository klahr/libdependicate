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
int Pkt_Init(const char* package_name);
int Pkt_Install(const char* repos);
int Pkt_List(char* result, unsigned int length);
const char* Pkt_LastError();
void Pkt_SetVerboseLogging(int enabled);

#ifdef __cplusplus
}
#endif

#endif
