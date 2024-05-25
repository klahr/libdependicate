#ifndef PAKKI_SOURCE_PACKAGE_H
#define PAKKI_SOURCE_PACKAGE_H

#include "package.h"
#include "semver.h"
#include "ref.h"
#include "uri.h"
#include <vector>

namespace pakki {
	struct SourcePackage {
		Uri uri;
		Package package;
		Semver version;
		std::vector<Ref> refs;
	};
}

#endif
