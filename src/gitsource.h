#ifndef PAKKI_GIT_SOURCE_H
#define PAKKI_GIT_SOURCE_H

#include "source.h"

struct git_repository;

namespace pakki {
	class GitSource
		: public ISource
	{
	private:
		// ISource
		int install(const Uri& path, const char* cacheDir) override;
		SourcePackage* getSourcePackage(const Uri& path) override;

		int clone(git_repository** repo, const char* repoPath, const char* cloneDir) const;
		int checkout(const char* cloneDir, const char* tag) const;
		void handleError(int err) const;

		int init() const;
		int shutdown() const;
	};
}

#endif
