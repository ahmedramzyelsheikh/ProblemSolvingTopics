# 09.16 · Divide and conquer optimisation

> Partition DPs of the form `dp[g][j] = min_{i<j} dp[g−1][i] + cost(i, j)` cost `O(k n²)`. If the best split
> `opt(j)` never decreases as `j` grows — true when `cost` satisfies the quadrangle inequality — compute the middle
> `j` first, then recurse: the left half only searches splits up to `opt(mid)`, the right half from `opt(mid)`. Each
> layer costs `O(n log n)`.

---

## 1. The idea

```
solve(lo, hi, opt_lo, opt_hi):
    if lo > hi: return
    mid = (lo + hi) / 2
    best split of mid among i in [opt_lo, min(mid − 1, opt_hi)]  → dp[g][mid], opt
    solve(lo, mid − 1, opt_lo, opt)
    solve(mid + 1, hi, opt, opt_hi)
```

![recursion](images/recursion.svg)

Every recursion level scans `O(n)` candidates in total (the ranges `[opt_lo, opt_hi]` of one level overlap only at
their ends), and there are `log n` levels.

**When does `opt` move monotonically?** A sufficient condition is the quadrangle inequality
`cost(a, c) + cost(b, d) ≤ cost(a, d) + cost(b, c)` for `a ≤ b ≤ c ≤ d`. Typical costs: `(sum of the group)²`,
"number of equal pairs in the group", "distance to the group's median", 2D prefix sums of a non-negative matrix.

**Costs that are not O(1).** If `cost(i, j)` needs a data structure (distinct values, pairs), keep a Mo-style window
(07.07) that moves its two ends; the D&C order keeps the total movement `O(n log n)` per layer.

```mermaid
flowchart TD
    A["dp[g][j] = min over i < j of dp[g−1][i] + cost(i, j)"] --> B{"opt(j) monotone? (quadrangle inequality)"}
    B -- no --> C["plain O(k n²)"]
    B -- yes --> D["D&C per layer: O(k n log n)"]
    D --> E{"cost O(1)?"}
    E -- yes --> F["prefix sums"]
    E -- no --> G["moving window à la Mo"]
    A --> H{"k huge but answer concave in k?"}
    H -- yes --> I["Aliens trick (09.18)"]
```

## 2. Complexity

| Version | Time | Memory |
|---|---|---|
| plain partition DP | `O(k n²)` | `O(n)` per layer |
| divide and conquer | `O(k n log n)` | `O(n)` per layer |
| with a moving-window cost | `O(k n log n)` window moves | — |

## 3. When to use

| Signal | Use |
|---|---|
| "split the array into exactly `k` contiguous groups" with a nice cost | D&C per layer |
| `k ≤ 20`, `n ≤ 10⁵`; or `k ≤ 4000`, `n ≤ 4000` | `k n log n` fits |
| cost = squares of sums, pairs inside groups, medians | quadrangle inequality holds |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the transition is `min over i` of lines | — | convex hull trick (09.15) |
| interval DP `dp[i][j]` with a split point | not a layered partition | Knuth (09.17) |
| `k` up to `n` and the answer is concave in `k` | `k` layers too many | Aliens trick (09.18) |
| `opt` is not monotone | wrong answers | plain DP |

## 5. Pitfalls

- Searching `i` up to `opt_hi` but past `mid − 1` (a group must be non-empty).
- Unreachable states (`g − 1` groups cannot cover fewer than `g − 1` elements): skip them.
- Assuming monotonicity without checking the cost; test against the plain DP on random data.
- Recursion depth is only `log n`, but the recursion on `j` per layer is still fine for `n = 10⁵`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`divide_and_conquer_dp.hpp`](../../../cpp/include/dynamic_programming/divide_and_conquer_dp.hpp) | [`divide_and_conquer_dp_test.cpp`](../../../cpp/tests/dynamic_programming/divide_and_conquer_dp_test.cpp) |
| C# | [`DivideAndConquerDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/DivideAndConquerDp.cs) | [`DivideAndConquerDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/DivideAndConquerDpTests.cs) |
| Java | [`DivideAndConquerDp.java`](../../../java/src/main/java/algorithms/dp/DivideAndConquerDp.java) | [`DivideAndConquerDpTest.java`](../../../java/src/test/java/algorithms/dp/DivideAndConquerDpTest.java) |

Implemented: generic `partition_min_cost(n, groups, cost)` and `min_sum_of_squared_groups` (CSES Subarray Squares).
Tests compare with the `O(k n²)` DP on random arrays.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2086 · Subarray Squares](https://cses.fi/problemset/task/2086) | Advanced Techniques | squared group sums |
| [LeetCode 1478 · Allocate Mailboxes](https://leetcode.com/problems/allocate-mailboxes/) | Hard | median cost per group |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 321E · Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) | 2600 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | 2D prefix sums for the cost |
| [Codeforces 868F · Yet Another Minimization Problem](https://codeforces.com/problemset/problem/868/F) | 2500 | [07.07](../../07-range-queries/07-mo-algorithm/README.md) | equal pairs with a moving window |
| [Codeforces 833B · The Bakery](https://codeforces.com/problemset/problem/833/B) | 2200 | [07.07](../../07-range-queries/07-mo-algorithm/README.md) | distinct values per box, maximised |

## 8. Exercises

1. In the diagram, why does the call for `[6, 8]` only try splits from 4 (or 2) upwards?
2. Show that the ranges of one recursion level scan `O(n)` candidates in total.
3. Verify the quadrangle inequality for `cost(i, j) = (p_j − p_i)²` with non-negative elements.
4. `n = 10⁵`, `k = 20`: estimate the work.

<details>
<summary>Answers</summary>

1. The middle `j = 5` had its best split at 2, so every `j > 5` has a best split `≥ 2`; deeper calls narrow it to
   the split found for their own middle (4 for `j = 7`).
2. Sibling calls share only their boundary `opt`; adding up `opt_hi − opt_lo + 1` over a level gives at most
   `n + (number of calls)`.
3. With `x = p_b − p_a`, `y = p_c − p_b`, `z = p_d − p_c ≥ 0`: `(x + y)² + (y + z)² ≤ (x + y + z)² + y²` is
   `0 ≤ 2xz`, true.
4. `20 · 10⁵ · 17 ≈ 3.4 · 10⁷` cost evaluations.

</details>

## References

- [cp-algorithms · Divide and Conquer DP](https://cp-algorithms.com/dynamic_programming/divide-and-conquer-dp.html)
- [USACO Guide · Divide and Conquer DP](https://usaco.guide/plat/DC-DP)
- [OI Wiki · Quadrangle inequality optimisation (四边形不等式优化)](https://oi-wiki.org/dp/opt/quadrangle/)
