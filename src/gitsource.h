#ifndef GIT_SOURCE_H
#define GIT_SOURCE_H

#include "source.h"

namespace pkt {
	class GitSource
		: public ISource
	{
	private:
		// ISource
		int install(const Uri& path, const char* cacheDir) override;
		SourcePackage* getSourcePackage(const Uri& path) override;

		int clone(const char* repoPath, const char* cloneDir) const;
		int checkout(const char* cloneDir, const char* tag) const;
		void handleError(int err) const;
	};
}

#endif
