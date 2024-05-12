#ifndef SOURCE_H
#define SOURCE_H

namespace pkt {
	class Uri;

	class ISource {
	public:
		virtual ~ISource() {}

		virtual int get(const Uri& path, const char* cacheDir) = 0;
	};
}

#endif
