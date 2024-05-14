#ifndef PKT_REPO_H
#define PKT_REPO_H

#include "uri.h"

namespace pkt {
	struct Repo {
		Uri uri;
		std::string ref;
	};
}

#endif
