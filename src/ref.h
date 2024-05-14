#ifndef PKT_REF_H
#define PKT_REF_H

#include <string>

namespace pkt {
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
