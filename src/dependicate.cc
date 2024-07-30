// SPDX-License-Identifier: GPL-2.0-only

#include <dependicate/dependicate.h>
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

dependicate::Config* config = nullptr;
dependicate::Database* db = nullptr;
char lockFilePath[256] = {0};

extern "C" {
	dependicate_handle_t* Dependicate_Initialize(const char* config_filename) {
		dependicate_handle_t* handle = (dependicate_handle_t*)malloc(sizeof(dependicate_handle_t));

		config = new dependicate::Config();
		switch (config->load(config_filename)) {
			case dependicate::ErrorCode::CreateDirectory:
				snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "could not create cache directory");
			break;
			default:
			break;
		}

		db = new dependicate::Database();
		db->load(config->core.cache.c_str());

		return handle;
	}

	void Dependicate_Release(dependicate_handle_t* h) {
		delete db;
		db = nullptr;

		delete config;
		config = nullptr;

		free(h);
	}

	int Dependicate_Run(const char* name, const char* working_directory) {
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (!std::filesystem::exists(packageFile)) {
			snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "no file found `%s´", packageFile.c_str());
			return dependicate::ErrorCode::FileNotFound;
		}

		dependicate::Package p;
		dependicate::ReadPackage(packageFile.string().c_str(), p);
		auto itr = p.scripts.find(name);
		if (itr != p.scripts.end()) {
			std::stringstream result;
			dependicate::CmdExecutor::exec(itr->second.c_str(), result);
			printf("%s", result.str().c_str());
		} else {
			snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "no script with name `%s´ found", name);
			return dependicate::ErrorCode::NotFound;
		}
		return dependicate::ErrorCode::NoError;
	}

	int Dependicate_Init(const char* package_name, const char* working_directory) {
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(packageFile)) {
			snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "package already initialized");
			return dependicate::ErrorCode::FileExists;
		}
		
		std::ofstream file(packageFile);
		if (!file) {
			snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "could not create `%s´", packageFile.c_str());
			return dependicate::ErrorCode::CreateFile;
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

		return dependicate::ErrorCode::NoError;
	}

	int Dependicate_Get(const char* repos) {
		if (repos == NULL) {
			return dependicate::ErrorCode::NoRepos;
		}

		std::vector<std::string> reposToClone;
		dependicate::String::split(repos, ',', reposToClone);
	
		dependicate::DependencyResolver dr;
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
						paths << dependicate::String::getStringRightOf(entry.path(), config->core.cache).c_str();
					}
				}
			}
		}
	}

	int Dependicate_List(char* result, unsigned int length) {
		std::stringstream paths;
		listPackages(std::filesystem::path(config->core.cache), paths);

		strncpy(result, paths.str().c_str(), length);

		return dependicate::ErrorCode::NoError;
	}

	const char* Dependicate_LastError() {
		return dependicate::Error::last;
	}

	void Dependicate_SetVerboseLogging(int enabled) {
		dependicate::Logging::verbose = enabled != 0;
	}

	int Depencicate_Install(const char* working_directory) {
		std::filesystem::path lockFile = std::filesystem::path(working_directory) / "package-lock.yaml";
		std::filesystem::path packageFile = std::filesystem::path(working_directory) / "package.yaml";
		if (std::filesystem::exists(lockFile)) {
			if (dependicate::Logging::verbose) {
				printf("debug: found lock file `%s´\n", lockFile.string().c_str());
			}
			dependicate::PackageLock pl;
			int result = dependicate::ReadPackageLock(lockFile.string().c_str(), pl);
			if (result == dependicate::ErrorCode::NoError) {
				std::vector<dependicate::Uri> repos;
				for (const auto& d : pl.dependencies) {
					repos.push_back(dependicate::Uri(d.source));
				}
				dependicate::DependencyResolver dr;
				result = dr.fetchRepos(repos, config->core.cache.c_str());
			}
			return result;
		} else if (std::filesystem::exists(packageFile)) {
			if (dependicate::Logging::verbose) {
				printf("debug: no lock file found, resolving `%s´\n", packageFile.string().c_str());
			}
			dependicate::Package p;
			dependicate::ReadPackage(packageFile.string().c_str(), p);
			if (!p.dependencies.empty()) {
				std::stringstream repos;
				for (const auto& d : p.dependencies) {
					if (!repos.str().empty()) {
						repos << ",";
					}
					repos << d.source;
				}
				strncpy(lockFilePath, lockFile.string().c_str(), sizeof(lockFilePath));
				return Dependicate_Get(repos.str().c_str());
			}
			return dependicate::ErrorCode::NoError;
		} else {
			snprintf(dependicate::Error::last, sizeof(dependicate::Error::last), "neither `package.yaml´ nor `package-lock.yaml´ was found in the directory `%s´", working_directory);
			return dependicate::ErrorCode::FileNotFound;
		}
	}
}
