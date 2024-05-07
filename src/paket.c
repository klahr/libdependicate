// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <git2.h>
#include <stdio.h>

int Pkt_Get(const char* repo) {
	if (repo == NULL) {
		return -1;
	}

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
