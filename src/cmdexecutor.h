#ifndef PAKKI_CMD_EXECUTOR_H
#define PAKKI_CMD_EXECUTOR_H

#include <sstream>

namespace pakki {
	class CmdExecutor {
	public:
		static int exec(const char* command, std::stringstream& result);
	};
}

#endif

