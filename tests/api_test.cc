// SPDX-License-Identifier: GPL-2.0-only

#include <paket/paket.h>
#include <unit-check/uc.h>
#include "sourcepackage.h"
#include "dependencyresolver.h"
#include "uri.h"

TEST(Paket) {
	pkt_handle_t* handle = Pkt_Initialize("samples/config");

	//Pkt_Get("git://localhost/user/a@1.0.0");
	//Pkt_List();

	pkt::DependencyResolver* dr = new pkt::DependencyResolver();
	std::vector<std::string> deps;
	deps.push_back("git://localhost/user/a");
	dr->getDependencies(deps, "/tmp/paket");
	delete dr;

	Pkt_Release(handle);
}
