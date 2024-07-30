#ifndef DEPENDICATE_SOURCE_H
#define DEPENDICATE_SOURCE_H

namespace dependicate {
	struct SourcePackage;
	class Uri;

	class ISource {
	public:
		virtual ~ISource() {}

		virtual int install(const Uri& path, const char* cacheDir) = 0;
		virtual SourcePackage* getSourcePackage(const Uri& path) = 0;
	};
}

#endif
