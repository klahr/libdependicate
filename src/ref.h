#ifndef PAKKI_REF_H
#define PAKKI_REF_H

#include <string>

namespace pakki {
	struct Ref {
		enum class Type {
			COMMIT,
			BRANCH,
			TAG
		}type;
		std::string value;
	};
}

#endif
