// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_URI_H
#define PKT_URI_H

#include <string>

namespace pkt {
	class Uri {
	public:
		Uri(const char* uri);

		const char* getUri() const {
			return mUri.c_str();
		}

		const char* getScheme() const {
			return mScheme.c_str();
		}

		const char* getAuthority() const {
			return mAuthority.c_str();
		}
		
		const char* getHost() const {
			return mHost.c_str();
		}

		const char* getQuery() const {
			return mQuery.c_str();
		}

		unsigned short getPort() const {
			return mPort;
		}

	private:
		std::string mUri;
		std::string mScheme;
		std::string mAuthority;
		std::string mHost;
		std::string mQuery;
		unsigned short mPort;
	};
}

#endif
