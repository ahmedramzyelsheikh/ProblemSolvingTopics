# Phase 8 · Advanced trees

Phase 4 rooted trees, walked them and turned subtrees into ranges. This phase answers questions about **paths** and
about **every root at once**: lowest common ancestors and jumps, path queries with updates, statistics of every
subtree, offline path queries with Mo's algorithm, conditions over all pairs of vertices, and the balanced and
self-adjusting trees that keep sequences and whole forests editable.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [LCA and binary lifting](01-lca-and-binary-lifting/README.md) | LCA, distances, `k`-th ancestor and `k`-th vertex on a path; `O(1)` LCA with an Euler tour; `k` steps in a functional graph |
| 02 | [Mo's algorithm on trees](02-mo-on-trees/README.md) | offline path queries (distinct values, counts) with the entry/exit order and toggles |
| 03 | [Rerooting](03-rerooting/README.md) | a value for every possible root in two passes: sums of distances, eccentricities, edge reversals |
| 04 | [Small-to-large merging](04-small-to-large/README.md) | per-subtree sets and counts in `O(n log n)`: merging smaller into larger, the sack |
| 05 | [Heavy-light decomposition](05-heavy-light-decomposition/README.md) | path and subtree queries with updates through `O(log n)` chains and a segment tree |
| 06 | [Centroid decomposition](06-centroid-decomposition/README.md) | count paths over all pairs, nearest marked vertex online, `O(log n)` levels |
| 07 | [Virtual tree](07-virtual-tree/README.md) | compress a tree to `k` key vertices and their LCAs for per-query work |
| 08 | [Implicit treap](08-implicit-treap/README.md) | cut, paste, reverse and range-update sequences in `O(log n)` expected |
| 09 | [Splay tree](09-splay-tree/README.md) | a self-adjusting BST with amortised `O(log n)` rank, select and neighbours |
| 10 | [Link-cut tree](10-link-cut-tree/README.md) | link, cut, re-root and path queries on a changing forest |

| Need | Static tree | With updates |
|---|---|---|
| LCA / distance | binary lifting, Euler tour + sparse table | HLD |
| path sum / max | lifting with aggregates, prefix sums on root paths | HLD + segment tree |
| subtree sum | Euler tour prefix sums (04.04) | Euler tour + Fenwick / HLD |
| distinct values on paths | Mo on trees | Mo on trees with time |
| per-subtree sets / modes | small-to-large, sack, segment tree merging (07.10) | — |
| conditions over all pairs of vertices | centroid decomposition | centroid tree with per-centroid data |
| per-query sets of key vertices | virtual tree | — |
| path queries while edges are added and removed | — | link-cut tree |
| a sequence that is cut, pasted and reversed | — | implicit treap, splay by size |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
