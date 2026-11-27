# 07.12 · Merge sort tree

> A segment tree whose every node stores its range **sorted** — exactly the intermediate arrays of merge sort. A
> range splits into `O(log n)` nodes, and a binary search in each counts the values below `x`: `O(log² n)` per query,
> online, with nothing more than sorting and `lower_bound`.

---

## 1. The idea

```
build(v, lo, hi):  leaf → [a[lo]]; otherwise merge the children's sorted arrays
count_less(l, r, x): Σ over covering nodes of lower_bound(node, x)
kth(l, r, k):       binary search on the answer value with count_less
```

![count less](images/count-less.svg)

Every element appears once per level: `n · (⌈log₂ n⌉ + 1)` stored values.

**Faster counting — fractional cascading.** Store for each element of a node where it would land in each child's
array; one binary search at the root then follows pointers downward, giving `O(log n)` per count.

**Extras in the nodes.** Keep prefix sums of each sorted array to answer "sum of values `< x` in `[l, r)`"; keep any
per-node structure built on a sorted list.

```mermaid
flowchart TD
    A["count / kth by value in a range, online"] --> B{"updates?"}
    B -- no --> C{"which queries?"}
    C -- "count < x, sums of small values" --> D["merge sort tree: O(log² n)"]
    C -- "k-th smallest, many queries" --> E["wavelet (07.13) or persistent tree (07.08)"]
    B -- yes --> F["Fenwick of ordered sets, sqrt blocks (07.05) or offline"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build | `O(n log n)` | `n (log₂ n + 1)` values |
| `count_less`, `count_in` | `O(log² n)` (`O(log n)` with cascading) | — |
| `kth` by binary search on values | `O(log n_values · log² n)` | — |
| prefix sums per node | `O(log² n)` sum of values `< x` | doubles memory |

## 3. When to use

| Signal | Use |
|---|---|
| "how many in `[l, r)` are `< x`", online, static array | merge sort tree |
| online counts when memory is not tight | simplest correct structure |
| sum of values below a threshold in a range | sorted arrays + prefix sums |
| the condition compares two arrays (`prev[i] < l`) | tree over one array, queries on the other |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| point updates | sorted arrays cannot change cheaply | Fenwick / segment tree of ordered sets, sqrt blocks (07.05) |
| queries are offline | `log²` and memory are unnecessary | sort queries by `x` + Fenwick (07.02) |
| many `k`-th queries | `log³ n` per query | wavelet matrix (07.13), persistent tree (07.08) |

## 5. Pitfalls

- Building with repeated `insert`/`sort` per node instead of a linear merge: `O(n log² n)` build.
- `upper_bound` vs `lower_bound`: `< x` uses lower bound, `≤ x` uses upper bound.
- Memory: `2 · 10⁵ · 19` 64-bit values ≈ 30 MB; use 32-bit values when they fit.
- `kth` by binary search must search over the *values present*, not the index range.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`merge_sort_tree.hpp`](../../../cpp/include/range_queries/merge_sort_tree.hpp) | [`merge_sort_tree_test.cpp`](../../../cpp/tests/range_queries/merge_sort_tree_test.cpp) |
| C# | [`MergeSortTree.cs`](../../../csharp/src/Algorithms/RangeQueries/MergeSortTree.cs) | [`MergeSortTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/MergeSortTreeTests.cs) |
| Java | [`MergeSortTree.java`](../../../java/src/main/java/algorithms/rangequeries/MergeSortTree.java) | [`MergeSortTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/MergeSortTreeTest.java) |

Implemented: `MergeSortTree` with `count_less`, `count_in` and `kth` (binary search over the sorted distinct values).
Tests compare all three with sorting the subarray.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 315 · Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) | Hard | `count_less` on a suffix |
| [Codeforces 813E · Army Creation](https://codeforces.com/problemset/problem/813/E) | 2200 | count `prev_k[i] < l` in `[l, r]`, online |
| [Codeforces 538F · A Heap of Heaps](https://codeforces.com/problemset/problem/538/F) | 2200 | children of `v` form a range for every `k` |
| [LeetCode 2179 · Count Good Triplets in an Array](https://leetcode.com/problems/count-good-triplets-in-an-array/) | Hard | smaller before × larger after |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1042D · Petya and Array](https://codeforces.com/problemset/problem/1042/D) | 1800 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums: count `p[j] > p[i] − t`, `j < i` |

## 8. Exercises

1. Memory for `n = 2 · 10⁵` with 64-bit values?
2. How do you count values in `[a, b)` inside `[l, r)`?
3. What is the cost of `kth` as implemented here?
4. Which query from the diagram (`count < 5` in `[1, 7)`) touches which nodes?

<details>
<summary>Answers</summary>

1. `⌈log₂ n⌉ + 1 = 19` levels × `2 · 10⁵` × 8 bytes ≈ 30 MB.
2. `count_less(l, r, b) − count_less(l, r, a)`.
3. `O(log D · log² n)` with `D` distinct values: a binary search over values, each step one `count_less`.
4. `[1,2) = {2}`, `[2,4) = {1, 8}`, `[4,6) = {3, 9}`, `[6,7) = {7}`; lower bounds `1 + 1 + 1 + 0 = 3`.

</details>

## References

- [cp-algorithms · Segment Tree (saving the entire subarrays)](https://cp-algorithms.com/data_structures/segment_tree.html#saving-the-entire-subarrays-in-each-vertex)
- [USACO Guide · Range Queries with Sweep Line](https://usaco.guide/plat/range-sweep)
- [Wikipedia · Fractional cascading](https://en.wikipedia.org/wiki/Fractional_cascading)
