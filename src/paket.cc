// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <filesystem>
#include <stdio.h>
#include <vector>
#include <fstream>
#include <cstring>
#include "config.h"
#include "logging.h"
#include "database.h"
#include "uri.h"
#include "gitsource.h"
#include "packagelock.h"
#include "dependencyresolver.h"
#include "str.h"
#include "err.h"
#include "package.h"

pkt::Config* config = nullptr;
pkt::Database* db = nullptr;
char lockFilePath[256] = {0};

extern "C" {
	pkt_handle_t* Pkt_Initialize(const char* config_filename) {
		pkt_handle_t* handle = (pkt_handle_t*)malloc(sizeof(pkt_handle_t));

		config = new pkt::Config();
		switch (config->load(config_filename)) {
			case pkt::ErrorCode::CreateDirectory:
				snprintf(pkt::Error::last, sizeof(pkt::Error::last), "could not create cache directory");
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

	int Pkt_Init(const char* package_name) {
		if (std::filesystem::exists("package.yaml")) {
			snprintf(pkt::Error::last, sizeof(pkt::Error::last), "package already initialized");
			return pkt::ErrorCode::FileExists;
		}
		
		std::ofstream file("package.yaml");
		if (!file) {
			snprintf(pkt::Error::last, sizeof(pkt::Error::last), "could not create `package.yaml`");
			return pkt::ErrorCode::CreateFile;
		}

		file << "name: My Package" << std::endl;
		file << "description: This is my package" << std::endl;
		file << "package: " << package_name << std::endl;
		file << "version: 0.1.0" << std::endl;
		file << "authors:" << std::endl;
		file << "  - name: John Doe" << std::endl;
		file << "    email: john.doe@example.com" << std::endl;
		file << "license: NOASSERTION";

		file.close();

		return pkt::ErrorCode::NoError;
	}

	int Pkt_Add(const char* repo, const char* working_directory) {
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(packageFile)) {
			if (pkt::Logging::verbose) {
				printf("debug: no lock file found, resolving `%s`\n", packageFile.string().c_str());
			}
			pkt::Package p;
			pkt::ReadPackage(packageFile.string().c_str(), p);
			p.dependencies.push_back(pkt::Dependency{
				.source = repo
			});
			// TODO: pkt::WritePackage(p, packageFile.string().c_str());
			return pkt::ErrorCode::NoError;
		} else {
			return pkt::ErrorCode::FileNotFound;
		}
	}

	int Pkt_Get(const char* repos) {
		if (repos == NULL) {
			return pkt::ErrorCode::NoRepos;
		}

		std::vector<std::string> reposToClone;
		pkt::String::split(repos, ',', reposToClone);
	
		pkt::DependencyResolver dr;
		int result = dr.installDependencies(reposToClone, config->core.cache.c_str(), lockFilePath);

		return result;
	}

	void listPackages(const std::filesystem::path& path, std::stringstream& paths) {
		if (std::filesystem::exists(path) && std::filesystem::is_directory(path)) {
			for (const auto& entry : std::filesystem::directory_iterator(path)) {
				if (std::filesystem::is_directory(entry.status())) {
					if (entry.path().filename().string().find('#') == std::string::npos) {
						listPackages(entry.path(), paths);
					} else {
						if (!paths.str().empty()) {
							paths << ",";
						}
						paths << pkt::String::getStringRightOf(entry.path(), config->core.cache).c_str();
					}
				}
			}
		}
	}

	int Pkt_List(char* result, unsigned int length) {
		std::stringstream paths;
		listPackages(std::filesystem::path(config->core.cache), paths);

		strncpy(result, paths.str().c_str(), length);

		return pkt::ErrorCode::NoError;
	}

	const char* Pkt_LastError() {
		return pkt::Error::last;
	}

	void Pkt_SetVerboseLogging(int enabled) {
		pkt::Logging::verbose = enabled != 0;
	}

	int Pkt_Install(const char* working_directory) {
		std::filesystem::path lockFile = std::filesystem::path(working_directory) / "package-lock.yaml";
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(lockFile)) {
			if (pkt::Logging::verbose) {
				printf("debug: found lock file `%s`\n", lockFile.string().c_str());
			}
			pkt::PackageLock pl;
			int result = pkt::ReadPackageLock(lockFile.string().c_str(), pl);
			if (result == pkt::ErrorCode::NoError) {
				std::vector<pkt::Uri> repos;
				for (const auto& d : pl.dependencies) {
					repos.push_back(pkt::Uri(d.source));
				}
				pkt::DependencyResolver dr;
				result = dr.fetchRepos(repos, config->core.cache.c_str());
			}
			return result;
		} else if (std::filesystem::exists(packageFile)) {
			if (pkt::Logging::verbose) {
				printf("debug: no lock file found, resolving `%s`\n", packageFile.string().c_str());
			}
			pkt::Package p;
			pkt::ReadPackage(packageFile.string().c_str(), p);
			if (!p.dependencies.empty()) {
				std::stringstream repos;
				for (const auto& d : p.dependencies) {
					if (!repos.str().empty()) {
						repos << ",";
					}
					repos << d.source;
				}
				strncpy(lockFilePath, lockFile.string().c_str(), sizeof(lockFilePath));
				return Pkt_Get(repos.str().c_str());
			}
			return pkt::ErrorCode::NoError;
		} else {
			return pkt::ErrorCode::FileNotFound;
		}
	}
}
