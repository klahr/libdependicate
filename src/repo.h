#ifndef PAKKI_REPO_H
#define PAKKI_REPO_H

#include "uri.h"

namespace pakki {
	struct Repo {
		Uri uri;
		std::string ref;
	};
}

#endif
