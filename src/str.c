#include "str.h"
#include <string.h>
#include <stdlib.h>

int Pkt_StrInit(pkt_str_t* s, const char* text) {
	if (!text) {
		return -1;
	}

	s->str = (char*)malloc(strlen(text) + 1);
	strncpy(s->str, text, strlen(text) + 1);

	return 0;
}

void Pkt_StrFree(pkt_str_t* s) {
	free(s->str);
	memset(s, 0, sizeof(pkt_str_t));
}

int Pkt_StrEquals(pkt_str_t* s, const char* t) {
	return strcmp(s->str, t) == 0 ? 1 : 0;
}
