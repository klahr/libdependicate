// SPDX-License-Identifier: GPL-2.0-only

#include "package.h"
#include "err.h"
#include <yaml-cpp/yaml.h>
#include <fstream>

#define PAKKI_READ_STRING_VALUE(key) if (package[#key]) { p.key = package[#key].as<std::string>(); }

namespace pakki {
	int ReadPackage(const char* filename, Package& p) {
		YAML::Node package = YAML::LoadFile(filename);

		PAKKI_READ_STRING_VALUE(name);
		PAKKI_READ_STRING_VALUE(description);
		PAKKI_READ_STRING_VALUE(package);
		PAKKI_READ_STRING_VALUE(url);
		PAKKI_READ_STRING_VALUE(readme);
		PAKKI_READ_STRING_VALUE(changelog);
		PAKKI_READ_STRING_VALUE(documentation);
		PAKKI_READ_STRING_VALUE(license);
		PAKKI_READ_STRING_VALUE(version);

		if (package["authors"] && package["authors"].IsSequence()) {
			for (std::size_t i = 0; i < package["authors"].size(); ++i) {
				std::string name;
				std::string email;
				if (package["authors"][i]["name"]) {
					name = package["authors"][i]["name"].as<std::string>();
				}
				if (package["authors"][i]["email"]) {
					email = package["authors"][i]["email"].as<std::string>();
				}
				p.authors.push_back(Author{
					.name = name,
					.email = email
				});
			}
		}

		if (package["support"]) {
			if (package["support"]["url"]) {
				p.support.url = package["support"]["url"].as<std::string>();
			}
			if (package["support"]["email"]) {
				p.support.email = package["support"]["email"].as<std::string>();
			}
		}

		if (package["languages"] && package["languages"].IsMap()) {
			for (YAML::const_iterator itr = package["languages"].begin(); itr != package["languages"].end(); ++itr) {
				p.languages[itr->first.as<std::string>()] = itr->second.as<std::string>();
			}	
		}

		if (package["compatibility"]) {
			if (package["compatibility"]["os"] && package["compatibility"]["os"].IsSequence()) {
				for (std::size_t i = 0; i < package["compatibility"]["os"].size(); ++i) {
					p.compatibility.os.push_back(Os());
					Os& os = p.compatibility.os.back();
					if (package["compatibility"]["os"][i]["name"]) {
						os.name = package["compatibility"]["os"][i]["name"].as<std::string>();
					}
					if (package["compatibility"]["os"][i]["versions"] && package["compatibility"]["os"][i]["versions"].IsSequence()) {
						for (std::size_t j = 0; j < package["compatibility"]["os"][i]["versions"].size(); ++j) {
							os.versions.push_back(package["compatibility"]["os"][i]["versions"][j].as<std::string>());
						}
					}
				}
			}
			if (package["compatibility"]["arch"] && package["compatibility"]["arch"].IsSequence()) {
				for (std::size_t i = 0; i < package["compatibility"]["arch"].size(); ++i) {
					p.compatibility.arch.push_back(package["compatibility"]["arch"][i].as<std::string>());
				}
			}
		}

		if (package["dependencies"] && package["dependencies"].IsSequence()) {
			for (std::size_t i = 0; i < package["dependencies"].size(); ++i) {
				p.dependencies.push_back(Dependency());
				Dependency& d = p.dependencies.back();
				if (package["dependencies"][i]["package"]) {
					d.package = package["dependencies"][i]["package"].as<std::string>();
				}
				if (package["dependencies"][i]["source"]) {
					d.source = package["dependencies"][i]["source"].as<std::string>();
				}
				if (package["dependencies"][i]["when"]) {
					d.when = package["dependencies"][i]["when"].as<std::string>();
				}
				if (package["dependencies"][i]["checksum"]) {
					d.checksum = package["dependencies"][i]["checksum"].as<std::string>();
				}
			}
		}

		if (package["build"]) {
			if (package["build"]["image"]) {
				p.build.image = package["build"]["image"].as<std::string>();
			}
			if (package["build"]["packages"] && package["build"]["packages"].IsSequence()) {
				for (std::size_t i = 0; i < package["build"]["packages"].size(); ++i) {
					p.build.packages.push_back(package["build"]["packages"][i].as<std::string>());
				}
			}
			if (package["build"]["run"]) {
				p.build.run = package["build"]["run"].as<std::string>();
			}
		}

		if (package["hooks"]) {
			if (package["hooks"]["pre-build"]) {
				p.hooks.pre_build = package["hooks"]["pre-build"].as<std::string>();
			}
			if (package["hooks"]["post-build"]) {
				p.hooks.post_build = package["hooks"]["post-build"].as<std::string>();
			}
		}

		if (package["x-fields"] && package["x-fields"].IsMap()) {
			for (YAML::const_iterator itr = package["x-fields"].begin(); itr != package["x-fields"].end(); ++itr) {
				p.x_fields[itr->first.as<std::string>()] = itr->second.as<std::string>();
			}	
		}

		return ErrorCode::NoError;
	}

	int AddDependency(const char* filename, const char* dependency) {
		Package p;
		YAML::Node package = YAML::LoadFile(filename);

		if (!package["dependencies"]) {
			package["dependencies"] = YAML::Node(YAML::NodeType::Sequence);
		}

		for (std::size_t i = 0; i < package["dependencies"].size(); ++i) {
			if (package["dependencies"][i]["source"].as<std::string>() == dependency) {
				snprintf(pakki::Error::last, sizeof(pakki::Error::last), "dependency `%s´ is already added", dependency);
				return ErrorCode::Exists;
			}
		}

		YAML::Node node;
		node["source"] = dependency;
		package["dependencies"].push_back(node);
		std::ofstream file(filename);
		file << package;
		file.close();

		return ErrorCode::NoError;
	}
}
