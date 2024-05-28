// SPDX-License-Identifier: GPL-2.0-only

#include <pakki/pakki.h>
#include <filesystem>
#include <stdio.h>
#include <fstream>
#include <cstring>
#include "config.h"
#include "logging.h"
#include "database.h"
#include "packagelock.h"
#include "dependencyresolver.h"
#include "cmdexecutor.h"
#include "str.h"
#include "err.h"
#include "package.h"

pakki::Config* config = nullptr;
pakki::Database* db = nullptr;
char lockFilePath[256] = {0};

extern "C" {
	pakki_handle_t* Pakki_Initialize(const char* config_filename) {
		pakki_handle_t* handle = (pakki_handle_t*)malloc(sizeof(pakki_handle_t));

		config = new pakki::Config();
		switch (config->load(config_filename)) {
			case pakki::ErrorCode::CreateDirectory:
				snprintf(pakki::Error::last, sizeof(pakki::Error::last), "could not create cache directory");
			break;
			default:
			break;
		}

		db = new pakki::Database();
		db->load(config->core.cache.c_str());

		return handle;
	}

	void Pakki_Release(pakki_handle_t* h) {
		delete db;
		db = nullptr;

		delete config;
		config = nullptr;

		free(h);
	}

	int Pakki_Run(const char* name, const char* working_directory) {
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (!std::filesystem::exists(packageFile)) {
			snprintf(pakki::Error::last, sizeof(pakki::Error::last), "no file found `%s´", packageFile.c_str());
			return pakki::ErrorCode::FileNotFound;
		}

		pakki::Package p;
		pakki::ReadPackage(packageFile.string().c_str(), p);
		auto itr = p.scripts.find(name);
		if (itr != p.scripts.end()) {
			std::stringstream result;
			pakki::CmdExecutor::exec(itr->second.c_str(), result);
			printf("%s", result.str().c_str());
		} else {
			snprintf(pakki::Error::last, sizeof(pakki::Error::last), "no script with name `%s´ found", name);
			return pakki::ErrorCode::NotFound;
		}
		return pakki::ErrorCode::NoError;
	}

	int Pakki_Init(const char* package_name, const char* working_directory) {
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(packageFile)) {
			snprintf(pakki::Error::last, sizeof(pakki::Error::last), "package already initialized");
			return pakki::ErrorCode::FileExists;
		}
		
		std::ofstream file(packageFile);
		if (!file) {
			snprintf(pakki::Error::last, sizeof(pakki::Error::last), "could not create `%s´", packageFile.c_str());
			return pakki::ErrorCode::CreateFile;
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

		return pakki::ErrorCode::NoError;
	}

	int Pakki_Get(const char* repos) {
		if (repos == NULL) {
			return pakki::ErrorCode::NoRepos;
		}

		std::vector<std::string> reposToClone;
		pakki::String::split(repos, ',', reposToClone);
	
		pakki::DependencyResolver dr;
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
						paths << pakki::String::getStringRightOf(entry.path(), config->core.cache).c_str();
					}
				}
			}
		}
	}

	int Pakki_List(char* result, unsigned int length) {
		std::stringstream paths;
		listPackages(std::filesystem::path(config->core.cache), paths);

		strncpy(result, paths.str().c_str(), length);

		return pakki::ErrorCode::NoError;
	}

	const char* Pakki_LastError() {
		return pakki::Error::last;
	}

	void Pakki_SetVerboseLogging(int enabled) {
		pakki::Logging::verbose = enabled != 0;
	}

	int Pakki_Install(const char* working_directory) {
		std::filesystem::path lockFile = std::filesystem::path(working_directory) / "package-lock.yaml";
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(lockFile)) {
			if (pakki::Logging::verbose) {
				printf("debug: found lock file `%s´\n", lockFile.string().c_str());
			}
			pakki::PackageLock pl;
			int result = pakki::ReadPackageLock(lockFile.string().c_str(), pl);
			if (result == pakki::ErrorCode::NoError) {
				std::vector<pakki::Uri> repos;
				for (const auto& d : pl.dependencies) {
					repos.push_back(pakki::Uri(d.source));
				}
				pakki::DependencyResolver dr;
				result = dr.fetchRepos(repos, config->core.cache.c_str());
			}
			return result;
		} else if (std::filesystem::exists(packageFile)) {
			if (pakki::Logging::verbose) {
				printf("debug: no lock file found, resolving `%s´\n", packageFile.string().c_str());
			}
			pakki::Package p;
			pakki::ReadPackage(packageFile.string().c_str(), p);
			if (!p.dependencies.empty()) {
				std::stringstream repos;
				for (const auto& d : p.dependencies) {
					if (!repos.str().empty()) {
						repos << ",";
					}
					repos << d.source;
				}
				strncpy(lockFilePath, lockFile.string().c_str(), sizeof(lockFilePath));
				return Pakki_Get(repos.str().c_str());
			}
			return pakki::ErrorCode::NoError;
		} else {
			snprintf(pakki::Error::last, sizeof(pakki::Error::last), "neither `package.yaml´ nor `package-lock.yaml´ was found in the directory `%s´", working_directory);
			return pakki::ErrorCode::FileNotFound;
		}
	}
}
