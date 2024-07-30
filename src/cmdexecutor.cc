#include "cmdexecutor.h"
#include "err.h"
#include <cstdio>
#include <cstring>

namespace dependicate {
	int CmdExecutor::exec(const char* command, std::stringstream& result) {
		FILE* pipe = popen(command, "r");
		if (!pipe) {
			return ErrorCode::OpenPipe;
		}

		int ch;
		while((ch = fgetc(pipe)) != EOF) {
			result << (char)ch;
		}
		pclose(pipe);
		return ErrorCode::NoError;
	}
}
