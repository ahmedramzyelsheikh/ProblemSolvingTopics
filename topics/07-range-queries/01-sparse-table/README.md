# 07.01 · Sparse table

> For a **static** array, a sparse table answers range minimum (or maximum, gcd, bitwise and/or) in `O(1)` after an
> `O(n log n)` precomputation. It stores the answer for every window whose length is a power of two; any range is the
> union of two such windows, and for **idempotent** operations (`min(x, x) = x`) the overlap does no harm. The disjoint
> sparse table removes the idempotence requirement and answers sums or products in `O(1)` too.

---

## 1. The idea

```
t[0][i] = a[i]
t[k][i] = op(t[k−1][i], t[k−1][i + 2^(k−1)])        window [i, i + 2ᵏ)
query [l, r): k = ⌊log₂(r − l)⌋, answer = op(t[k][l], t[k][r − 2ᵏ])
```

![levels](images/levels-and-query.svg)

| Operation | Idempotent? | Structure |
|---|---|---|
| min, max | yes | sparse table, `O(1)` |
| gcd, lcm, bitwise and / or | yes | sparse table, `O(1)` |
| sum, xor, product mod `p`, matrix product | no | disjoint sparse table `O(1)`, or prefix sums for sum/xor |

**Disjoint sparse table.** For every level split the array into blocks of size `2ᵏ⁺¹` around midpoints `m`; store for
every `i` in the block the fold from `i` to `m − 1` (left half) or from `m` to `i` (right half). A query `[l, r]` with
`l ≠ r` uses the level of the highest bit where `l` and `r` differ: the answer is `op(left[l], right[r])`, with no
overlap.

```mermaid
flowchart TD
    A["static array, many range queries"] --> B{"operation idempotent? (min, max, gcd)"}
    B -- yes --> C["sparse table: two overlapping windows"]
    B -- "no, but invertible (sum, xor)" --> D["prefix sums (01.06)"]
    B -- "no and not invertible (product mod p, matrices)" --> E["disjoint sparse table"]
    A --> F{"updates?"}
    F -- yes --> G["segment tree (07.03)"]
```

## 2. Complexity

| Structure | Build | Query | Memory |
|---|---|---|---|
| sparse table | `O(n log n)` | `O(1)` | `O(n log n)` |
| disjoint sparse table | `O(n log n)` | `O(1)` | `O(n log n)` |
| a segment tree, for comparison | `O(n)` | `O(log n)` | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| static array, up to `10⁶`+ min/max queries | sparse table |
| range gcd for every subarray start (binary search on it) | sparse table + binary search |
| LCA via the Euler walk (Phase 8) | sparse table of depths |
| static range products modulo a number | disjoint sparse table |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| any update | rebuild is `O(n log n)` | segment tree (07.03) |
| sum or xor only | sparse table wastes memory | prefix sums (01.06) |
| `n = 10⁷` with 64-bit values | `n log n` memory is too much | sqrt tree / segment tree / block decomposition |

## 5. Pitfalls

- Computing `log₂` with floating point; use a table or `bit_width` / `numberOfLeadingZeros`.
- Using the two-window trick for a non-idempotent operation (sum counts the overlap twice).
- Off-by-one between closed `[l, r]` and half-open `[l, r)` intervals.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sparse_table.hpp`](../../../cpp/include/range_queries/sparse_table.hpp) | [`sparse_table_test.cpp`](../../../cpp/tests/range_queries/sparse_table_test.cpp) |
| C# | [`SparseTable.cs`](../../../csharp/src/Algorithms/RangeQueries/SparseTable.cs) | [`SparseTableTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/SparseTableTests.cs) |
| Java | [`SparseTable.java`](../../../java/src/main/java/algorithms/rangequeries/SparseTable.java), [`DisjointSparseTable.java`](../../../java/src/main/java/algorithms/rangequeries/DisjointSparseTable.java) | [`SparseTableTest.java`](../../../java/src/test/java/algorithms/rangequeries/SparseTableTest.java) |

Implemented: generic `SparseTable` (any idempotent operation) and `DisjointSparseTable` (any associative operation),
half-open queries. Tests compare gcd, max, sums and products modulo `10⁹ + 7` with brute force over every subarray of
100 random arrays.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1647 · Static Range Minimum Queries](https://cses.fi/problemset/task/1647) | Range Queries | the textbook query |
| [Library Checker staticrmq · Static RMQ](https://judge.yosupo.jp/problem/staticrmq) | data_structure | `5 · 10⁵` queries |
| [LeetCode 239 · Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | window maximum by `O(1)` queries |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1548B · Integers Have Friends](https://codeforces.com/problemset/problem/1548/B) | 1800 | [01.04](../../01-core-techniques/04-two-pointers/README.md), [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | gcd of adjacent differences, two pointers |
| [Codeforces 475D · CGCDSSQ](https://codeforces.com/problemset/problem/475/D) | 2000 | [01.02](../../01-core-techniques/02-binary-search/README.md), [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | count subarrays per gcd value by binary search |
| [Codeforces 689D · Friends and Subsequences](https://codeforces.com/problemset/problem/689/D) | 2100 | [01.02](../../01-core-techniques/02-binary-search/README.md) | max of `a` vs min of `b`, binary search the boundaries |

## 8. Exercises

1. How many levels does a sparse table over `n = 10⁶` elements have, and how much memory with 32-bit values?
2. Why is the two-window query wrong for sums?
3. Which level does the disjoint sparse table use for `[l, r] = [5, 6]` (closed)? For `[3, 4]`?
4. How do you answer "longest subarray starting at `l` with gcd > 1" quickly?

<details>
<summary>Answers</summary>

1. `⌊log₂ 10⁶⌋ + 1 = 20` levels, about `20 · 10⁶ · 4` bytes = 80 MB (the levels shrink slightly).
2. The overlap of the two windows is counted twice.
3. `5 ^ 6 = 3`, highest bit 1, so level 1; `3 ^ 4 = 7`, highest bit 2, so level 2.
4. The gcd of `[l, r)` only decreases as `r` grows: binary search the largest `r` with `gcd > 1` using `O(1)` queries.

</details>

## References

- [cp-algorithms · Sparse Table](https://cp-algorithms.com/data_structures/sparse-table.html)
- [Codeforces · Disjoint Sparse Table (tutorial)](https://codeforces.com/blog/entry/79108)
- [USACO Guide · Divide & Conquer - SRQ (static range queries)](https://usaco.guide/plat/DC-SRQ)
