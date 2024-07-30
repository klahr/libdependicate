// SPDX-License-Identifier: GPL-2.0-only

#ifndef DEPENDICATE_URI_H
#define DEPENDICATE_URI_H

#include <string>

namespace dependicate {
	class Uri {
	public:
		Uri() {}
		Uri(const std::string& uri);

		const std::string& getUri() const {
			return mUri;
		}

		const std::string& getScheme() const {
			return mScheme;
		}

		const std::string& getAuthority() const {
			return mAuthority;
		}

		const std::string& getPath() const {
			return mPath;
		}
		
		const std::string& getHost() const {
			return mHost;
		}

		const std::string& getQuery() const {
			return mQuery;
		}

		const std::string& getFragment() const {
			return mFragment;
		}

		unsigned short getPort() const {
			return mPort;
		}

		bool isValid() const {
			return mValid;
		}

	private:
		std::string mUri;
		std::string mScheme;
		std::string mAuthority;
		std::string mPath;
		std::string mHost;
		std::string mQuery;
		std::string mFragment;
		unsigned short mPort;
		bool mValid;
	};
}

#endif
