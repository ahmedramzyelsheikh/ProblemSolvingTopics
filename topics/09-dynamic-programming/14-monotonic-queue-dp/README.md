# 09.14 · Monotonic queue optimisation

> When a transition takes the best value over a **sliding window** of previous states — `dp[i] = a[i] + max(dp[j] :
> i − k ≤ j < i)` — keep the candidates in a deque with decreasing values (02.03). The front is the window maximum,
> stale indices leave from the front, dominated ones from the back: every state enters and leaves once, so the DP
> drops from `O(nk)` to `O(n)`. Bounded knapsack becomes `O(nW)` the same way, one deque per residue class.

---

## 1. The idea

```
deque = [0]
for i in 1..n−1:
    while front < i − k: pop front                    out of the window
    dp[i] = a[i] + dp[front]
    while dp[back] ≤ dp[i]: pop back                   dominated forever: older and not better
    push i
```

![window](images/window.svg)

**Why popping the back is safe.** If `j < i` and `dp[j] ≤ dp[i]`, then `j` leaves the window first and is never
better than `i`: it can never be the answer again.

**Bounded knapsack.** For an item `(w, v, c)`, capacities with the same remainder `r = cap mod w` only talk to each
other: `new[r + t·w] = max over s in [t − c, t] of old[r + s·w] − s·v + t·v`. That is a window maximum of
`old[r + s·w] − s·v` over `s`, one deque per remainder: `O(W)` per item.

```mermaid
flowchart TD
    A["dp[i] = f(i) + best of dp over an index window"] --> B{"window edges only move right?"}
    B -- yes --> C["monotonic deque: O(n)"]
    B -- no --> D["segment tree / sparse table: O(n log n)"]
    A --> E{"transition value depends on i and j together (a·j·x_i)?"}
    E -- yes --> F["convex hull trick (09.15)"]
```

## 2. Complexity

| DP | Plain | With the deque |
|---|---|---|
| window of length `k` | `O(nk)` | `O(n)` |
| bounded knapsack (`c` copies) | `O(W Σ c)` (or `O(W Σ log c)` with splitting) | `O(nW)` |
| memory | — | `O(k)` deque |

## 3. When to use

| Signal | Use |
|---|---|
| "jump at most `k` steps", "choose with gaps at most `k`" | window maximum |
| `dp[i] = min over j in [i − k, i) of dp[j] + cost(j) + cost(i)` (separable) | window minimum of `dp[j] + cost(j)` |
| bounded knapsack with large counts | residue classes + deque |
| shortest subarray with sum ≥ K (prefix sums) | monotonic deque of prefixes |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the window's left edge moves backwards | deque invariant breaks | segment tree (07.03) |
| the transition multiplies `i` and `j` terms | not a plain window maximum | convex hull trick (09.15) |
| the best `j` is monotone in `i` but not in a window | — | divide and conquer (09.16) |

## 5. Pitfalls

- Popping stale indices *after* reading the front.
- `<` vs `≤` when popping the back: both are correct for the value, but `≤` keeps the deque smaller.
- Bounded knapsack: the deque key must subtract `s·v`, and the answer adds `t·v` back.
- Mixing up "window of length `k`" (`j ≥ i − k`) and "`k` elements before" (`j > i − k`).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`monotonic_queue_dp.hpp`](../../../cpp/include/dynamic_programming/monotonic_queue_dp.hpp) | [`monotonic_queue_dp_test.cpp`](../../../cpp/tests/dynamic_programming/monotonic_queue_dp_test.cpp) |
| C# | [`MonotonicQueueDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/MonotonicQueueDp.cs) | [`MonotonicQueueDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/MonotonicQueueDpTests.cs) |
| Java | [`MonotonicQueueDp.java`](../../../java/src/main/java/algorithms/dp/MonotonicQueueDp.java) | [`MonotonicQueueDpTest.java`](../../../java/src/test/java/algorithms/dp/MonotonicQueueDpTest.java) |

Implemented: `jump_game_max_score` (window maximum) and `bounded_knapsack_monotone` (residue classes). Tests compare
with the `O(nk)` DP and with a knapsack that adds every copy separately.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1696 · Jump Game VI](https://leetcode.com/problems/jump-game-vi/) | Medium | window maximum |
| [LeetCode 1425 · Constrained Subsequence Sum](https://leetcode.com/problems/constrained-subsequence-sum/) | Hard | window maximum, optional start |
| [Codeforces 372C · Watching Fireworks is Fun](https://codeforces.com/problemset/problem/372/C) | 2100 | window of positions per firework |
| [Codeforces 1077F2 · Pictures with Kittens (hard version)](https://codeforces.com/problemset/problem/1077/F2) | 2100 | one deque per layer |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 862 · Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) | Hard | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [02.03](../../02-linear-data-structures/03-queues-and-deques/README.md) | deque of prefix sums |
| [CSES 1159 · Book Shop II](https://cses.fi/problemset/task/1159) | Additional Problems II | [09.02](../02-knapsack/README.md) | bounded knapsack by residues |

## 8. Exercises

1. In the diagram, why does the deque become `[3]` at `i = 3`?
2. Prove that each index is pushed and popped at most once.
3. Turn `dp[i] = min_{i−k ≤ j < i} (dp[j] + c[j]) + d[i]` into a deque DP.
4. In the bounded knapsack, why do capacities with different remainders not interact?

<details>
<summary>Answers</summary>

1. `best[3] = 4 + 0 = 4` is larger than `best[1] = 0` and `best[2] = −1`, so both are popped from the back; index 0
   already left the window.
2. Every index is pushed once (when computed) and removed at most once (front or back); `n` pushes and at most `n`
   pops.
3. Keep a deque of `j` with increasing `dp[j] + c[j]`; the front is the minimum; `dp[i] = front value + d[i]`.
4. Adding copies of an item of weight `w` changes the capacity by multiples of `w`, so the remainder modulo `w` is
   fixed.

</details>

## References

- [cp-algorithms · Minimum stack / Minimum queue](https://cp-algorithms.com/data_structures/stack_queue_modification.html)
- [USACO Guide · Sliding Window](https://usaco.guide/gold/sliding-window)
- [OI Wiki · Monotonic queue optimisation (单调队列优化 DP)](https://oi-wiki.org/dp/opt/monotonous-queue-stack/)
