// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include <cstring>

namespace pkt {
	Uri::Uri(const char* uri) {
		char scheme[32] = {0};
		char authority[256] = {0};
		char query[256] = {0};
		sscanf(uri, "%31[^:]:%254[^?#]?%254[^\n]", scheme, authority, query);
		mUri.assign(uri);
		if (strlen(scheme) > 0) {
			mScheme.assign(scheme);
		}
		if (strlen(authority) > 0) {
			char offset = 0;
			size_t length = strlen(authority);
			for (size_t i = 0; i < length; ++i) {
				if (authority[i] == '/') {
					++offset;
				} else {
					break;
				}
			}
			mAuthority.assign(authority + offset);

			char host[256];
			sscanf(mAuthority.c_str(), "%255[^:]:%hu", host, &mPort);
			mHost.assign(host);
		}
		if (strlen(query) > 0) {
			mQuery.assign(query);
		}
	}
}
