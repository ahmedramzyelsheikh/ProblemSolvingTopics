# 09.18 · Aliens trick (λ-optimisation, WQS binary search)

> A DP with "use exactly (or at most) `k` things" carries `k` as a dimension: `O(nk)`. If the best value `f(k)` is
> **concave** in `k`, remove the dimension: charge a price `λ` for every thing used, solve the unconstrained problem
> (tracking how many things the optimum uses), and binary search `λ` until the optimum uses `k`. The answer is
> `value(λ) + λ·k`. `O(n log C)` instead of `O(nk)`.

---

## 1. The idea

For a fixed `λ`, solve `g(λ) = max over c of (f(c) − λ·c)` with an ordinary DP that adds `−λ` whenever it starts a new
thing and breaks ties towards fewer things. Because `f` is concave, the maximiser `c(λ)` decreases as `λ` grows.

```
lo = 0, hi = big
while lo < hi:
    mid = (lo + hi) / 2
    if count(mid) ≤ k: hi = mid  else: lo = mid + 1
answer = value(lo) + lo · k
```

![lambda search](images/lambda-search.svg)

**Why `value + λ·k` is right even if `count(λ) < k`.** At the smallest `λ` with `count ≤ k`, the line of slope `λ`
touches `f` along a flat stretch that contains `k` (concavity, integer slopes), so `f(k) − λk` equals the optimum.

**Tie-breaking matters.** With "fewer things on ties", `count(λ)` is the left end of the stretch; the binary search
must use the same rule everywhere.

```mermaid
flowchart TD
    A["DP with a count dimension k"] --> B{"f(k) concave in k?"}
    B -- no --> C["keep the dimension (or D&C, 09.16)"]
    B -- yes --> D["penalty λ per unit, drop the dimension"]
    D --> E["DP returns (best value, count) with fewest-count ties"]
    E --> F["binary search smallest λ with count ≤ k"]
    F --> G["answer = value + λ·k"]
```

## 2. Complexity

| Version | Time |
|---|---|
| DP with `k` dimension | `O(nk)` |
| Aliens trick | `O(n log C)` with `C` the range of `λ` (integer slopes) |
| combined with CHT or D&C inside | `O(n log n log C)` |

## 3. When to use

| Signal | Use |
|---|---|
| "exactly / at most `k` segments, groups, transactions" with `k` up to `n` | Aliens |
| the problem with `k` + 1 is "never worse by more than" the step before (diminishing returns) | concavity likely |
| `k` stock transactions, `k` disjoint subarrays, `k` facilities on a line | classic concave examples |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `f(k)` is not concave | the binary search jumps over `k` | keep `k` as a dimension |
| `k` is small (≤ 20) | the trick is not needed | `O(nk)` |
| real-valued penalties with non-integer slopes | precision | binary search on doubles with care, or rationals |

## 5. Pitfalls

- Inconsistent tie-breaking between the DP and the search condition.
- Returning `value(λ)` instead of `value(λ) + λ·k`.
- "At most `k`" vs "exactly `k`": for "at most", first check whether the unconstrained optimum already uses `≤ k`.
- Search range: `λ` up to the largest possible marginal gain (e.g. `Σ|a_i|`).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`aliens_trick.hpp`](../../../cpp/include/dynamic_programming/aliens_trick.hpp) | [`aliens_trick_test.cpp`](../../../cpp/tests/dynamic_programming/aliens_trick_test.cpp) |
| C# | [`AliensTrick.cs`](../../../csharp/src/Algorithms/DynamicProgramming/AliensTrick.cs) | [`AliensTrickTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/AliensTrickTests.cs) |
| Java | [`AliensTrick.java`](../../../java/src/main/java/algorithms/dp/AliensTrick.java) | [`AliensTrickTest.java`](../../../java/src/test/java/algorithms/dp/AliensTrickTest.java) |

Implemented: `best_subarrays_with_penalty` (penalised DP returning value and count) and
`max_sum_at_most_k_subarrays`. Tests compare with the `O(nk)` DP over the count on random arrays.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 188 · Best Time to Buy and Sell Stock IV](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/) | Hard | penalty per transaction |
| [Codeforces 958E2 · Guard Duty (medium)](https://codeforces.com/problemset/problem/958/E2) | 2200 | `k` disjoint gaps, concave |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1279F · New Year and Handle Change](https://codeforces.com/problemset/problem/1279/F) | 2800 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | `k` segment flips with a penalty |
| [Codeforces 739E · Gosha is hunting](https://codeforces.com/problemset/problem/739/E) | 3000 | [09.12](../12-probability-dp/README.md) | two limits: penalise one, DP the other |

## 8. Exercises

1. From the diagram, why is the answer for `k = 2` equal to 15?
2. Why must the DP break ties towards fewer subarrays?
3. Give a reason why "max sum of at most `k` disjoint subarrays" is concave in `k`.
4. What happens at `λ = 6` in the table, and why is `value + 2λ` still 15?

<details>
<summary>Answers</summary>

1. `λ = 2` is the smallest price whose optimum uses ≤ 2 subarrays: value 11 with 2 subarrays, `11 + 2·2 = 15`
   (subarrays `5 −2 3` and `4 −1 6`).
2. The search needs a well-defined `count(λ)` that is monotone in `λ`; ties broken towards fewer keep the left end of
   the flat stretch, which matches the condition `count ≤ k`.
3. It is a min-cost-flow style problem (each extra subarray is an augmenting path), and successive augmenting paths
   in such problems have non-increasing gains.
4. At `λ = 6` the optimum uses one subarray (value 3), but the line of slope 6 also touches `f` at `k = 2`:
   `f(2) − 12 = 3`, so `3 + 12 = 15`.

</details>

## References

- [Codeforces · Incredibly beautiful DP optimization from N^3 to N log^2 N](https://codeforces.com/blog/entry/49691)
- [USACO Guide · Lagrangian Relaxation (Aliens Trick)](https://usaco.guide/adv/lagrange)
- [OI Wiki · WQS binary search (wqs 二分)](https://oi-wiki.org/dp/opt/wqs-binary-search/)
