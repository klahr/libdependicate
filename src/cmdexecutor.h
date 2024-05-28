#ifndef PAKKI_CMD_EXECUTOR_H
#define PAKKI_CMD_EXECUTOR_H

namespace pakki {
	class CmdExecutor {
	public:
		static int exec(const char* command, char* result, int length);
	};
}

#endif

