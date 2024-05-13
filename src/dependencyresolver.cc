#include "dependencyresolver.h"
#include "node.h"
#include "gitsource.h"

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
		for (auto r : repos) {
			traverse(r);
		}
		return mRoot;
	}
	
	Node* DependencyResolver::traverse(const std::string& repo) {
		ISource* source = new GitSource();

		delete source;

		return nullptr;
	}
}
