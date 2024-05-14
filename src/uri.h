// SPDX-License-Identifier: GPL-2.0-only

#ifndef PKT_URI_H
#define PKT_URI_H

#include <string>

namespace pkt {
	class Uri {
	public:
		Uri() {}
		Uri(const char* uri);

		const std::string& getUri() const {
			return mUri;
		}

		const std::string& getScheme() const {
			return mScheme;
		}

		const std::string& getAuthority() const {
			return mAuthority;
		}
		
		const std::string& getHost() const {
			return mHost;
		}

		const std::string& getQuery() const {
			return mQuery;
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
