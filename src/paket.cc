// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <git2.h>
#include <stdio.h>
#include "config.h"
#include "database.h"
#include "uri.h"
#include "gitsource.h"

pkt::Config* config = nullptr;
pkt::Database* db = nullptr;

extern "C" {
	pkt_handle_t* Pkt_Initialize(const char* config_filename) {
		pkt_handle_t* handle = (pkt_handle_t*)malloc(sizeof(pkt_handle_t));

		config = new pkt::Config();
		config->load(config_filename);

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

	int Pkt_Get(const char* repo) {
		if (repo == NULL) {
			return -1;
		}

		pkt::Uri uri(repo);
		pkt::ISource* source = new pkt::GitSource();
		source->get(uri, config->core.cache.c_str());
		return 0;

		git_libgit2_init();

		git_repository* r = NULL;

		int err = git_clone(&r, repo, "./repos", NULL);
		if (err != 0) {
			const git_error* e = git_error_last();
			printf("err: %d: %s\n", err, e && e->message ? e->message : "Unknown");
			return -2;
		}

		git_repository_free(r);
		git_libgit2_shutdown();

		return 0;
	}
}
