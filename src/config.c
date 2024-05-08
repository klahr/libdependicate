#include "config.h"
#include "toml-c.h"

int Pkt_ConfigInit(pkt_config_t* p, char* toml) {
	if (!p || !toml) {
		return -1;
	}
	memset(p, 0, sizeof(pkt_config_t));

	char err[256] = { 0 };
	toml_table_t* table = toml_parse(toml, err, sizeof(err));
	if (!table) {
		fprintf(stderr, "err: %s\n", err);
		return -2;
	}

	toml_table_t* core = toml_table_table(table, "core");
	if (core) {
		toml_value_t cache = toml_table_string(core, "cache");
		if (cache.ok) {
			Pkt_StrInit(&p->core.cache, cache.u.s);
//			p->core.cache = (char*)malloc(strlen(cache.u.s) + 1);
//			strncpy(p->core.cache, cache.u.s, strlen(cache.u.s) + 1);
		}
	}

	return 0;
}

void Pkt_ConfigFree(pkt_config_t* p) {
	Pkt_StrFree(&p->core.cache);
	//free(p->core.cache);
	memset(p, 0, sizeof(pkt_config_t));
}
