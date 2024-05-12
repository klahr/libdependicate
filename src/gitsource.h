#ifndef GIT_SOURCE_H
#define GIT_SOURCE_H

#include "source.h"

namespace pkt {
	class GitSource
		: public ISource
	{
	private:
		int get(const Uri& path, const char* cacheDir);
		int clone(const char* repoPath, const char* cloneDir) const;
		int checkout(const char* cloneDir, const char* tag) const;
	};
}

#endif
