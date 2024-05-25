# TODO

## Get Dependency Graph
- Have a function taking a list of dependency repos
  void generateDependencyGraph(const std::list<std::string>& dependencies, Node* node);
- For each dependency, generate a Node and att to the root Node. Then find package.yaml for all children and add them to the parent node and so on
- For each dependency, store a list of available tags (versions)
- When the graph has been completed, for each dependency resolve which one to use by matching versions