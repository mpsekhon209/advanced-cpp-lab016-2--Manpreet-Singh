# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- inDegree
- outDegree
- bfs
- dfs
- hasPath
- shortestPath
- stronglyConnectedComponents
- isStronglyConnected

## Analysis questions
Explain:
- the difference between BFS and DFS;
- why SCC detection is useful in dependency graphs and social networks;
- how adjacency maps improve lookup and update operations;
- the complexity of traversal and SCC computation;
- how shortest-path algorithms differ from simple reachability checks.

## Writing prompt
Describe when a directed graph is more suitable than an undirected graph, and explain how SCCs reveal the structure of strongly connected regions in a network.

## Representation and complexity
The graph stores each vertex's outgoing edges in a hash map from destination
to weight. It is directed, so `A -> B` does not imply `B -> A`. The adjacency
maps use O(V + E) space and provide average O(1) vertex and edge lookup,
insertion, and edge removal. Adding an edge creates either endpoint if it is
not already present. Removing a vertex scans the remaining edges and takes
O(V + E). In-degree calculation scans vertices (O(V) average); out-degree is
available from the vertex's adjacency map in O(1).

BFS explores one level at a time; DFS follows a branch before backtracking.
Both visit reachable vertices and edges in O(V + E) time and use O(V)
additional space. Reachability uses BFS. Shortest path also considers edge
weights, so the route with the fewest edges may not have the least total cost.
This implementation uses Bellman-Ford, taking O(VE) time and O(V) auxiliary
space; it supports negative edges and reports a negative cycle when that
cycle can affect the requested destination.

Strongly connected components (SCCs) partition vertices into maximal groups
where every vertex can reach every other. The implementation uses Kosaraju's
two-pass algorithm: it records DFS finishing order, reverses every edge, then
traverses in reverse finishing order. SCC computation takes O(V + E) time and
O(V + E) space. In a dependency graph, SCCs can reveal circular dependencies;
in a directed social network, they identify groups with mutual reachability.

For example, directed edges are appropriate for one-way roads, web links, or
follow relationships. A weighted edge can represent travel time or cost,
which distinguishes routes that have the same reachability but different
real-world expense.
