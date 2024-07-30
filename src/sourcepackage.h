#ifndef DEPENDICATE_SOURCE_PACKAGE_H
#define DEPENDICATE_SOURCE_PACKAGE_H

#include "package.h"
#include "semver.h"
#include "ref.h"
#include "uri.h"
#include <vector>

namespace dependicate {
	struct SourcePackage {
		Uri uri;
		Package package;
		Semver version;
		std::vector<Ref> refs;
	};
}

#endif
