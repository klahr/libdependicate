#ifndef DEPENDICATE_CMD_EXECUTOR_H
#define DEPENDICATE_CMD_EXECUTOR_H

#include <sstream>

namespace dependicate {
	class CmdExecutor {
	public:
		static int exec(const char* command, std::stringstream& result);
	};
}

#endif

