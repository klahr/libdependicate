// SPDX-License-Identifier: GPL-2.0-only

#include "str.h"
#include <sstream>

namespace dependicate {
	size_t String::split(const std::string& str, char delimiter, std::vector<std::string>& result) {
		std::string token;
		std::istringstream tokenStream(str);
		while (std::getline(tokenStream, token, delimiter)) {
			result.push_back(token);
		}
		return result.size();
	}
	
	std::string String::getStringBeforeLast(const std::string& str, char delimeter) {
		size_t p = str.rfind(delimeter);
		if (p != std::string::npos) {
			return str.substr(0, p);
		}
		return str;
	}

	std::string String::getStringAfterLast(const std::string& str, char delimeter) {
		size_t p = str.rfind(delimeter);
		if (p != std::string::npos) {
			return str.substr(p + 1);
		}
		return str;
	}
	
	std::string String::getStringRightOf(const std::string& str, const std::string& subStr) {
		size_t p = str.find(subStr);
		if (p != std::string::npos) {
			return str.substr(0, p) + str.substr(p + subStr.length());
		}
		return str;
	}
}
