// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_H
#define PAKKI_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
}pakki_handle_t;

int             Pakki_Add               (const char* repo, const char* working_directory);
int             Pakki_Get               (const char* repos);
int             Pakki_Init              (const char* package_name, const char* working_directory);
pakki_handle_t* Pakki_Initialize        (const char* config_filename);
int             Pakki_Install           (const char* working_directory);
const char*     Pakki_LastError         ();
int             Pakki_List              (char* result, unsigned int length);
void            Pakki_Release           (pakki_handle_t* h);
void            Pakki_SetVerboseLogging (int enabled);

#ifdef __cplusplus
}
#endif

#endif
