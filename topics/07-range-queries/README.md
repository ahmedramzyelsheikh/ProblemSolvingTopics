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

| Need | Static | Point updates | Range updates |
|---|---|---|---|
| sum | prefix sums (01.06) | Fenwick, segment tree | Fenwick (two trees), lazy segment tree |
| min / max / gcd | sparse table | segment tree | lazy segment tree |
| k-th smallest in the whole set | sort | Fenwick / ordered set | — |

Coming next in this phase: Mo's algorithm, persistent, dynamic and mergeable segment trees, segment tree beats, merge
sort trees and wavelet trees.

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
