// SPDX-License-Identifier: GPL-2.0-only

#include <package.h>
#include <unit-check/uc.h>

TEST(Package_Parse) {
	dependicate::Package p;
	dependicate::ReadPackage("samples/package.yaml", p);

	ASSERT_TRUE(p.name == "Bunten", "name");
	ASSERT_TRUE(p.description == "A sample package for libdependicate.", "description");
	ASSERT_TRUE(p.package == "com.example.bunten", "package");
	ASSERT_TRUE(p.url == "https://git.sr.ht/~klahr/bunten", "url");
	ASSERT_TRUE(p.readme == "https://git.sr.ht/~klahr/bunten/README.md", "readme");
	ASSERT_TRUE(p.changelog == "https://git.sr.ht/~klahr/bunten/CHANGELOG.md", "changelog");
	ASSERT_TRUE(p.documentation == "https://example.com/docs", "documentation");
	ASSERT_TRUE(p.license == "GPL-2.0-only", "license");
	ASSERT_TRUE(p.version == "1.0.0", "version");
	ASSERT_TRUE(p.authors[0].name == "John Doe", "authors[0].name");
	ASSERT_TRUE(p.authors[0].email == "john.doe@example.com", "authors[0].email");
	ASSERT_TRUE(p.languages["go"] == ">=1.22", "languages.go");
	ASSERT_TRUE(p.compatibility.os[0].name == "linux", "compatibility.os.name");
	ASSERT_TRUE(p.compatibility.os[0].versions[0] == "Arch Linux", "compatibility.os.versions[0]");
	ASSERT_TRUE(p.compatibility.arch[0] == "x86_64", "compatibility.arch[0]");
	ASSERT_TRUE(p.dependencies[0].package == "com.example.bunten-dep", "dependencies[0].package");
	ASSERT_TRUE(p.dependencies[0].source == "https://git.sr.ht/~klahr/bunten-dep@1.0.0", "dependencies[0].source");
	ASSERT_TRUE(p.dependencies[1].when == "os.name == 'linux'", "dependencies[1].when");
	ASSERT_TRUE(p.dependencies[2].checksum == "sha256:f0e4c2f76c58916ec258f246851bea091d14d4247a2fc3e18694461b1816e13b", "dependencies[2].checksum");
	ASSERT_TRUE(p.build.image == "archlinux", "build.image");
	ASSERT_TRUE(p.build.packages[0] == "clang", "build.packages[0]");
	ASSERT_TRUE(p.build.run == "make\n", "build.run");
	ASSERT_TRUE(p.hooks.pre_build == "echo \"Building...\"\n", "hooks.pre-build");
	ASSERT_TRUE(p.hooks.post_build == "echo \"Build complete\"\n", "hooks.pre-build");
	ASSERT_TRUE(p.x_fields["min-version"] == "6000.0.0", "x-fields.min-version");
	ASSERT_TRUE(p.x_fields["max-version"] == "6000.0.0", "x-fields.max-version");
}
