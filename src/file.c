// SPDX-License-Identifier: GPL-2.0-only

#include "file.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int Pkt_FileLoad(pkt_file_t* f, const char* filename) {
	if  (!f || !filename) {
		return -1;
	}

	memset(f, 0, sizeof(pkt_file_t));

	FILE* file = fopen(filename, "rb");
	if (file == NULL) {
		return -2;
	}

	fseek(file, 0, SEEK_END);
	f->length = ftell(file);
	rewind(file);

	f->content = (char *)malloc(f->length + 1);
	if (f->content == NULL) {
		fclose(file);
		return -3;
	}
	memset(f->content, 0, f->length + 1);

	long bytes_read = fread(f->content, 1, f->length, file);
	if (bytes_read < f->length) {
		free(f->content);
		fclose(file);
		return -4;
	}
	fclose(file);

	return 0;
}

void Pkt_FileFree(pkt_file_t* f) {
	free(f->content);
	memset(f, 0, sizeof(pkt_file_t));
}
