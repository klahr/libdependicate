#ifndef SOURCE_H
#define SOURCE_H

namespace pkt {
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
