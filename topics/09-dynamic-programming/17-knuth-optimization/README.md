# 09.17 · Knuth optimisation

> Interval DPs `dp[i][j] = min_{i ≤ k < j} dp[i][k] + dp[k+1][j] + cost(i, j)` (09.06) cost `O(n³)`. When `cost` is
> monotone on nested intervals and satisfies the quadrangle inequality, the best split is sandwiched:
> `opt[i][j−1] ≤ opt[i][j] ≤ opt[i+1][j]`. Scanning only that range makes each diagonal cost `O(n)` and the whole DP
> `O(n²)`.

---

## 1. The idea

```
for length in 2..n:
    for i, j = i + length − 1:
        for k in opt[i][j−1] .. opt[i+1][j]:
            try dp[i][k] + dp[k+1][j]
        dp[i][j] = best + cost(i, j);  opt[i][j] = argmin
```

![opt ranges](images/opt-ranges.svg)

**Why `O(n²)`.** For a fixed length, the ranges telescope: `Σ_i (opt[i+1][j] − opt[i][j−1] + 1) ≤ n + opt[last] −
opt[first] = O(n)`. There are `n` lengths.

**Conditions (Knuth–Yao).** For `a ≤ b ≤ c ≤ d`:
- quadrangle inequality `cost(a, c) + cost(b, d) ≤ cost(a, d) + cost(b, c)`;
- monotonicity `cost(b, c) ≤ cost(a, d)`.

Sums of segments (merging piles, cutting a stick, optimal binary search trees) satisfy both.

```mermaid
flowchart TD
    A["interval DP with a split point, O(n³)"] --> B{"cost satisfies quadrangle + monotone?"}
    B -- yes --> C["store opt[i][j]; scan opt[i][j−1] .. opt[i+1][j]"]
    C --> D["O(n²)"]
    B -- no --> E["keep O(n³), or look for another structure"]
```

## 2. Complexity

| Version | Time | Memory |
|---|---|---|
| interval DP | `O(n³)` | `O(n²)` |
| Knuth | `O(n²)` | `O(n²)` (`opt` table) |

`n = 5000`: `2.5 · 10⁷` instead of `10¹¹`.

## 3. When to use

| Signal | Use |
|---|---|
| merge adjacent piles, cost = sum of the merged segment | Knuth |
| cut a stick at given points, cost = current length | Knuth on the cut points |
| optimal binary search tree from access frequencies | Knuth (the original use) |
| `n ≤ 5000` with an `O(n³)` interval DP and a segment-sum cost | try Knuth, verify on random tests |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the cost depends on the split point, not only on `(i, j)` | Knuth's argument fails | plain interval DP |
| a layered partition `dp[g][j]` | — | divide and conquer (09.16) |
| merge piles with `n = 10⁵` | `n²` too slow | Garsia–Wachs algorithm |

## 5. Pitfalls

- Initialising `opt[i][i]` (or `opt[i][i+1]`) wrongly; the first diagonal defines all ranges.
- Clamping the range to `[i, j − 1]` (or `[i + 1, j − 1]` for cut points).
- Storing the first or last best `k` inconsistently can break monotonicity on ties; keep the first.
- Applying Knuth to a cost that is not monotone: answers silently become wrong — compare with `O(n³)`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`knuth_optimization.hpp`](../../../cpp/include/dynamic_programming/knuth_optimization.hpp) | [`knuth_optimization_test.cpp`](../../../cpp/tests/dynamic_programming/knuth_optimization_test.cpp) |
| C# | [`KnuthOptimization.cs`](../../../csharp/src/Algorithms/DynamicProgramming/KnuthOptimization.cs) | [`KnuthOptimizationTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/KnuthOptimizationTests.cs) |
| Java | [`KnuthOptimization.java`](../../../java/src/main/java/algorithms/dp/KnuthOptimization.java) | [`KnuthOptimizationTest.java`](../../../java/src/test/java/algorithms/dp/KnuthOptimizationTest.java) |

Implemented: `merge_piles_knuth` and `min_cut_cost` (cut a stick). Tests compare with the `O(n³)` interval DP of
09.06 and with a direct cubic DP over the cut points.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1547 · Minimum Cost to Cut a Stick](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) | Hard | cut points as intervals |
| [CSES 2088 · Knuth Division](https://cses.fi/problemset/task/2088) | Advanced Techniques | merging piles, `n = 5000` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1000 · Minimum Cost to Merge Stones](https://leetcode.com/problems/minimum-cost-to-merge-stones/) | Hard | [09.06](../06-interval-dp/README.md) | `k = 2` is Knuth; general `k` needs the extra state |

## 8. Exercises

1. Why does the diagram's interval `[1, 4]` only try 2 of 3 splits?
2. Show that `cost(i, j) = p_{j+1} − p_i` (sum of a segment, non-negative elements) satisfies both conditions.
3. Where does the `O(n²)` bound come from?
4. What goes wrong if you clamp the range to `[i, j]` instead of `[i, j − 1]`?

<details>
<summary>Answers</summary>

1. The range is `opt[1][3] = 2 .. opt[2][4] = 3`, two candidates instead of `k = 1, 2, 3`.
2. Equality holds in the quadrangle inequality (both sides equal `p_{c+1} − p_a + p_{d+1} − p_b`), and nested segments
   of non-negative elements have smaller sums.
3. For a fixed length the scanned ranges telescope to `O(n)`; `n` lengths give `O(n²)`.
4. `k = j` would split `[i, j]` into `[i, j]` and an empty right part, reading `dp[j+1][j]` — an invalid state.

</details>

## References

- [cp-algorithms · Knuth's Optimization](https://cp-algorithms.com/dynamic_programming/knuth-optimization.html)
- [USACO Guide · Range DP (Knuth section)](https://usaco.guide/gold/dp-ranges)
- [OI Wiki · Quadrangle inequality optimisation (四边形不等式优化)](https://oi-wiki.org/dp/opt/quadrangle/)
