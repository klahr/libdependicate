// SPDX-License-Identifier: GPL-2.0-only

#ifndef PAKKI_PACKAGE_H
#define PAKKI_PACKAGE_H

#include <string>
#include <vector>
#include <map>

namespace pakki {
	struct Author {
		std::string name;
		std::string email;
	};

	struct Support {
		std::string url;
		std::string email;
	};

	struct Os {
		std::string name;
		std::vector<std::string> versions;
	};

	struct Compatibility {
		std::vector<std::string> arch;
		std::vector<Os> os;
	};

	struct Dependency {
		std::string package;
		std::string source;
		std::string when;
		std::string checksum;
	};

	struct Build {
		std::string image;
		std::vector<std::string> packages;
		std::string run;
	};

	struct Hooks {
		std::string pre_build;
		std::string post_build;
	};

	struct Package {
		std::string name;
		std::string description;
		std::string package;
		std::string url;
		std::string readme;
		std::string changelog;
		std::string documentation;
		std::string license;
		std::string version;
		std::vector<Author> authors;
		Support support;
		std::map<std::string, std::string> languages;
		Compatibility compatibility;
		std::vector<Dependency> dependencies;
		Build build;
		Hooks hooks;
		std::map<std::string, std::string> x_fields;
	};

	int ReadPackage(const char* filename, Package& p);
	int AddDependency(const char* filename, const char* dependency);
}

#endif
