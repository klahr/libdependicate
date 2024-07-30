// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_H
#define DEPENDICATE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	int version;
}dependicate_handle_t;

int                   Dependicate_Get               (const char* repos);
int                   Dependicate_Init              (const char* package_name, const char* working_directory);
dependicate_handle_t* Dependicate_Initialize        (const char* config_filename);
int                   Dependicate_Install           (const char* working_directory);
const char*           Dependicate_LastError         ();
int                   Dependicate_List              (char* result, unsigned int length);
void                  Dependicate_Release           (dependicate_handle_t* h);
int                   Dependicate_Run               (const char* name, const char* working_directory);
void                  Dependicate_SetVerboseLogging (int enabled);

#ifdef __cplusplus
}
#endif

#endif
