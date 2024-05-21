// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <filesystem>
#include <stdio.h>
#include <vector>
#include "config.h"
#include "database.h"
#include "uri.h"
#include "gitsource.h"
#include "dependencyresolver.h"
#include "str.h"
#include "error.h"

pkt::Config* config = nullptr;
pkt::Database* db = nullptr;

namespace pkt {
	extern char last_error[256];
}

extern "C" {
	pkt_handle_t* Pkt_Initialize(const char* config_filename) {
		pkt_handle_t* handle = (pkt_handle_t*)malloc(sizeof(pkt_handle_t));

		config = new pkt::Config();
		switch (config->load(config_filename)) {
			case pkt::Error::CreateDirectory:
				snprintf(pkt::last_error, sizeof(pkt::last_error), "could not create cache directory");
			break;
			default:
			break;
		}

		db = new pkt::Database();
		db->load(config->core.cache.c_str());

		return handle;
	}

	void Pkt_Release(pkt_handle_t* h) {
		delete db;
		db = nullptr;

		delete config;
		config = nullptr;

		free(h);
	}

	int Pkt_Install(const char* repos) {
		if (repos == NULL) {
			return pkt::Error::NoRepos;
		}

		std::vector<std::string> reposToClone;
		pkt::String::split(repos, ',', reposToClone);
	
		pkt::DependencyResolver* dr = new pkt::DependencyResolver();
		int result = dr->installDependencies(reposToClone, config->core.cache.c_str());
		delete dr;

		return result;
	}

	void listPackages(const std::filesystem::path& path) {
		if (std::filesystem::exists(path) && std::filesystem::is_directory(path)) {
			for (const auto& entry : std::filesystem::directory_iterator(path)) {
				if (std::filesystem::is_directory(entry.status())) {
					if (entry.path().filename().string().find('@') == std::string::npos) {
						listPackages(entry.path());
					} else {
						printf("%s\n", pkt::String::getStringRightOf(entry.path(), config->core.cache).c_str());
					}
				}
			}
		}
	}

	int Pkt_List() {
		listPackages(std::filesystem::path(config->core.cache));
		return pkt::Error::NoError;
	}

	const char* Pkt_LastError() {
		return pkt::last_error;
	}
}
