# 09.03 · Longest increasing subsequence

> The `O(n²)` DP "best length ending at `i`" is the textbook start; the contest version keeps `tails[k]`, the smallest
> possible last element of an increasing subsequence of length `k + 1`. That array is sorted, each new element
> replaces one entry found by binary search, and the length of `tails` is the answer: `O(n log n)`. Parent pointers
> rebuild one sequence; a Fenwick tree over values counts them all.

---

## 1. The idea

**Quadratic DP.** `len[i] = 1 + max(len[j] : j < i, a[j] < a[i])`. Simple, and it generalises to any "chain" order.

**Patience sorting.** Scan left to right:

```
for x in a:
    k = first index with tails[k] ≥ x          (strict LIS; use > x for non-decreasing)
    if k == len(tails): append x  else: tails[k] = x
```

![tails](images/tails.svg)

`tails` is not an LIS itself (above, `1 2 5 6` happens to be one, but in general it mixes subsequences); its length
is. To rebuild a sequence, store for each element the index currently at `tails[k − 1]` as its parent.

**Counting LIS.** Process values in order; a Fenwick tree (07.02) over compressed values stores, for each prefix of
values, the pair *(best length, number of ways)*. Element `x` asks the prefix of values `< x`, extends it by one and
writes the result at `x`.

**Variants.**

| Want | Change |
|---|---|
| non-decreasing | `upper_bound` instead of `lower_bound` |
| decreasing | negate the values |
| minimum number of decreasing sequences covering `a` | = LIS length (Dilworth) |
| 2D chains (envelopes) | sort by first key ascending, second **descending**, LIS on the second |

```mermaid
flowchart TD
    A["longest chain under an order"] --> B{"n ≤ 5000?"}
    B -- yes --> C["O(n²) len[i] DP"]
    B -- no --> D["tails + binary search: O(n log n)"]
    D --> E["parents → one sequence"]
    D --> F["Fenwick over values → count / weighted"]
```

## 2. Complexity

| Method | Time | Memory |
|---|---|---|
| quadratic DP | `O(n²)` | `O(n)` |
| tails + binary search | `O(n log n)` | `O(n)` |
| counting with a Fenwick tree | `O(n log n)` | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "longest strictly / non-strictly increasing subsequence" | tails |
| "nest boxes / envelopes", chains of pairs | sort + LIS |
| "minimum removals to make the array sorted" | `n − LIS` |
| LCS of two permutations | map one to positions in the other, then LIS |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| contiguous increasing runs | not a subsequence problem | one linear scan |
| general LCS of two sequences with repeats | LIS reduction needs distinct values | LCS DP (09.04) |
| weights on elements (maximum-sum increasing subsequence) | tails stores no sums | Fenwick of max sums over values |

## 5. Pitfalls

- `lower_bound` vs `upper_bound`: strict vs non-strict changes answers on equal values.
- Printing `tails` as the sequence.
- Envelopes sorted by width with heights **ascending** on ties: equal widths then nest wrongly.
- Counting mod `p`: compare lengths, not counts (counts may be `0 mod p`).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`lis.hpp`](../../../cpp/include/dynamic_programming/lis.hpp) | [`lis_test.cpp`](../../../cpp/tests/dynamic_programming/lis_test.cpp) |
| C# | [`Lis.cs`](../../../csharp/src/Algorithms/DynamicProgramming/Lis.cs) | [`LisTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/LisTests.cs) |
| Java | [`Lis.java`](../../../java/src/main/java/algorithms/dp/Lis.java) | [`LisTest.java`](../../../java/src/test/java/algorithms/dp/LisTest.java) |

Implemented: `lis_length` (strict or non-strict), `lis_indices` (one strict LIS by parent pointers) and `count_lis`
(length and number of LIS modulo `p` with a Fenwick tree). Tests enumerate all subsequences of random arrays.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 300 · Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/) | Medium | both methods |
| [CSES 1145 · Increasing Subsequence](https://cses.fi/problemset/task/1145) | Dynamic Programming | `n = 2 · 10⁵`: tails |
| [Library Checker longest_increasing_subsequence · Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | other | print one LIS |
| [LeetCode 1964 · Find the Longest Valid Obstacle Course at Each Position](https://leetcode.com/problems/find-the-longest-valid-obstacle-course-at-each-position/) | Hard | non-decreasing, length per prefix |
| [Codeforces 340D · Bubble Sort Graph](https://codeforces.com/problemset/problem/340/D) | 1500 | independent set = LIS |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 354 · Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | sort with descending ties |
| [LeetCode 673 · Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/) | Medium | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | counting with a Fenwick tree |
| [LeetCode 1713 · Minimum Operations to Make a Subsequence](https://leetcode.com/problems/minimum-operations-to-make-a-subsequence/) | Hard | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | LCS with a permutation → LIS |

## 8. Exercises

1. Run the tails method on `3 1 4 1 5 9 2 6` and give the final `tails`. Is it a subsequence of the input?
2. Which change gives the longest non-decreasing subsequence?
3. Envelopes `(2,3), (5,4), (6,4), (6,7)`: what does sorting by `(w asc, h desc)` give, and what is the answer?
4. Why does LCS of two permutations equal an LIS?

<details>
<summary>Answers</summary>

1. `1 2 5 6`; here it is also a subsequence, but in general it need not be (`tails` mixes different runs).
2. Find the first tail strictly greater than `x` (`upper_bound`).
3. `(2,3), (5,4), (6,7), (6,4)`; heights `3 4 7 4` have strict LIS 3: `(2,3) ⊂ (5,4) ⊂ (6,7)`.
4. Replace each element of the first permutation by its position in the second. A common subsequence is exactly a
   subsequence whose positions increase.

</details>

## References

- [cp-algorithms · Longest increasing subsequence](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html)
- [USACO Guide · Longest Increasing Subsequence](https://usaco.guide/gold/lis)
- [Wikipedia · Patience sorting](https://en.wikipedia.org/wiki/Patience_sorting)
