# Phase 5 · Graphs I: traversal

How to store a graph and walk it. Breadth-first and depth-first search are the two engines behind almost every graph
algorithm; this phase builds them carefully (iteratively, with the right invariants) and then applies them to the
standard questions: shortest paths without weights, connectivity, grids, 0/1 weights, ordering a DAG, finding cycles
and two-colouring.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Graph representations](01-graph-representations/README.md) | adjacency lists, matrix, edge list, compressed rows; degrees; implicit graphs |
| 02 | [Breadth-first search](02-breadth-first-search/README.md) | unweighted shortest paths, path reconstruction, multi-source BFS, BFS over states |
| 03 | [Depth-first search and components](03-depth-first-search-and-components/README.md) | iterative DFS, entry/exit times, edge types, connected components |
| 04 | [Grid graphs](04-grid-graphs/README.md) | flood fill, grid BFS with walls, shortest move sequences, multi-source on grids |
| 05 | [0-1 BFS](05-zero-one-bfs/README.md) | shortest paths when every edge costs 0 or 1, with a deque |
| 06 | [Topological sort](06-topological-sort/README.md) | Kahn's algorithm, DFS order, the lexicographically smallest order, cycle rejection |
| 07 | [Cycle detection](07-cycle-detection/README.md) | find an actual cycle in a directed or undirected graph (loops and parallel edges included) |
| 08 | [Bipartite graphs](08-bipartite-graphs/README.md) | two-colour a graph or return an odd cycle as proof |

Weighted shortest paths (Dijkstra, Bellman–Ford), minimum spanning trees, strongly connected components, bridges and
Euler paths are Phase 6. Dynamic programming over a topological order (longest path, counting paths in a DAG) is
Phase 9.

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
