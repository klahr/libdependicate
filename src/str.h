#ifndef DEPENDICATE_STRING_H
#define DEPENDICATE_STRING_H

#include <string>
#include <vector>

namespace dependicate {
	class String {
	public:
		static size_t split(const std::string& str, char delimiter, std::vector<std::string>& result);
		static std::string getStringBeforeLast(const std::string& str, char delimeter);
		static std::string getStringAfterLast(const std::string& str, char delimeter);
		static std::string getStringRightOf(const std::string& str, const std::string& subStr);
	};
}

#endif
