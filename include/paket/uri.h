#ifndef PKT_URI_H
#define PKT_URI_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	const char* uri;
	const char* scheme;
	const char* authority;
	const char* host;
	const char* query;
	unsigned short port;
}pkt_uri_t;

int Pkt_UriInit(pkt_uri_t* u, const char* uri);
void Pkt_UriFree(pkt_uri_t* u);

#ifdef __cplusplus
}
#endif

#endif

