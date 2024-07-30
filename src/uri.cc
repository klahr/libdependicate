// SPDX-License-Identifier: GPL-2.0-only

#include "uri.h"
#include <cstring>
#include <regex>

namespace dependicate {
	Uri::Uri(const std::string& uri)
		: mValid(false)
	{
		std::regex uriRegex(R"(^([^:/?#]+)://([^/?#]*)([^?#]*)(\?([^#]*))?(#(.*))?$)");
		std::smatch match;

		if (std::regex_match(uri, match, uriRegex)) {
			mValid = true;
			mUri = uri;
			mScheme = match[1].str();
			mAuthority = match[2].str();
			mPath = match[3].str();
			mQuery = match[5].matched ? match[5].str() : "";
			mFragment = match[7].matched ? match[7].str() : "";

			std::regex authorityRegex(R"(^([^:]*)(?::(\d+))?$)");
			std::smatch authorityMatch;
			if (std::regex_match(mAuthority, authorityMatch, authorityRegex)) {
				mHost = authorityMatch[1].str();
				mPort = authorityMatch[2].matched ? std::stoi(authorityMatch[2].str()) : 0;
			}
		}
	}
}
