// SPDX-License-Identifier: GPL-2.0-only

#include "package.h"
#include <yaml-cpp/yaml.h>

#define PKT_READ_STRING_VALUE(key) if (package[#key]) { p.key = package[#key].as<std::string>(); }

namespace pkt {
	int ReadPackage(const char* filename, Package& p) {
		YAML::Node package = YAML::LoadFile(filename);

		PKT_READ_STRING_VALUE(name);
		PKT_READ_STRING_VALUE(description);
		PKT_READ_STRING_VALUE(package);
		PKT_READ_STRING_VALUE(url);
		PKT_READ_STRING_VALUE(readme);
		PKT_READ_STRING_VALUE(changelog);
		PKT_READ_STRING_VALUE(documentation);
		PKT_READ_STRING_VALUE(license);
		PKT_READ_STRING_VALUE(version);

		if (package["authors"]) {
			if (package["authors"].Type() == YAML::NodeType::Sequence) {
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
		}

		return 0;
	}
}
