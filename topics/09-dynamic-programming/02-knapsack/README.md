# 09.02 · Knapsack family

> Items with weights and values, a capacity, and a choice per item: take it or not (0/1), take it any number of times
> (unbounded), or up to `cᵢ` times (bounded). The state is "first `i` items, capacity used `w`", and one array of size
> `W + 1` holds a whole layer. The same table answers subset sums, partitions and "count the ways to reach a sum".

---

## 1. The idea

```
0/1:        for each item (w, v): for c from W down to w: best[c] = max(best[c], best[c − w] + v)
unbounded:  for each item (w, v): for c from w up to W:   best[c] = max(best[c], best[c − w] + v)
```

Going **down** reads values from the previous layer (each item once); going **up** may reuse the item just added
(unbounded).

![rows](images/rows.svg)

| Variant | Trick | Cost |
|---|---|---|
| 0/1 | capacities downwards | `O(nW)` |
| unbounded | capacities upwards | `O(nW)` |
| bounded (`cᵢ` copies) | split into 1, 2, 4, …, rest and run 0/1 | `O(W Σ log cᵢ)` |
| subset sums / partition | boolean `reachable[s]` (a bitset is 64× faster) | `O(n S / 64)` |
| huge `W`, small values | swap roles: `lightest[value]` | `O(n · Σv)` |
| reconstruct the chosen items | keep the 2D table and walk back | `O(nW)` memory |

**Counting.** Replace `max` by `+` (and the start `best[0] = 1`): number of subsets with a given sum, number of ways
to make change.

```mermaid
flowchart TD
    A["items, capacity, take/skip"] --> B{"how many copies of each item?"}
    B -- "one" --> C["0/1: capacities downwards"]
    B -- "unlimited" --> D["unbounded: capacities upwards"]
    B -- "c_i" --> E["binary splitting → 0/1"]
    A --> F{"capacity huge, values small?"}
    F -- yes --> G["DP over value: minimum weight"]
```

## 2. Complexity

| Variant | Time | Memory |
|---|---|---|
| 0/1, unbounded | `O(nW)` | `O(W)` |
| bounded with splitting | `O(W Σ log cᵢ)` | `O(W)` |
| by value | `O(n V)` (`V = Σ vᵢ`) | `O(V)` |
| with reconstruction | `O(nW)` | `O(nW)` |

This is pseudo-polynomial: fine for `W ≤ 10⁵ … 10⁶`, hopeless for `W = 10⁹` (use value-DP or meet in the middle).

## 3. When to use

| Signal | Use |
|---|---|
| "choose items under a budget, maximise value" | 0/1 knapsack |
| "can the set be split into two equal halves" | subset sum to `S/2` |
| "how many ways to reach exactly `s`" | counting knapsack |
| two budgets (zeros and ones, weight and volume) | 2D capacity `best[a][b]` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| fractions of items allowed | greedy is optimal | sort by value / weight (01.09) |
| `n ≤ 40`, `W` huge | the table is too big | meet in the middle (01.12) |
| `W` and values both huge, `n` small | — | branch and bound, or meet in the middle |
| order of items matters (sequences) | knapsack counts sets | DP over positions (09.01) |

## 5. Pitfalls

- 0/1 with capacities going **up**: items are taken several times.
- `best` initialised to 0 means "capacity at most `c`"; for "exactly `c`" start from `−∞` except `best[0] = 0`.
- Bounded knapsack by looping `cᵢ` copies: `O(W Σ cᵢ)` — too slow for large counts.
- Reconstruction from the 1D array is impossible; keep the 2D table (or a `taken[i][c]` bit table).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`knapsack.hpp`](../../../cpp/include/dynamic_programming/knapsack.hpp) | [`knapsack_test.cpp`](../../../cpp/tests/dynamic_programming/knapsack_test.cpp) |
| C# | [`Knapsack.cs`](../../../csharp/src/Algorithms/DynamicProgramming/Knapsack.cs) | [`KnapsackTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/KnapsackTests.cs) |
| Java | [`Knapsack.java`](../../../java/src/main/java/algorithms/dp/Knapsack.java) | [`KnapsackTest.java`](../../../java/src/test/java/algorithms/dp/KnapsackTest.java) |

Implemented: `knapsack_01`, `knapsack_01_choice` (reconstruction), `knapsack_unbounded`, `knapsack_bounded` (binary
splitting), `subset_sums` and `knapsack_by_value`. Tests compare every variant with enumerating all subsets or all
count vectors.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1158 · Book Shop](https://cses.fi/problemset/task/1158) | Dynamic Programming | 0/1 knapsack |
| [CSES 1745 · Money Sums](https://cses.fi/problemset/task/1745) | Dynamic Programming | reachable subset sums |
| [LeetCode 416 · Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) | Medium | subset sum to `S/2` |
| [LeetCode 494 · Target Sum](https://leetcode.com/problems/target-sum/) | Medium | counting with an offset |
| [LeetCode 474 · Ones and Zeroes](https://leetcode.com/problems/ones-and-zeroes/) | Medium | two capacities |
| [LeetCode 518 · Coin Change II](https://leetcode.com/problems/coin-change-ii/) | Medium | unbounded counting |
| [CSES 1159 · Book Shop II](https://cses.fi/problemset/task/1159) | Additional Problems II | bounded: binary splitting |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1093 · Two Sets II](https://cses.fi/problemset/task/1093) | Dynamic Programming | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | count halves, divide by 2 with an inverse |
| [Codeforces 1516C · Baby Ehab Partitions Again](https://codeforces.com/problemset/problem/1516/C) | 1700 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | partition test + lowest set bit |

## 8. Exercises

1. Items `(w, v)`: `(4, 5), (8, 12), (5, 8), (3, 1)`, capacity 10. Which items does the optimum take?
2. Why does the inner loop go downwards for 0/1 and upwards for unbounded?
3. An item may be taken up to 13 times. Into which pieces does binary splitting cut it, and why is every count
   `0..13` still possible?
4. `n = 100`, `W = 10⁹`, values `≤ 1000`. Which DP fits?

<details>
<summary>Answers</summary>

1. Items 0 and 2 (weight 9, value 13).
2. Downwards, `best[c − w]` still holds the layer without the current item. Upwards, it may already include the
   item, which is exactly "take it again".
3. `1, 2, 4, 6`: every number `0..7` is a subset of `1, 2, 4`, and adding `6` covers `6..13`.
4. DP over value: `lightest[v]` = minimum weight for total value `v`, `Σv ≤ 10⁵`; answer is the largest `v` with
   `lightest[v] ≤ W`.

</details>

## References

- [cp-algorithms · Knapsack Problem](https://cp-algorithms.com/dynamic_programming/knapsack.html)
- [USACO Guide · Knapsack DP](https://usaco.guide/gold/knapsack)
- [Wikipedia · Knapsack problem](https://en.wikipedia.org/wiki/Knapsack_problem)
