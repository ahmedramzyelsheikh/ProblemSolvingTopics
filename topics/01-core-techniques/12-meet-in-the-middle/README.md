# 01.12 · Meet in the middle

> When brute force over all `2ⁿ` subsets is too slow but `2^(n/2)` is fine, split the input in two halves, enumerate
> each half separately, and combine the two lists with sorting and binary search or two pointers. `n = 40` goes from
> `10¹²` operations to about `10⁷`.

---

## 1. The idea

Many subset questions can be written as "find a pair (subset of the left half, subset of the right half) such that
`f(left) ⊕ f(right)` satisfies a condition". Enumerate the `2^(n/2)` values on each side, sort one side, and for every
value on the other side find its partners with binary search (01.02) or a two-pointer sweep (01.04).

![halves](images/halves.svg)

![cost](images/cost.svg)

```mermaid
flowchart LR
    A["n ≤ 40 items"] --> B["split: first ⌊n/2⌋ | rest"]
    B --> C["all subset sums of the left half<br/>2^(n/2) values"]
    B --> D["all subset sums of the right half<br/>2^(n/2) values"]
    D --> E["sort"]
    C --> F["for each left value x:<br/>binary search / two pointers in the right list"]
    E --> F
    F --> G["count / best / exists"]
```

## 2. Variants

| Question | Combine step | Cost |
|---|---|---|
| number of subsets with sum exactly `X` ([CSES 1628](https://cses.fi/problemset/task/1628)) | `equal_range(right, X − x)` | `O(2^(n/2) · n)` |
| subset sum closest to a goal ([LeetCode 1755](https://leetcode.com/problems/closest-subsequence-sum/)) | both lists sorted, two pointers from opposite ends | `O(2^(n/2) · n)` |
| maximum subset sum modulo `m` ([Codeforces 888E](https://codeforces.com/problemset/problem/888/E)) | for each `x`, the largest `y < m − x`, or the largest `y` overall | `O(2^(n/2) · n)` |
| four numbers with a given sum ([CSES 1642](https://cses.fi/problemset/task/1642)) | split into pairs: hash map of pair sums | `O(n²)` |
| split into two halves with minimal difference of sums, equal sizes ([LeetCode 2035](https://leetcode.com/problems/partition-array-into-two-arrays-to-minimize-sum-difference/)) | group left sums by size, binary search per size | `O(2^(n/2) · n)` |

The subset sums of one half are built in `O(2^(n/2))` with the lowest-bit trick from 01.10:
`sum[mask] = sum[mask without its lowest bit] + a[lowest bit]`.

Counting with **duplicate sums** needs `upper_bound − lower_bound` (or a hash map of counts), not a plain two-pointer walk
that moves both pointers on a match — the trace above has distinct sums, real inputs often do not.

## 3. Complexity

| `n` | brute force `2ⁿ` | meet in the middle |
|---|---|---|
| 20 | `10⁶` — brute force is fine | unnecessary |
| 30 | `10⁹` — too slow | `≈ 5 · 10⁵` |
| 40 | `10¹²` | `≈ 2 · 10⁷` |
| 50 | `10¹⁵` | `≈ 1.7 · 10⁹` — borderline, needs a tight constant |

Memory is `O(2^(n/2))` — `2²⁰` 64-bit values = 8 MB per half.

## 4. When to use

| Signal | Example |
|---|---|
| `n ≤ 40` (sometimes 45) and "choose a subset" | subset sums, knapsack with huge weights |
| weights or values too large for DP over sums (`10⁹`) | DP table would be enormous |
| the condition splits into "left part + right part" | sums, XORs, products modulo `m` |
| bidirectional search on a state graph (start and goal both known) | puzzles, 15-puzzle with limited depth |

## 5. When not to (and what to do instead)

| Situation | Why not | Instead |
|---|---|---|
| `n ≤ 20–25` | plain brute force is simpler | enumerate masks (01.10) |
| values are small (sums ≤ `10⁵`–`10⁶`) | a DP over sums is polynomial | subset-sum / knapsack DP (phase 9) |
| `n` around 100 | `2⁵⁰` per half | DP, greedy, or problem-specific structure |
| the condition couples the halves in a way that is not a simple combination | sorting one side does not help | reformulate, or a different technique |

## 6. Pitfalls

- Uneven split (`n/2` vs `n − n/2`) is fine; forgetting the **empty** subset on one side is not.
- Overflow: sums of 40 values up to `10⁹` reach `4 · 10¹⁰` — 64-bit.
- Duplicate sums when counting (see above).
- Sorting both lists when only one needs to be sorted — fine, but for counting, sort the side you search in.
- Recomputing subset sums with an `O(n)` loop per mask (`O(2^(n/2) · n)`) is acceptable; recursion that copies vectors
  is not.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`meet_in_the_middle.hpp`](../../../cpp/include/core_techniques/meet_in_the_middle.hpp) | [`meet_in_the_middle_test.cpp`](../../../cpp/tests/core_techniques/meet_in_the_middle_test.cpp) |
| C# | [`MeetInTheMiddle.cs`](../../../csharp/src/Algorithms/CoreTechniques/MeetInTheMiddle.cs) | [`MeetInTheMiddleTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/MeetInTheMiddleTests.cs) |
| Java | [`MeetInTheMiddle.java`](../../../java/src/main/java/algorithms/coretechniques/MeetInTheMiddle.java) | [`MeetInTheMiddleTest.java`](../../../java/src/test/java/algorithms/coretechniques/MeetInTheMiddleTest.java) |

Implemented: `subset_sums` (lowest-bit DP over masks), `count_subsets_with_sum`, `closest_subset_sum`,
`max_subset_sum_mod`. Tests compare with full enumeration on 300 random arrays each and check 40 ones with target 20
(`C(40, 20) = 137 846 528 820`).

## 8. Practice problems

Meet in the middle always combines earlier tools — enumeration (01.10), sorting (01.01) and searching (01.02 / 01.04) —
so every problem here is a mix. Phase 0 skills and the standard library's arrays, strings and hash maps are assumed.

### Pure

Meet in the middle is a way of combining earlier techniques, so it has no pure problems.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1628 · Meet in the Middle](https://cses.fi/problemset/task/1628) | Advanced Techniques | [01.01](../01-sorting/README.md), [01.02](../02-binary-search/README.md), [01.10](../10-bit-manipulation/README.md) | count subsets with sum `x`, `n ≤ 40` |
| [CSES 1642 · Sum of Four Values](https://cses.fi/problemset/task/1642) | Sorting and Searching | [01.04](../04-two-pointers/README.md) | pair sums as two halves |
| [LeetCode 1755 · Closest Subsequence Sum](https://leetcode.com/problems/closest-subsequence-sum/) | Hard | [01.01](../01-sorting/README.md), [01.04](../04-two-pointers/README.md), [01.10](../10-bit-manipulation/README.md) | closest sum with two pointers |
| [Codeforces 888E · Maximum Subsequence](https://codeforces.com/problemset/problem/888/E) | 1800 | [01.01](../01-sorting/README.md), [01.02](../02-binary-search/README.md), [01.10](../10-bit-manipulation/README.md) | maximum sum modulo `m` |
| [LeetCode 2035 · Partition Array Into Two Arrays to Minimize Sum Difference](https://leetcode.com/problems/partition-array-into-two-arrays-to-minimize-sum-difference/) | Hard | [01.01](../01-sorting/README.md), [01.02](../02-binary-search/README.md), [01.10](../10-bit-manipulation/README.md) | sums grouped by subset size |
| [LeetCode 805 · Split Array With Same Average](https://leetcode.com/problems/split-array-with-same-average/) | Hard | [01.10](../10-bit-manipulation/README.md) | sums by size in a hash set |
| [Codeforces 585D · Lizard Era: Beginning](https://codeforces.com/problemset/problem/585/D) | 2300 | [01.01](../01-sorting/README.md), [01.11](../11-recursion-and-backtracking/README.md) | `3^(n/2)` states per half, hash map of differences |

## 9. Exercises

1. Count the subsets of `n ≤ 40` numbers whose sum lies in `[L, R]`.
2. `n ≤ 40` items with weights and values, capacity `W ≤ 10¹⁸`: maximum value (0/1 knapsack with huge weights).
3. Why does splitting into three parts not give `O(3 · 2^(n/3))` for subset-sum counting?

<details>
<summary>Answers</summary>

1. For each left sum `x`, count right sums in `[L − x, R − x]` with two binary searches.
2. Enumerate both halves as `(weight, value)`; sort the right half by weight, drop dominated pairs (heavier but not more
   valuable) and keep a running maximum of value; for each left pair binary search the heaviest right pair with weight
   `≤ W − w`.
3. Combining three lists needs pairs from two of them anyway: the combine step costs `2^(n/3) · 2^(n/3)` or more, which
   is no better than two halves.

</details>

## References

- [USACO Guide · Meet in the Middle](https://usaco.guide/gold/meet-in-the-middle)
- [CSES Problem Set · Advanced Techniques](https://cses.fi/problemset/)
