#ifndef DEPENDICATE_REPO_H
#define DEPENDICATE_REPO_H

#include "uri.h"

namespace deendicate {
	struct Repo {
		Uri uri;
		std::string ref;
	};
}

#endif
