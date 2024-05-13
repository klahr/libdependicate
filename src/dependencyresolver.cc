#include "dependencyresolver.h"
#include "node.h"
#include "uri.h"
#include "gitsource.h"
#include "sourcepackage.h"

namespace pkt {
	DependencyResolver::DependencyResolver()
		: mRoot(new Node())
	{
		mRoot->name = "root";
		mRoot->type = Node::Type::Root;
	}
	
	DependencyResolver::~DependencyResolver() {
		delete mRoot;
	}

	Node* DependencyResolver::getGraph(const std::vector<std::string>& repos) {
		std::vector<SourcePackage*> sourcesPackages;
		for (auto r : repos) {
			traverse(r, sourcesPackages);
		}

		for (auto p : sourcesPackages) {
			printf("dependency: %s\n", p->package.name.c_str());
		}

		return mRoot;
	}
	
	void DependencyResolver::traverse(const std::string& repo, std::vector<SourcePackage*>& sourcePackages) {
		ISource* src = new pkt::GitSource();
		SourcePackage* p = src->getSourcePackage(Uri(repo.c_str()));
		sourcePackages.push_back(p);
		delete src;

		for (auto d : p->package.dependencies) {
			traverse(d.source, sourcePackages);
		}
	}
}
