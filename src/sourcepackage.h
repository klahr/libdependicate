#ifndef SOURCE_PACKAGE_H
#define SOURCE_PACKAGE_H

#include "package.h"
#include "semver.h"
#include "ref.h"
#include "uri.h"
#include <vector>
#include <string>

namespace pkt {
	struct SourcePackage {
		Uri uri;
		Package package;
		Semver version;
		std::vector<Ref> refs;
	};
}

#endif
