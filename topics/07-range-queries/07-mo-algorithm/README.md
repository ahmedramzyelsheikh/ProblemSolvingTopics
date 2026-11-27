# 07.07 · Mo's algorithm

> When every query is known in advance and the answer for `[l, r)` can be updated cheaply when the window grows or
> shrinks by one element, sort the queries so that a sliding window visits them all with about `n√q` pointer moves.
> No tree, no merge function — only `add(x)` and `remove(x)`. With a third "time" coordinate the same trick handles
> point updates in `O(n^{5/3})`.

---

## 1. The idea

Keep a current window `[L, R)` and a running answer (for example, a count array plus "number of values with count > 0").
To answer `[l, r)`, move `R` and `L` one step at a time, calling `add` or `remove`. The order of the queries decides the
total movement:

- split positions into blocks of size `B`;
- sort queries by `block(l)`, then by `r` — **ascending in even blocks and descending in odd blocks** (odd-even sorting,
  so `R` sweeps back instead of jumping to the start).

![order](images/query-order.svg)

Inside one block `L` moves at most `B` per query and `R` sweeps at most `n` once; over `n / B` blocks that is
`O(q·B + n·n/B)`, minimised at `B ≈ n / √q`.

```
sort queries by (l / B, r ± by block parity)
L = R = 0
for (l, r, id) in order:
    while R < r: add(a[R++])
    while L > l: add(a[--L])
    while R > r: remove(a[--R])
    while L < l: remove(a[L++])
    answer[id] = current
```

Grow before you shrink: the window never becomes "negative", so `remove` is never called on an element that was not
added.

**Mo with updates.** Add a third coordinate `t` = number of point updates applied before the query. Sort by
`(block(l), block(r), t)` with `B ≈ n^{2/3}`; moving `t` applies or undoes one update (if the position lies inside the
current window, also `remove` the old value and `add` the new one). Total `O(n^{5/3})` moves for `n ≈ q`.

```mermaid
flowchart TD
    A["offline queries on ranges"] --> B{"add / remove one element in O(1)?"}
    B -- no --> X["a tree (07.03) or sqrt blocks (07.05)"]
    B -- yes --> C{"point updates between queries?"}
    C -- no --> D["classic Mo: B = n / √q, O((n + q)√n)"]
    C -- yes --> E["Mo with time: B = n^(2/3), O(n^(5/3))"]
    D --> F{"remove impossible (max, union-find)?"}
    F -- yes --> G["rollback Mo: only add, reset per block"]
```

**Rollback Mo.** When `remove` is hard (maximum, DSU), keep `R` increasing inside a block, rebuild `L` from the block
border for every query, and undo those `L` additions afterwards.

## 2. Complexity

| Variant | Block | Pointer moves | Memory |
|---|---|---|---|
| classic | `n / √q` | `O(n√q + q)` | `O(n + q)` plus the window state |
| with updates | `n^{2/3}` | `O(n^{5/3})` for `n ≈ q` | `O(n + q)` |

Each move costs one `add` / `remove`. If those are `O(log n)` (a Fenwick tree inside), multiply — it often stops fitting.

## 3. When to use

| Signal | Use |
|---|---|
| distinct values, mode counts, `Σ cnt²` in ranges, offline | classic Mo |
| the answer is a function of value frequencies in the window | Mo + count arrays |
| the same with point assignments | Mo with updates |
| subtree queries on a tree | Mo on the Euler tour (04.04) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries arrive online (each depends on the previous answer) | cannot sort | persistent segment tree (07.08), wavelet (07.13) |
| the answer merges from two halves (sum, min, gcd) | Mo is slower | segment tree (07.03), sparse table (07.01) |
| `n, q ≈ 10⁶` | `n√q` is ~10⁹ | offline sweep with a Fenwick tree (07.02) |
| path queries on a tree | the Euler tour is not contiguous for paths | Mo on trees with LCA (phase 8) |

## 5. Pitfalls

- Shrinking before growing: `remove` is called on elements never added and counts go negative.
- Block size `0` when `q > n²`: use `max(1, …)`.
- Values up to `10⁹` as array indices: compress first (01.07).
- Using `int` for `Σ cnt²`-style answers: they reach `n²`.
- Mo with updates: forgetting to change the array itself when the position is outside the window.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`mo.hpp`](../../../cpp/include/range_queries/mo.hpp) | [`mo_test.cpp`](../../../cpp/tests/range_queries/mo_test.cpp) |
| C# | [`MoAlgorithm.cs`](../../../csharp/src/Algorithms/RangeQueries/MoAlgorithm.cs) | [`MoAlgorithmTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/MoAlgorithmTests.cs) |
| Java | [`MoAlgorithm.java`](../../../java/src/main/java/algorithms/rangequeries/MoAlgorithm.java) | [`MoAlgorithmTest.java`](../../../java/src/test/java/algorithms/rangequeries/MoAlgorithmTest.java) |

Implemented: `mo_order` (odd-even sorting), `distinct_in_ranges` (classic Mo on compressed values) and
`distinct_with_updates` (Mo with a time dimension, operations given in input order). Tests compare every answer with
a hash-set count over the current array, including random point assignments between queries.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1734 · Distinct Values Queries](https://cses.fi/problemset/task/1734) | Range Queries | count distinct with a count array |
| [Codeforces 220B · Little Elephant and Array](https://codeforces.com/problemset/problem/220/B) | 1800 | values `x` occurring exactly `x` times |
| [Codeforces 86D · Powerful array](https://codeforces.com/problemset/problem/86/D) | 2200 | `Σ cnt² · x`, 64-bit answer |
| [Codeforces 940F · Machine Learning](https://codeforces.com/problemset/problem/940/F) | 2600 | Mo with updates, mex of counts |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 617E · XOR and Favorite Number](https://codeforces.com/problemset/problem/617/E) | 2200 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | Mo over prefix xors |
| [Codeforces 877F · Ann and Books](https://codeforces.com/problemset/problem/877/F) | 2300 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | prefix sums, precomputed neighbour indices |
| [Codeforces 375D · Tree and Queries](https://codeforces.com/problemset/problem/375/D) | 2400 | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | subtrees as Euler-tour ranges |
| [Codeforces 1000F · One Occurrence](https://codeforces.com/problemset/problem/1000/F) | 2400 | [07.05](../05-sqrt-decomposition/README.md) | sqrt blocks over values for `O(√n)` answers |

## 8. Exercises

1. `n = q = 2 · 10⁵` with `O(1)` add / remove. Roughly how many pointer moves does classic Mo make?
2. Why does odd-even sorting help, and by how much at most?
3. Why must the loops grow the window before shrinking it?
4. The answer is the maximum value in the window. Which variant do you use and why?

<details>
<summary>Answers</summary>

1. `B = n / √q ≈ 447`; about `n·√q + q·B ≈ 2 · 10⁵ · 447 + 2 · 10⁵ · 447 ≈ 1.8 · 10⁸` moves, each a few
   instructions — fine in 1–2 seconds in C++.
2. Without it, `R` returns to the left at every new block, costing up to `n` per block. With alternating directions the
   sweep continues from where it is; this saves up to half of the `R` movement.
3. If `R` shrinks first while `L` is still to the right, the window can become empty-and-inverted and `remove` is
   called on elements that were never added.
4. Maximum has no cheap `remove`. Use rollback Mo: only additions, with `L` restored to the block border (by undoing)
   for each query.

</details>

## References

- [cp-algorithms · Sqrt Decomposition (Mo's algorithm)](https://cp-algorithms.com/data_structures/sqrt_decomposition.html)
- [Codeforces · Mo's Algorithm (with update and without update)](https://codeforces.com/blog/entry/72690)
- [USACO Guide · Square Root Decomposition](https://usaco.guide/plat/sqrt)
