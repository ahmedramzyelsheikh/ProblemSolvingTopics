# Phase 4 · Trees, DSU and tries

Trees are the first non-linear structure: one root, no cycles, exactly one path between any two vertices. This phase
covers the tools that work on a tree directly — traversals, search trees, diameters and Euler tours — and two tree-shaped
data structures that appear everywhere: the disjoint set union and the trie.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Tree representation and traversals](01-tree-traversals/README.md) | root a tree without recursion; parents, depths, subtree sizes; pre/in/post/level order; rebuild from two orders |
| 02 | [Binary search trees](02-binary-search-trees/README.md) | search, insert, delete, lower bound; validate a BST; know why balance matters |
| 03 | [Tree diameter and centre](03-tree-diameter-and-centre/README.md) | longest path by two searches, eccentricities, centre by peeling leaves |
| 04 | [Euler tour and subtree ranges](04-euler-tour/README.md) | turn subtrees into array ranges, `O(1)` ancestor checks, static subtree sums |
| 05 | [Disjoint set union](05-disjoint-set-union/README.md) | union by size and path compression; components, sizes, redundant edges |
| 06 | [DSU variants: rollback, weighted, parity](06-dsu-variants/README.md) | undo unions, keep value differences, check bipartiteness online |
| 07 | [Tries](07-tries/README.md) | count words and prefixes, autocomplete, dictionary searches |
| 08 | [Binary trie for XOR queries](08-binary-trie/README.md) | maximum / minimum XOR pair, count XORs below a bound, maximum XOR subarray |

Graph searches on general graphs (BFS, DFS with visited arrays, cycles) come in Phase 5; here the graph is always a
tree, so "skip the parent" replaces the visited array. Range data structures over the Euler tour (Fenwick and segment
trees) come in Phase 7, and LCA, rerooting and the heavier tree techniques in Phase 8.

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
