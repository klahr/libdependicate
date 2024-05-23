// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_PAKET_H
#define PKT_PAKET_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
}pkt_handle_t;

int           Pkt_Add               (const char* repo, const char* working_directory);
int           Pkt_Get               (const char* repos);
int           Pkt_Init              (const char* package_name);
pkt_handle_t* Pkt_Initialize        (const char* config_filename);
int           Pkt_Install           (const char* working_directory);
const char*   Pkt_LastError         ();
int           Pkt_List              (char* result, unsigned int length);
void          Pkt_Release           (pkt_handle_t* h);
void          Pkt_SetVerboseLogging (int enabled);

#ifdef __cplusplus
}
#endif

#endif
