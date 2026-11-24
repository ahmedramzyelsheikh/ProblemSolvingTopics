# 01.04 · Two pointers

> Two indices that only move forward replace a nested loop. If every step provably discards something that can never
> be part of an answer, the total work is `O(n)` instead of `O(n²)`. This topic covers the two shapes of the technique —
> pointers from opposite ends and pointers moving in the same direction — with the invariants that make them correct.

---

## 1. The idea

A brute force over pairs `(i, j)` looks at `n²/2` pairs. Two pointers looks at a **path** through that table of pairs:
each step moves one pointer by one, so there are at most `2n` steps. It is correct only when you can prove that the
pairs you skip cannot be answers. That proof always comes from **monotonicity**: sortedness, or positive values, or a
window property that only gets worse as the window grows.

| Shape | Pointers | Typical requirement | Examples |
|---|---|---|---|
| **opposite ends** | `i = 0`, `j = n − 1`, move towards each other | array sorted | pair with sum, count pairs with sum ≤ X, 3-sum, container with most water, palindrome check |
| **same direction** | `left ≤ right`, both move right | window property monotone (positive values, "at most k distinct") | subarray with given sum, longest/shortest window (next topic) |
| **fast / slow** | `fast` reads, `slow` writes | — | remove duplicates in place, partition, linked-list cycle (phase 2) |
| **two arrays** | one pointer per sorted array | both sorted | merge, intersection, matching (Apartments) |

## 2. Opposite ends

On a sorted array, look at `a[i] + a[j]`:

- too small → `a[i]` paired with **any** element ≤ `a[j]` is also too small, so `a[i]` is useless: `i++`;
- too big → `a[j]` paired with any element ≥ `a[i]` is too big, so `a[j]` is useless: `j--`.

![pair sum trace](images/pair-sum-trace.svg)

The same reasoning counts pairs: if `a[i] + a[j] ≤ X`, then `a[i]` pairs with **every** index in `(i, j]`, so add
`j − i` at once and move `i`.

**3-sum** fixes the first element and runs the pair search on the rest: `O(n²)` instead of `O(n³)`. Skipping equal
neighbours after a hit keeps every triplet unique without a hash set.

## 3. Same direction

With **positive** values, extending a window increases its sum and shrinking decreases it. So for each `right`, the
valid `left` positions only move to the right as `right` grows. Each pointer moves at most `n` times in total — `O(n)`
amortised even though there is a `while` inside the `for`.

![subarray sum window](images/subarray-sum-window.svg)

```mermaid
flowchart TD
    A["for right in 0..n−1"] --> B["add a[right] to the window"]
    B --> C{"window invalid?<br/>(sum > target)"}
    C -- yes --> D["remove a[left], left++"]
    D --> C
    C -- no --> E["window [left, right] is the best/only<br/>valid window ending at right → use it"]
    E --> A
```

With negative numbers the monotonicity breaks (adding an element can decrease the sum), and two pointers gives wrong
answers. Use prefix sums with a hash map instead ([01.06](../06-prefix-sums-and-difference-arrays/README.md)).

## 4. Complexity

| Problem | Brute force | Two pointers |
|---|---|---|
| pair with sum (sorted) | `O(n²)` | `O(n)` |
| count pairs with sum ≤ X | `O(n²)` | `O(n log n)` sort + `O(n)` |
| 3-sum | `O(n³)` | `O(n²)` |
| count subarrays with sum X, positive values | `O(n²)` | `O(n)` |
| remove duplicates in a sorted array | `O(n)` extra memory | `O(1)` extra memory |

## 5. When to use

| Signal | Shape |
|---|---|
| sorted input (or you may sort) and a condition on pairs `a[i] ⊕ a[j]` | opposite ends |
| "subarray / substring" + all values positive (or a property that only gets worse when the window grows) | same direction |
| "in place", "O(1) extra memory" for filtering an array | fast / slow |
| two sorted lists that must be matched or merged | one pointer per list |
| `n ≤ 2 · 10⁵` and the brute force is a double loop over pairs | try to find the monotone argument |

## 6. When not to (and what to do instead)

| Situation | Why two pointers fails | Instead |
|---|---|---|
| subarray sums with negative numbers | the sum is not monotone in the window size | prefix sums + hash map (`O(n)`) |
| pairs in an **unsorted** array where you must return original indices | sorting loses indices | hash map of value → index (`O(n)`), or sort `(value, index)` pairs |
| the condition depends on elements in the middle, not just the ends | skipping is not justified | sliding window with a data structure, or DP |
| counting pairs with `|a[i] − a[j]| = k` with duplicates | easy to double count | sort + two pointers with care, or a hash map of counts |
| many queries with different targets | `O(n)` per query | precompute (e.g. all pair sums) or a different structure |

## 7. Pitfalls

- Forgetting to sort before the opposite-ends technique.
- `j = n − 1` with `n = 0` and unsigned indices (C++) → huge value. Handle `n < 2` first.
- Off-by-one when counting: with `a[i] + a[j] ≤ X`, the number of partners of `i` is `j − i`, not `j − i + 1`.
- Duplicates in 3-sum: skip equal values for **all three** positions.
- Same-direction loops that never move `left` past `right` and count an empty window as a valid subarray (target `0`).

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`two_pointers.hpp`](../../../cpp/include/core_techniques/two_pointers.hpp) | [`two_pointers_test.cpp`](../../../cpp/tests/core_techniques/two_pointers_test.cpp) |
| C# | [`TwoPointers.cs`](../../../csharp/src/Algorithms/CoreTechniques/TwoPointers.cs) | [`TwoPointersTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/TwoPointersTests.cs) |
| Java | [`TwoPointers.java`](../../../java/src/main/java/algorithms/coretechniques/TwoPointers.java) | [`TwoPointersTest.java`](../../../java/src/test/java/algorithms/coretechniques/TwoPointersTest.java) |

Implemented: `pair_with_sum`, `count_pairs_with_sum_at_most`, `count_subarrays_with_sum_positive`, `three_sum` (unique
triplets for any target), `dedupe_sorted`. Every function is compared with an `O(n²)` / `O(n³)` brute force on
hundreds of random arrays.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 167 · Two Sum II - Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) | Medium | opposite ends |
| [LeetCode 26 · Remove Duplicates from Sorted Array](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | Easy | fast / slow |
| [LeetCode 283 · Move Zeroes](https://leetcode.com/problems/move-zeroes/) | Easy | fast / slow, stable |
| [LeetCode 977 · Squares of a Sorted Array](https://leetcode.com/problems/squares-of-a-sorted-array/) | Easy | opposite ends, fill from the back |
| [LeetCode 88 · Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/) | Easy | two arrays, fill from the back |
| [LeetCode 11 · Container With Most Water](https://leetcode.com/problems/container-with-most-water/) | Medium | move the shorter side |
| [LeetCode 42 · Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/) | Hard | opposite ends with running maxima |
| [CSES 1660 · Subarray Sums I](https://cses.fi/problemset/task/1660) | Sorting and Searching | same direction, positive values |
| [Codeforces 1692E · Binary Deque](https://codeforces.com/problemset/problem/1692/E) | 1200 | longest window with a given sum |
| [Codeforces 1776H · Beppa and SwerChat](https://codeforces.com/problemset/problem/1776/H) | 1300 | match two orders from the back |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1640 · Sum of Two Values](https://cses.fi/problemset/task/1640) | Sorting and Searching | [01.01](../01-sorting/README.md) | sort `(value, index)`, opposite ends |
| [CSES 1641 · Sum of Three Values](https://cses.fi/problemset/task/1641) | Sorting and Searching | [01.01](../01-sorting/README.md) | fix one, two pointers on the rest |
| [CSES 1084 · Apartments](https://cses.fi/problemset/task/1084) | Sorting and Searching | [01.01](../01-sorting/README.md) | sort both lists, match greedily by pointers |
| [LeetCode 15 · 3Sum](https://leetcode.com/problems/3sum/) | Medium | [01.01](../01-sorting/README.md) | unique triplets |
| [LeetCode 16 · 3Sum Closest](https://leetcode.com/problems/3sum-closest/) | Medium | [01.01](../01-sorting/README.md) | track the closest sum |
| [LeetCode 18 · 4Sum](https://leetcode.com/problems/4sum/) | Medium | [01.01](../01-sorting/README.md) | two fixed, two pointers |
| [Codeforces 1133C · Balanced Team](https://codeforces.com/problemset/problem/1133/C) | 1200 | [01.01](../01-sorting/README.md) | sort, longest window with `max − min ≤ 5` |
| [Codeforces 580B · Kefa and Company](https://codeforces.com/problemset/problem/580/B) | 1500 | [01.01](../01-sorting/README.md) | sort, window with a running sum |

## 10. Exercises

1. Prove that in "container with most water" moving the taller side can never improve the answer.
2. Count pairs `i < j` with `L ≤ a[i] + a[j] ≤ R` in `O(n log n)`.
3. Given two sorted arrays, find the pair `(x, y)` with `|x − y|` minimal.
4. 4-sum with unique quadruplets in `O(n³)`.
5. Why does `count_subarrays_with_sum_positive` need the `left ≤ right` check when `target = 0`?

<details>
<summary>Answers</summary>

1. The area is `min(h[i], h[j]) · (j − i)`. Moving the taller side keeps the minimum ≤ the shorter height while the
   width shrinks, so the area cannot grow; only moving the shorter side can.
2. `count(≤ R) − count(≤ L − 1)` with `count_pairs_with_sum_at_most`.
3. Merge-like walk: advance the pointer at the smaller value, track the minimum difference — `O(n + m)`.
4. Fix `i < j` with duplicate skipping, then the 2-sum on the rest.
5. With positive values the window shrinks to empty (`left = right + 1`, sum `0`), which would match `target = 0`
   although an empty window is not a subarray.

</details>

## References

- [USACO Guide · Two Pointers](https://usaco.guide/silver/two-pointers)
- [Codeforces EDU · ITMO Academy pilot course (two pointers section)](https://codeforces.com/edu/courses)
