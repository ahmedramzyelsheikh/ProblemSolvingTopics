# 14.01 · Offline queries

> When every query is known before you must answer any of them, you may answer them in **any order you like**. Sorting
> the queries — by right endpoint, by threshold, by time — often turns a problem that needs a persistent or 2D structure
> online into a single sweep with a Fenwick tree or a DSU. "Offline" is not one algorithm but a habit: ask whether the
> order of the queries is forced.

---

## 1. The idea

**Sort by the right end (range queries).** "How many distinct values in `a[l..r]`?" Online this needs a persistent
segment tree. Offline: process the array left to right; keep a Fenwick tree where only the **last** occurrence of each
value seen so far is marked. When the sweep reaches `r`, every query with this right end is answered by counting marks
in `[l, r]` — each distinct value contributes exactly its last occurrence.

![sweep](images/sweep.svg)

**Sort by a threshold (DSU).** "Are `u` and `v` connected using only edges of weight `≤ limit`?" Sort edges and queries
by weight; add edges to a DSU while their weight is `≤` the current query's limit, then ask the DSU. Every edge is added
once: `O((m + q) log)` instead of a BFS per query.

| Problem | Offline order | Structure |
|---|---|---|
| distinct values / first occurrences in ranges | by right end | Fenwick of last occurrences |
| connectivity / component sizes under a weight limit | by threshold | DSU |
| "smallest interval containing point `x`" | by `x` | heap of active intervals |
| best item with price `≤ q` | by `q` | running maximum |
| edge deletions | reverse time → insertions | DSU (or DSU with rollback, 04.06) |
| range queries in arbitrary order with add/remove | Mo's order (07.07) | counters |

```mermaid
flowchart TD
    A["all queries known in advance?"] --> B{"is there an order that makes the work incremental?"}
    B -- "by right end" --> C["sweep the array, Fenwick / segment tree"]
    B -- "by threshold" --> D["add items as the threshold grows, DSU / heap"]
    B -- "reverse time" --> E["deletions become insertions"]
    B -- "no natural order" --> F["Mo's algorithm, CDQ (14.02), parallel binary search (14.03)"]
    C --> G["store answers by the original index"]
    D --> G
    E --> G
```

## 2. Complexity

| Technique | Time |
|---|---|
| sort queries | `O(q log q)` |
| distinct values by right end | `O((n + q) log n)` |
| threshold DSU | `O((m + q) log(m + q))` |

## 3. When to use

| Signal | Use |
|---|---|
| queries do not depend on earlier answers (no "XOR with the last answer") | offline is allowed |
| a parameter (limit, time, right end) that only grows if you reorder | sort by it |
| deletions are hard, insertions are easy | reverse time |
| online needs a persistent structure | offline often needs only a Fenwick tree |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries are encoded with previous answers (forced online) | the order is fixed | persistent structures (07.08), online DSU variants |
| updates and queries interleave and both matter | sorting breaks the time order | CDQ (14.02), segment tree over time |
| no monotone parameter exists | sorting does not help | Mo's algorithm (07.07) |

## 5. Pitfalls

- Forgetting to write answers back by the **original** query index after sorting.
- Mixing `<` and `≤` between the edge weights and the query limit.
- Several queries with the same key: process all of them before moving on (or after, consistently).
- Assuming offline is allowed when the statement says "online" or decodes queries with the last answer.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`offline_queries.hpp`](../../../cpp/include/advanced_techniques/offline_queries.hpp) | [`offline_queries_test.cpp`](../../../cpp/tests/advanced_techniques/offline_queries_test.cpp) |
| C# | [`OfflineQueries.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/OfflineQueries.cs) | [`OfflineQueriesTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/OfflineQueriesTests.cs) |
| Java | [`OfflineQueries.java`](../../../java/src/main/java/algorithms/advancedtechniques/OfflineQueries.java) | [`OfflineQueriesTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/OfflineQueriesTest.java) |

Implemented: `distinct_in_ranges` (sorted by right end, Fenwick of last occurrences) and `threshold_connectivity`
(sorted by weight, DSU). Tests compare with a set per query and with a BFS restricted to light edges per query.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 2070 · Most Beautiful Item for Each Query](https://leetcode.com/problems/most-beautiful-item-for-each-query/) | Medium | sort items and queries by price, running maximum |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1851 · Minimum Interval to Include Each Query](https://leetcode.com/problems/minimum-interval-to-include-each-query/) | Hard | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | sort queries by position, heap of active intervals |
| [LeetCode 2503 · Maximum Number of Points From Grid Queries](https://leetcode.com/problems/maximum-number-of-points-from-grid-queries/) | Hard | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | sort cells and queries by value, grow the component of the corner |
| [Codeforces 703D · Mishka and Interesting sum](https://codeforces.com/problemset/problem/703/D) | 2100 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | XOR of distinct values by right end, prefix XORs |
| [CSES 2133 · Dynamic Connectivity](https://cses.fi/problemset/task/2133) | Advanced Techniques | [04.06](../../04-trees-dsu-tries/06-dsu-variants/README.md), [07.03](../../07-range-queries/03-segment-tree/README.md) | edge lifetimes on a segment tree over time, DSU with rollback |

## 8. Exercises

1. Follow the diagram: why is `[0, 2]` answered at `r = 2` with 2 and not 3?
2. How would you answer "number of values that occur at least twice in `a[l..r]`" offline?
3. Edges are deleted one by one; after each deletion report the number of components. How?
4. Why is sorting by the right end not enough when the array also changes between queries?

<details>
<summary>Answers</summary>

1. At `r = 2` the value 1 has occurrences at 0 and 2; only the last (2) is marked, so `[0, 2]` counts `{1, 2}` once each.
2. Sweep `r`; mark the **second-to-last** occurrence of each value (+1) and unmark the previous one; the answer is the
   number of marks in `[l, r]`.
3. Reverse time: start from the final graph, add the deleted edges back in reverse order with a DSU, record the
   component counts, and print them reversed.
4. A query must see the array as of its own time; sorting by `r` mixes times. Then time becomes another dimension —
   CDQ (14.02) or a segment tree over time.

</details>

## References

- [cp-algorithms · Deleting from a data structure in O(T(n) log n)](https://cp-algorithms.com/data_structures/deleting_in_log_n.html)
- [USACO Guide · Offline Deletion](https://usaco.guide/adv/offline-del)
