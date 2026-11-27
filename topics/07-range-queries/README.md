# Phase 7 · Range queries

Answer questions about subarrays — sums, minima, counts, order statistics — while the array changes. Each structure
trades build time, memory and update support differently; knowing which one fits is most of the work.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Sparse table](01-sparse-table/README.md) | `O(1)` range min / max / gcd on a static array; disjoint sparse table for any associative operation |
| 02 | [Fenwick tree](02-fenwick-tree/README.md) | point update + prefix sum, range update + range sum, 2D sums, binary descent |
| 03 | [Segment tree](03-segment-tree/README.md) | any monoid: point update, range query, "first position where…" descents |
| 04 | [Lazy propagation](04-lazy-propagation/README.md) | range add and range assign with sum / min / max queries, composing tags |
| 05 | [Sqrt decomposition](05-sqrt-decomposition/README.md) | blocks of `√n` for updates and queries that do not fit a tree |
| 06 | [Ordered sets and order statistics](06-ordered-sets/README.md) | rank, `k`-th smallest and counts in a dynamic multiset |
| 07 | [Mo's algorithm](07-mo-algorithm/README.md) | offline range queries with add / remove, with point updates via a time dimension |
| 08 | [Persistent segment tree](08-persistent-segment-tree/README.md) | keep every version; online `k`-th smallest and distinct counts in ranges |
| 09 | [Dynamic segment tree](09-dynamic-segment-tree/README.md) | coordinates up to `10¹⁸` without compression, nodes created on demand |
| 10 | [Segment tree merging](10-segment-tree-merging/README.md) | merge value-trees of subtrees or components in `O(n log U)` total |
| 11 | [Segment tree beats](11-segment-tree-beats/README.md) | range chmin / chmax / add with sums; pruning for mod and similar updates |
| 12 | [Merge sort tree](12-merge-sort-tree/README.md) | count values `< x` in a range online with sorted nodes |
| 13 | [Wavelet tree](13-wavelet-tree/README.md) | `k`-th smallest, rank and range counts in `O(log V)` on a static array |

| Need | Static | Point updates | Range updates |
|---|---|---|---|
| sum | prefix sums (01.06) | Fenwick, segment tree | Fenwick (two trees), lazy segment tree |
| min / max / gcd | sparse table | segment tree | lazy segment tree |
| k-th smallest in the whole set | sort | Fenwick / ordered set | — |
| k-th smallest in a range | wavelet, persistent tree, merge sort tree | sqrt blocks, offline | — |
| distinct values in a range | persistent tree, offline Fenwick, Mo | Mo with updates | — |
| huge coordinates, online | — | dynamic segment tree | dynamic tree with lazy tags |
| chmin / chmax with sums | — | — | segment tree beats |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
