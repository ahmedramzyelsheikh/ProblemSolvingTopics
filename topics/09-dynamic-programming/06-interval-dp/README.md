# 09.06 · Interval DP

> When the last step of a process splits a segment `[i, j]` into two smaller segments — the last multiplication of a
> matrix chain, the last merge of piles, the first or last element taken in a game — the state is the interval
> itself. Fill the table by increasing length; each cell tries every split point: `O(n³)` in general, `O(n²)` when
> only the ends matter.

---

## 1. The idea

```
for length in 1..n:
    for i in 0..n − length:
        j = i + length − 1
        best[i][j] = min over k in [i, j) of best[i][k] + best[k+1][j] + cost(i, k, j)
```

![matrix chain](images/matrix-chain.svg)

**Three shapes of interval DP.**

| Shape | Transition | Example |
|---|---|---|
| split point | `best[i][k] + best[k+1][j] + cost` | matrix chain, merging piles, triangulation |
| ends only | from `[i+1, j]` or `[i, j−1]` | removal game, palindromic subsequence |
| "last element handled" | the element removed last splits the interval | burst balloons, strange printer |

**Games.** For two players taking from either end, store the *difference* "current player's score minus the
other's": `diff[i][j] = max(a[i] − diff[i+1][j], a[j] − diff[i][j−1])`; the first player's score is
`(total + diff) / 2`.

**Rebuilding.** Keep the best `k` per cell and recurse on `[i, k]`, `[k+1, j]`.

```mermaid
flowchart TD
    A["segment [i, j] shrinks to sub-segments"] --> B{"what decides the split?"}
    B -- "a split point k" --> C["O(n) per cell → O(n³)"]
    B -- "only the ends" --> D["O(1) per cell → O(n²)"]
    B -- "the element processed last" --> E["k = last one, sides independent"]
    C --> F["fill by increasing length"]
    D --> F
    E --> F
```

## 2. Complexity

| Shape | Time | Memory |
|---|---|---|
| split point | `O(n³)` | `O(n²)` |
| ends only | `O(n²)` | `O(n²)` (or `O(n)` by diagonals) |
| split point with monotone optimum (Knuth) | `O(n²)` | `O(n²)` (phase 9, part 3) |

`n ≤ 500` is the usual limit for `O(n³)`.

## 3. When to use

| Signal | Use |
|---|---|
| "merge adjacent", "parenthesise", "triangulate a polygon" | split point |
| "take from either end" games | difference DP on ends |
| "remove / burst / print, cost depends on neighbours" | choose the element handled last |
| `n ≤ 500` and a sequence that collapses | think interval DP first |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| merging **any** two piles (not adjacent) | order is free | greedy with a heap (Huffman, 02.06) |
| `n = 10⁵` | `n³` impossible | look for a greedy or a monotone split (Knuth, part 3) |
| the process only grows prefixes | intervals are unnecessary | 1D DP (09.01) |

## 5. Pitfalls

- Filling by `i` then `j` instead of by length: sub-intervals are not ready.
- Choosing the split as the element handled **first** when the sides are not independent; "last" usually is.
- Prefix sums for the cost of a segment, not a loop inside the triple loop.
- `n = 500` with a 64-bit table of `n²` is fine; `n³` 64-bit memory is not.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`interval_dp.hpp`](../../../cpp/include/dynamic_programming/interval_dp.hpp) | [`interval_dp_test.cpp`](../../../cpp/tests/dynamic_programming/interval_dp_test.cpp) |
| C# | [`IntervalDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/IntervalDp.cs) | [`IntervalDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/IntervalDpTests.cs) |
| Java | [`IntervalDp.java`](../../../java/src/main/java/algorithms/dp/IntervalDp.java) | [`IntervalDpTest.java`](../../../java/src/test/java/algorithms/dp/IntervalDpTest.java) |

Implemented: `matrix_chain` (cost and parenthesisation), `merge_piles` (adjacent merges, prefix sums) and
`removal_game` (difference DP). Tests compare with exhaustive recursion over every split or every merge order.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1097 · Removal Game](https://cses.fi/problemset/task/1097) | Dynamic Programming | difference DP on ends |
| [LeetCode 1039 · Minimum Score Triangulation of Polygon](https://leetcode.com/problems/minimum-score-triangulation-of-polygon/) | Medium | split point |
| [LeetCode 312 · Burst Balloons](https://leetcode.com/problems/burst-balloons/) | Hard | the last balloon splits |
| [LeetCode 1000 · Minimum Cost to Merge Stones](https://leetcode.com/problems/minimum-cost-to-merge-stones/) | Hard | merging `k` piles |
| [LeetCode 664 · Strange Printer](https://leetcode.com/problems/strange-printer/) | Hard | first character printed with others |
| [CSES 1744 · Rectangle Cutting](https://cses.fi/problemset/task/1744) | Dynamic Programming | split in two dimensions |
| [Codeforces 1132F · Clear the String](https://codeforces.com/problemset/problem/1132/F) | 2000 | delete equal blocks |
| [Codeforces 607B · Zuma](https://codeforces.com/problemset/problem/607/B) | 1900 | palindromes removed |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1114D · Flood Fill](https://codeforces.com/problemset/problem/1114/D) | 1900 | [09.04](../04-lcs-and-edit-distance/README.md) | compress runs, LCS with the reverse |
| [Codeforces 1025D · Recovering BST](https://codeforces.com/problemset/problem/1025/D) | 2100 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | intervals with a parent on the left or right |

## 8. Exercises

1. Dimensions `10, 30, 5, 60`: compare both parenthesisations by hand.
2. Why is `merge_piles({4, 1, 1, 4}) = 18`?
3. In the removal game, why store the difference instead of the first player's score?
4. Why does "the balloon burst **last**" make the two sides independent, while "first" does not?

<details>
<summary>Answers</summary>

1. `(A1A2)A3`: `10·30·5 + 10·5·60 = 1500 + 3000 = 4500`; `A1(A2A3)`: `30·5·60 + 10·30·60 = 9000 + 18000 = 27000`.
2. Merge `1, 1` (2), then `4, 2` (6), then `6, 4` (10): `2 + 6 + 10 = 18`; merging the pairs first costs 20.
3. After a move the roles swap; the difference of the remaining game, seen from the other player, is exactly what
   is subtracted. A single value per interval suffices.
4. If `k` is last, while the sides are processed `k` is still there and separates them, so each side's cost only
   depends on its own elements and the fixed neighbours `i − 1`, `k`, `j + 1`.

</details>

## References

- [OI Wiki · Interval DP (区间 DP)](https://oi-wiki.org/dp/interval/)
- [USACO Guide · Range DP](https://usaco.guide/gold/dp-ranges)
- [Wikipedia · Matrix chain multiplication](https://en.wikipedia.org/wiki/Matrix_chain_multiplication)
