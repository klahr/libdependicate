#include "packagelock.h"
#include "err.h"
#include <fstream>
#include <yaml-cpp/yaml.h>

namespace dependicate {
	int ReadPackageLock(const char* filename, PackageLock& pl) {
		YAML::Node packageLock = YAML::LoadFile(filename);

		if (packageLock["dependencies"] && packageLock["dependencies"].IsSequence()) {
			for (std::size_t i = 0; i < packageLock["dependencies"].size(); ++i) {
				std::string source;
				if (packageLock["dependencies"][i]["source"]) {
					source = packageLock["dependencies"][i]["source"].as<std::string>();
				}
				pl.dependencies.push_back(LockDependency{
					.source = source
				});
			}
		}
		return ErrorCode::NoError;
	}

	int WritePackageLock(const std::vector<Uri>& sources, const char* filename) {
		YAML::Node packageLock;

		for (unsigned int i = 0; i < sources.size(); ++i) {
			packageLock["dependencies"][i]["source"] = sources[i].getUri().c_str();
		}

		std::ofstream fout(filename);
		fout << packageLock;

		return ErrorCode::NoError;
	}
}
