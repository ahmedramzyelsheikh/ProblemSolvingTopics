# Phase 6 · Graphs II: shortest paths, spanning trees and connectivity

Weighted graphs and the deeper structure of graphs: shortest paths with any weights, minimum spanning trees, strongly
connected components, 2-SAT, bridges, articulation points, biconnected components, Euler paths and functional graphs.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Dijkstra's algorithm](01-dijkstra/README.md) | single-source shortest paths with non-negative weights; heap and dense versions; state graphs |
| 02 | [Bellman–Ford and negative cycles](02-bellman-ford-and-negative-cycles/README.md) | negative weights, `−∞` distances, print a negative cycle, at-most-`k`-edges paths |
| 03 | [Floyd–Warshall](03-floyd-warshall/README.md) | all-pairs shortest paths and paths, negative cycles, transitive closure |
| 04 | [Johnson's algorithm](04-johnson/README.md) | all pairs on sparse graphs with negative edges via potentials |
| 05 | [Minimum spanning trees](05-minimum-spanning-trees/README.md) | Kruskal, Prim (heap and dense), Borůvka; cut and cycle properties |
| 06 | [Strongly connected components](06-strongly-connected-components/README.md) | Tarjan and Kosaraju, the condensation DAG in topological order |
| 07 | [2-SAT](07-two-sat/README.md) | turn pairwise boolean constraints into an implication graph and solve it |
| 08 | [Bridges and articulation points](08-bridges-and-articulation-points/README.md) | low-link DFS for critical edges and vertices, multigraphs included |
| 09 | [Biconnected components](09-biconnected-components/README.md) | 2-edge-connected components, blocks, bridge tree and block-cut tree |
| 10 | [Euler paths and circuits](10-euler-paths/README.md) | existence by degrees, Hierholzer, de Bruijn sequences |
| 11 | [Functional graphs](11-functional-graphs/README.md) | cycles and tails of `v → f(v)`, steps between two vertices in `O(1)` |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
