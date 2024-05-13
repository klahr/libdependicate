#ifndef SOURCE_PACKAGE_H
#define SOURCE_PACKAGE_H

#include "package.h"
#include <vector>
#include <string>

namespace pkt {
	struct SourcePackage {
		Package package;
		std::vector<std::string> tags;
	};
}

#endif
