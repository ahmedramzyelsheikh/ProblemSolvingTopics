# 14.03 · Parallel binary search

> Many queries each ask "after which update does my condition first become true?" — and the condition is monotone in
> time. A separate binary search per query would replay the updates `log k` times **per query**. Parallel binary search
> runs all the binary searches together: in each round, sort the queries by their current midpoint, replay the updates
> **once**, and check every query when the replay reaches its midpoint. After `log k` rounds every search is finished.

---

## 1. The idea

Each query `i` keeps an interval `[low_i, high_i]` that contains its answer (`k + 1` meaning "never").

1. Put every unfinished query into the bucket of its midpoint `mid_i = ⌊(low_i + high_i) / 2⌋`.
2. Reset the data structure and apply the updates `1, 2, …, k` in order. Right after update `t`, test every query in
   bucket `t`: if its condition holds, `high_i = t`, else `low_i = t + 1`.
3. Repeat until every interval has length 1.

Every round costs one replay of all updates plus one check per query, and there are `⌈log₂(k + 1)⌉` rounds.

![rounds](images/rounds.svg)

The classic example ("meteors"): `m` sectors owned by members, `k` showers that add to a range of sectors, member `i`
wants `need_i` in total — find the first shower after which each member is satisfied. The data structure is a Fenwick
tree with range add / point query; checking member `i` sums its own sectors.

| Ingredient | Requirement |
|---|---|
| the answer for each query is a time `t` | predicate monotone in `t` (once true, stays true) |
| the updates can be replayed from scratch | a resettable data structure |
| checking one query at time `t` | cheap given the structure's state after `t` updates |

```mermaid
flowchart TD
    A["every query: low = 1, high = k + 1"] --> B{"any low < high?"}
    B -- no --> F["answers = low (k + 1 → never)"]
    B -- yes --> C["bucket queries by mid = (low + high) / 2"]
    C --> D["reset structure; for t = 1..k: apply update t, check bucket t"]
    D --> E["true → high = mid, false → low = mid + 1"]
    E --> B
```

## 2. Complexity

| Part | Time |
|---|---|
| one round | `O(k · U + Σ check costs)` (`U` = update cost) |
| rounds | `O(log k)` |
| meteors with a Fenwick tree | `O((k + m) log m log k)` |

## 3. When to use

| Signal | Use |
|---|---|
| "for each query, the first moment when …" with a monotone condition | parallel binary search |
| a per-query binary search would need a persistent structure | parallel binary search with an ordinary one |
| "minimum weight `w` such that `u` and `v` are connected using edges added so far" | parallel binary search + DSU |
| `k`-th smallest in a path or range offline | parallel binary search over values |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries are forced online | answers are needed before all queries arrive | persistent structures (07.08) |
| one query only | ordinary binary search | 01.02 |
| the condition is not monotone in time | binary search is invalid | process time directly (offline, 14.01) |
| a structure supports "rewind" cheaply | full replays are wasteful | binary search on a persistent / rollback structure |

## 5. Pitfalls

- Forgetting to reset the data structure at the start of every round.
- Testing a query **before** applying update `mid` instead of after it.
- Overflow while summing a member's values — stop as soon as the target is reached.
- Using `k` instead of `k + 1` as the "never" sentinel, which makes "after the last update" and "never" collide.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`parallel_binary_search.hpp`](../../../cpp/include/advanced_techniques/parallel_binary_search.hpp) | [`parallel_binary_search_test.cpp`](../../../cpp/tests/advanced_techniques/parallel_binary_search_test.cpp) |
| C# | [`ParallelBinarySearch.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/ParallelBinarySearch.cs) | [`ParallelBinarySearchTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/ParallelBinarySearchTests.cs) |
| Java | [`ParallelBinarySearch.java`](../../../java/src/main/java/algorithms/advancedtechniques/ParallelBinarySearch.java) | [`ParallelBinarySearchTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/ParallelBinarySearchTest.java) |

Implemented: `earliest_completion` (the meteors problem with a Fenwick tree for range add / point query). Tests
compare with applying the updates one by one and re-checking every member after each update.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

Parallel binary search always drives another data structure, so the problems are mix problems.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2101 · New Roads Queries](https://cses.fi/problemset/task/2101) | Advanced Techniques | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | first day when `a` and `b` are connected: replay unions per round |
| [Codeforces 484E · Sign on Fence](https://codeforces.com/problemset/problem/484/E) | 2500 | [07.03](../../07-range-queries/03-segment-tree/README.md) | binary search the height, longest run of "tall enough" boards |

## 8. Exercises

1. Follow the diagram: why does member 2 end with "never" after three rounds?
2. How many replays of the updates does parallel binary search need for `q = 10⁵` queries and `k = 10⁵` updates?
3. Solve "first day when cities `a` and `b` become connected" for many pairs with parallel binary search.
4. Why must the condition be monotone?

<details>
<summary>Answers</summary>

1. Its target 20 is not reached at updates 4, 6 or 7 (8, 12, 15), so its interval shrinks to `[8, 8]` = `k + 1`.
2. `⌈log₂(10⁵ + 1)⌉ = 17` replays in total — not `17` per query.
3. Each round: reset a DSU, apply the roads in order, and right after road `t` check `find(a) = find(b)` for the pairs
   whose midpoint is `t`. (A DSU cannot remove roads, which is exactly why replaying from scratch is used.)
4. Binary search needs "false … false true … true" over time; otherwise moving `low` or `high` past the midpoint may
   skip the true answer.

</details>

## References

- [cp-algorithms · Binary search (parallel binary search section)](https://cp-algorithms.com/num_methods/binary_search.html)
