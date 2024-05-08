// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_FILE_H
#define PKT_FILE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	char* content;
	long length;
}pkt_file_t;

int Pkt_FileLoad(pkt_file_t* f, const char* filename);
void Pkt_FileFree(pkt_file_t* f);

#ifdef __cplusplus
}
#endif

#endif

