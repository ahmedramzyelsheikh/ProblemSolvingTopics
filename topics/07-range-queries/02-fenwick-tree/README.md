# 07.02 · Fenwick tree (binary indexed tree)

> A Fenwick tree keeps prefix sums of an array that changes: point update and prefix sum both take `O(log n)`, the code
> is ten lines, and the constant is tiny. Two Fenwick trees give range update + range sum; nesting gives 2D sums; and a
> binary descent over the tree finds the first prefix reaching a target in `O(log n)` — the basis of order statistics
> (07.06).

---

## 1. The idea

With 1-based indices, `tree[i]` stores the sum of `a(i − lowbit(i), i]`, where `lowbit(i) = i & −i` is the lowest set
bit.

```
prefix(i):   s = 0; while i > 0: s += tree[i]; i −= lowbit(i)
add(i, d):   while i ≤ n: tree[i] += d; i += lowbit(i)
```

![responsibility](images/responsibility.svg)

| Variant | Trick |
|---|---|
| range add, point query | Fenwick over the **difference array** (01.06): add `d` at `l`, `−d` at `r` |
| range add, range sum | two trees: `prefix(x) = B₁(x) · x + B₂(x)` (implemented as `RangeFenwickTree`) |
| 2D point update, rectangle sum | nested loops over both coordinates, `O(log n · log m)` |
| `O(n)` build | push each `tree[i]` into its parent `i + lowbit(i)` once |
| lower bound / `k`-th one | descend powers of two from the top, subtracting the skipped sums (values must be ≥ 0) |
| counting inversions / smaller elements | Fenwick over (compressed, 01.07) values, scanning the array |

```mermaid
flowchart TD
    A["array with updates, prefix-type queries"] --> B{"updates"}
    B -- "point" --> C{"query"}
    C -- "prefix / range sum" --> D["plain Fenwick"]
    C -- "first prefix ≥ target" --> E["binary descent"]
    B -- "range add" --> F{"query"}
    F -- "single value" --> G["Fenwick on differences"]
    F -- "range sum" --> H["two Fenwick trees"]
    A --> I{"min / max / assign?"}
    I -- yes --> J["segment tree (07.03, 07.04)"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| point update, prefix sum | `O(log n)` | `n + 1` values |
| build from an array | `O(n)` | — |
| 2D update / query | `O(log n · log m)` | `(n + 1)(m + 1)` |
| binary descent | `O(log n)` | — |

## 3. When to use

| Signal | Use |
|---|---|
| sums with point updates, `n, q ≤ 2 · 10⁵`+ | Fenwick |
| "count elements smaller than x seen so far" | Fenwick over values |
| inversions, "smaller after self", reverse pairs | Fenwick over compressed values |
| subtree sums with updates | Euler tour (04.04) + Fenwick |
| 2D grid with point updates and rectangle sums | 2D Fenwick |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| min / max with updates | not invertible, prefix trick fails | segment tree (07.03) |
| range assign | not expressible as differences | lazy segment tree (07.04) |
| static array | updates unnecessary | prefix sums (01.06) |
| values up to `10⁹` used as indices | huge array | coordinate compression (01.07) |

## 5. Pitfalls

- Index 0: `lowbit(0) = 0` loops forever; shift to 1-based inside the structure.
- Overflow of sums: use 64-bit.
- Binary descent with negative values is meaningless (prefixes are not monotone).
- In the two-tree range-sum trick, mixing up the sign of the `−d · l` term.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`fenwick_tree.hpp`](../../../cpp/include/range_queries/fenwick_tree.hpp) | [`fenwick_tree_test.cpp`](../../../cpp/tests/range_queries/fenwick_tree_test.cpp) |
| C# | [`FenwickTree.cs`](../../../csharp/src/Algorithms/RangeQueries/FenwickTree.cs) | [`FenwickTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/FenwickTreeTests.cs) |
| Java | [`FenwickTree.java`](../../../java/src/main/java/algorithms/rangequeries/FenwickTree.java), [`RangeFenwickTree.java`](../../../java/src/main/java/algorithms/rangequeries/RangeFenwickTree.java), [`FenwickTree2D.java`](../../../java/src/main/java/algorithms/rangequeries/FenwickTree2D.java) | [`FenwickTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/FenwickTreeTest.java) |

Implemented: `FenwickTree` (`O(n)` build, `add`, `prefix_sum`, `range_sum`, `lower_bound`), `RangeFenwickTree` (range
add, range sum, point value), `FenwickTree2D`. Tests run random operations against plain arrays (1D and 2D).

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 307 · Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) | Medium | point set as `add(new − old)` |
| [CSES 1648 · Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) | Range Queries | point update, range sum |
| [Library Checker point_add_range_sum · Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) | data_structure | `5 · 10⁵` operations |
| [CSES 1651 · Range Update Queries](https://cses.fi/problemset/task/1651) | Range Queries | Fenwick on differences |
| [CSES 1739 · Forest Queries II](https://cses.fi/problemset/task/1739) | Range Queries | 2D Fenwick |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1137 · Subtree Queries](https://cses.fi/problemset/task/1137) | Tree Algorithms | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | Euler tour turns subtrees into ranges |
| [CSES 1138 · Path Queries](https://cses.fi/problemset/task/1138) | Tree Algorithms | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | root-path sums: range add on the subtree |
| [LeetCode 315 · Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) | Hard | [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | scan from the right over compressed values |
| [LeetCode 493 · Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | Hard | [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | count `a[i] > 2a[j]` over compressed values |
| [Codeforces 1311F · Moving Points](https://codeforces.com/problemset/problem/1311/F) | 1900 | [01.01](../../01-core-techniques/01-sorting/README.md), [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | sort by position, Fenwick over speeds (count and sum) |
| [Codeforces 61E · Enemy is weak](https://codeforces.com/problemset/problem/61/E) | 1900 | [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | triples `i < j < k` with `a[i] > a[j] > a[k]` |

## 8. Exercises

1. Which `tree` cells does `prefix(13)` read, and which cells does `add(5, d)` write for `n = 16`?
2. Show that range add `[l, r)` with two trees gives the right prefix sums.
3. How do you count inversions of a permutation with a Fenwick tree?
4. How do you find the `k`-th one in a 0/1 array with updates?

<details>
<summary>Answers</summary>

1. `13 = 1101₂`: cells 13, 12, 8. `add(5)`: cells 5, 6, 8, 16.
2. Adding `d` at `l` in `B₁` and `−d · l` in `B₂` makes `B₁(x) · x + B₂(x) = d · (x − l)` for `l ≤ x < r`; the matching
   updates at `r` cancel it to `d · (r − l)` for `x ≥ r`.
3. Scan left to right; before inserting `a[i]`, add `i − prefix(a[i])` (elements already seen that are larger).
4. Binary descent for the smallest prefix with sum `≥ k` (`lower_bound(k)`).

</details>

## References

- [cp-algorithms · Fenwick Tree](https://cp-algorithms.com/data_structures/fenwick.html)
- [USACO Guide · Point Update Range Sum](https://usaco.guide/gold/PURS)
