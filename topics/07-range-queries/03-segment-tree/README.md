# 07.03 · Segment tree

> A segment tree stores the "sum" of every aligned block in a complete binary tree over the array. Any associative
> operation with an identity (a **monoid**) works: sum, min, max, gcd, matrix product, "max subarray" summaries,
> function composition. Point updates and range queries are `O(log n)`, and walking down the tree answers "first
> position where the running total reaches x" in `O(log n)` too.

---

## 1. The idea

Bottom-up layout: pad `n` to a power of two `size`; leaves live at `size + i`; node `v` has children `2v`, `2v + 1` and
stores `op(child, child)`.

```
set(i, x):    v = size + i; t[v] = x; while v > 1: v /= 2; t[v] = op(t[2v], t[2v + 1])
query(l, r):  climb from both ends; take a node when it sticks out of the current border
```

![query](images/query-cover.svg)

A range `[l, r)` decomposes into at most `2 log n` nodes. Because `op` need not be commutative, the left and right
results are accumulated separately and combined in order.

**Designing the node.** The skill is choosing what each node stores so that two children can be merged:

| Question | Node stores | Merge |
|---|---|---|
| range sum / min / max / gcd | the value | `op` |
| maximum subarray sum | sum, best prefix, best suffix, best | combine prefixes and suffixes |
| maximum prefix sum in a range | sum, best prefix | `max(L.pre, L.sum + R.pre)` |
| balanced brackets in a range | matched, open, close | match `L.open` with `R.close` |
| composition of linear functions | `(a, b)` for `ax + b` | `f ∘ g` (order matters) |
| distinct letters in a range | 26-bit mask | bitwise or (01.10) |

**Descent (`max_right`).** Starting at `l`, extend while a predicate on the accumulated value stays true; when a node
would break it, step into its children. Uses: first position with value ≥ x ("hotel queries"), `k`-th one, longest
prefix with sum ≤ budget.

```mermaid
flowchart TD
    A["what does each query ask?"] --> B["choose node data + merge (a monoid)"]
    B --> C["build: leaves, then parents bottom-up"]
    C --> D["point update: rewrite leaf, recompute ancestors"]
    C --> E["range query: O(log n) covering nodes, merged left-to-right"]
    C --> F["descent: first position where a predicate fails"]
    D --> G{"range updates too?"}
    G -- yes --> H["lazy propagation (07.04)"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build | `O(n)` | `2 · size ≤ 4n` nodes |
| point update | `O(log n)` | — |
| range query | `O(log n)` merges | — |
| descent (`max_right`) | `O(log n)` | — |

## 3. When to use

| Signal | Use |
|---|---|
| range min / max with point updates | segment tree |
| a custom summary that merges (max subarray, brackets, compositions) | segment tree with that node |
| "first index ≥ l where …" with updates | descent |
| order statistics on a fixed universe | counts in a segment tree (or Fenwick, 07.06) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only sums with point updates | segment tree is heavier | Fenwick (07.02) |
| static min/max | `O(log n)` per query is slower | sparse table (07.01) |
| range assignments / additions | point updates only | lazy propagation (07.04) |
| the merge is not associative | the tree gives wrong answers | rethink the node data |

## 5. Pitfalls

- Forgetting that `op` may be non-commutative: keep left and right accumulators.
- Identity element wrong (`0` for min instead of `+∞`).
- Padding leaves must hold the identity, never a real value.
- Recursive versions with `4n` nodes: allocate `4n`, not `2n`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`segment_tree.hpp`](../../../cpp/include/range_queries/segment_tree.hpp) | [`segment_tree_test.cpp`](../../../cpp/tests/range_queries/segment_tree_test.cpp) |
| C# | [`SegmentTree.cs`](../../../csharp/src/Algorithms/RangeQueries/SegmentTree.cs) | [`SegmentTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/SegmentTreeTests.cs) |
| Java | [`SegmentTree.java`](../../../java/src/main/java/algorithms/rangequeries/SegmentTree.java) | [`SegmentTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/SegmentTreeTest.java) |

Implemented: generic bottom-up `SegmentTree<T>` with identity and operation (`set`, `get`, `query`, `max_right`).
Tests run random updates against plain arrays for sum and min trees and check `max_right` against a linear scan.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1649 · Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649) | Range Queries | min tree |
| [Codeforces 339D · Xenia and Bit Operations](https://codeforces.com/problemset/problem/339/D) | 1700 | alternating operations per level |
| [CSES 1143 · Hotel Queries](https://cses.fi/problemset/task/1143) | Range Queries | descent: first hotel with enough rooms |
| [CSES 2166 · Prefix Sum Queries](https://cses.fi/problemset/task/2166) | Range Queries | node = (sum, best prefix) |
| [CSES 1190 · Subarray Sum Queries](https://cses.fi/problemset/task/1190) | Range Queries | node = (sum, prefix, suffix, best) |
| [Library Checker point_set_range_composite · Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) | data_structure | composition of linear functions |
| [Codeforces 380C · Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) | 2000 | node = (matched, open, close) |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1234D · Distinct Characters Queries](https://codeforces.com/problemset/problem/1234/D) | 1600 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | 26-bit masks merged by or |

## 8. Exercises

1. Which nodes does the bottom-up query `[3, 11)` visit when `size = 16`?
2. Write the merge for "maximum subarray sum".
3. Why must the left accumulator be combined as `op(left, t[l])` and the right one as `op(t[r], right)`?
4. How do you find the `k`-th one in a 0/1 array with a sum tree?

<details>
<summary>Answers</summary>

1. Start with `l = 19`, `r = 27`. Take 19 (`[3,4)`) and 26 (`[10,11)`); then `l = 10, r = 13`: take 12 (`[8,10)`);
   then `l = 5, r = 6`: take 5 (`[4,8)`). Cover = nodes 19, 5, 12, 26.
2. `sum = L.sum + R.sum`, `pre = max(L.pre, L.sum + R.pre)`, `suf = max(R.suf, R.sum + L.suf)`,
   `best = max(L.best, R.best, L.suf + R.pre)`.
3. The covering nodes are found from the outside in; order matters for non-commutative operations, so left pieces are
   appended on the right of the left result and right pieces on the left of the right result.
4. Descend from the root: go left if the left child's count is `≥ k`, otherwise subtract it and go right.

</details>

## References

- [cp-algorithms · Segment Tree](https://cp-algorithms.com/data_structures/segment_tree.html)
- [Codeforces · Efficient and easy segment trees (Al.Cash)](https://codeforces.com/blog/entry/18051)
- [USACO Guide · Point Update Range Sum](https://usaco.guide/gold/PURS)
