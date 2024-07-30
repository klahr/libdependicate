#ifndef DEPENDICATE_REF_H
#define DEPENDICATE_REF_H

#include <string>

namespace dependicate {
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
