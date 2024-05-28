#include "cmdexecutor.h"
#include "err.h"
#include <cstdio>
#include <cstring>

namespace pakki {
	int CmdExecutor::exec(const char* command, char* result, int length) {
		FILE* pipe = popen(command, "r");
		if (!pipe) {
			return ErrorCode::OpenPipe;
		}

		memset(result, 0, length);
		int ch;
		int c = 0;
		while((ch = fgetc(pipe)) != EOF) {
			result[c++] = (char)ch;
		}
		pclose(pipe);
		return ErrorCode::NoError;
	}
}
