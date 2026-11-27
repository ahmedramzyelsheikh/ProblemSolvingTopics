# Phase 8 · Advanced trees

Phase 4 rooted trees, walked them and turned subtrees into ranges. This phase answers questions about **paths** and
about **every root at once**: lowest common ancestors and jumps, path queries with updates, statistics of every
subtree, and offline path queries with Mo's algorithm.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [LCA and binary lifting](01-lca-and-binary-lifting/README.md) | LCA, distances, `k`-th ancestor and `k`-th vertex on a path; `O(1)` LCA with an Euler tour; `k` steps in a functional graph |
| 02 | [Mo's algorithm on trees](02-mo-on-trees/README.md) | offline path queries (distinct values, counts) with the entry/exit order and toggles |
| 03 | [Rerooting](03-rerooting/README.md) | a value for every possible root in two passes: sums of distances, eccentricities, edge reversals |
| 04 | [Small-to-large merging](04-small-to-large/README.md) | per-subtree sets and counts in `O(n log n)`: merging smaller into larger, the sack |
| 05 | [Heavy-light decomposition](05-heavy-light-decomposition/README.md) | path and subtree queries with updates through `O(log n)` chains and a segment tree |

| Need | Static tree | With updates |
|---|---|---|
| LCA / distance | binary lifting, Euler tour + sparse table | HLD |
| path sum / max | lifting with aggregates, prefix sums on root paths | HLD + segment tree |
| subtree sum | Euler tour prefix sums (04.04) | Euler tour + Fenwick / HLD |
| distinct values on paths | Mo on trees | Mo on trees with time |
| per-subtree sets / modes | small-to-large, sack, segment tree merging (07.10) | — |

Coming next in this phase: centroid decomposition, virtual trees, implicit treaps, splay trees and link-cut trees.

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
