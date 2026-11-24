# 01.02 · Binary search

> Binary search is not "find a value in a sorted array". It is: **find the boundary of a monotone predicate** in
> `O(log range)` evaluations. Searching in arrays, `lower_bound`, "minimum time such that …", "maximum `x` such that …",
> roots of equations — all the same algorithm once you name the predicate.

---

## 1. The idea

Take a predicate `P(x)` over an ordered range that is **monotone**:

```
x:     lo  …  …  …  …  …  …  hi
P(x):  F   F   F   F   T   T   T
                       ↑ first_true
```

Check the middle. If `P(mid)` is true, the boundary is at `mid` or to its left; otherwise it is to the right. Each
check halves the range, so `log₂(10¹⁸) ≈ 60` checks find the boundary in a range of size `10¹⁸`.

Every binary search question reduces to three decisions:

1. **What is the predicate?** It must be false…false, true…true (or the reverse).
2. **What is the search range?** It must contain the answer, or you must handle "no answer".
3. **Which boundary do you want?** The first true, or the last false (= the last true of the negated predicate).

## 2. Searching a sorted array

| Function | Returns | Predicate |
|---|---|---|
| `lower_bound(x)` | first index with `a[i] ≥ x` | `a[i] ≥ x` |
| `upper_bound(x)` | first index with `a[i] > x` | `a[i] > x` |
| count of `x` | `upper_bound(x) − lower_bound(x)` | — |
| count in `[l, r]` | `upper_bound(r) − lower_bound(l)` | — |
| last index with `a[i] ≤ x` | `upper_bound(x) − 1` | — |
| contains `x` | `lower_bound(x) < n && a[lower_bound(x)] == x` | — |

The half-open version keeps the answer inside `[lo, hi)` at all times and stops when the range is empty:

![lower bound trace](images/lower-bound-trace.svg)

Library equivalents:

| Language | lower bound | upper bound | Note |
|---|---|---|---|
| C++ | `std::lower_bound(v.begin(), v.end(), x)` | `std::upper_bound(...)` | returns an iterator; subtract `begin()` |
| C# | `Array.BinarySearch` / `List.BinarySearch` | — | returns **any** matching index, or `~insertionPoint` when absent — not the first match |
| Java | `Arrays.binarySearch` / `Collections.binarySearch` | — | same caveat: any match, or `-(insertionPoint) − 1` |

Because the C# and Java library calls do not guarantee the **first** occurrence, this repo implements `lower_bound` and
`upper_bound` explicitly in all three languages.

## 3. Binary search on the answer

Many optimisation problems ask for the **minimum** `x` such that something is achievable (or the maximum). If
"achievable with `x`" implies "achievable with `x + 1`", the predicate is monotone and you can search on `x` directly,
even though there is no array.

**Factory Machines** ([CSES 1620](https://cses.fi/problemset/task/1620)): machine `i` makes a product every `kᵢ`
seconds; what is the minimum time to make `t` products? In time `T` the machines make `made(T) = Σ ⌊T / kᵢ⌋` products,
which only grows with `T`. So the answer is `first_true(0, min(k) · t, made(T) ≥ t)`.

![answer space](images/answer-space.svg)

```mermaid
flowchart TD
    A[Optimisation question:<br/>min x such that ... / max x such that ...] --> B{Is feasibility monotone in x?}
    B -- no --> C[binary search does not apply:<br/>DP, greedy, ternary search if unimodal]
    B -- yes --> D["write check(x): can we do it with x?"]
    D --> E["bounds: lo = surely infeasible or smallest candidate,<br/>hi = surely feasible"]
    E --> F["first_true(lo, hi, check)"]
    F --> G["total: O(log(hi − lo) · cost of check)"]
```

Typical shapes:

| Question | Predicate |
|---|---|
| minimum time to finish `k` jobs | `jobs_done(T) ≥ k` |
| minimise the maximum of something (split array, ship packages) | "can we keep every part ≤ `M`?" |
| maximise the minimum of something (place cows far apart) | "can we keep every gap ≥ `D`?" |
| k-th smallest value in a huge implicit set (multiplication table) | `count(≤ x) ≥ k` |
| largest `x` with `x² ≤ n` (integer square root) | `x · x ≤ n` |

### Real-valued binary search (bisection)

For real answers, loop a fixed number of times instead of comparing `hi − lo` with an epsilon: 100 iterations shrink any
`double` interval to its precision limit, and a fixed count can never loop forever because of rounding.

## 4. Implementation details that prevent bugs

- **Inclusive form** used by `first_true(lo, hi, P)`: search `[lo, hi]`, remember the best `mid` where `P` held. It
  returns `hi + 1` when nothing is true, so "no answer" is explicit.
- **Midpoint**: `foundations::midpoint` from [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md)
  — no overflow even for `lo = −2⁶³`.
- **Termination**: every iteration either moves `lo` past `mid` or `hi` before `mid`, so the range strictly shrinks.
  The implementation also stops when `mid == lo` and `P(mid)` holds, so `mid − 1` is never computed below `−2⁶³`.
- **Overflow inside the predicate**: `x * x <= n` with `x` up to `10¹⁸` overflows — bound the range
  (`isqrt` searches `[0, 3 037 000 499]`), or stop accumulating early (`factory_machines` stops summing at `t`).

## 5. When to use

| Signal | Technique |
|---|---|
| sorted data + "how many / where / exists" | `lower_bound`, `upper_bound` |
| "minimum … such that", "maximum … such that" with a cheap feasibility check | binary search on the answer |
| `n` small but the answer range is huge (`10⁹`, `10¹⁸`) | binary search on the answer |
| monotone function, find where it crosses a value | bisection |
| minimise the maximum / maximise the minimum | binary search on the threshold + greedy check |
| k-th element of a sorted structure you cannot build | binary search on the value with a counting function |

## 6. When not to (and what to do instead)

| Situation | Why not | Instead |
|---|---|---|
| the predicate is not monotone (F T F T) | halving discards answers | rethink the predicate, DP, or a full scan |
| the function first decreases then increases and you want its minimum | the predicate "f(x) small" is not monotone | [ternary search](../03-ternary-search/README.md) or binary search on the slope |
| unsorted data and a single query | sorting costs `O(n log n)` for an `O(n)` question | linear scan |
| many insertions and deletions between searches | re-sorting is too slow | balanced BST: `std::set`, `SortedSet`, `TreeSet` |
| exact lookups only | `O(log n)` | hash set / hash map, `O(1)` average |
| floating-point answers with an epsilon loop `while (hi − lo > 1e-9)` | may never terminate when values are huge | fixed iteration count |

## 7. Pitfalls

- Infinite loops in the inclusive/exclusive mix: `lo = mid` together with `mid = (lo + hi) / 2` never moves when
  `hi = lo + 1`. Use one template consistently.
- The search range does not contain the answer: e.g. `hi = n` instead of `hi = n · max(k)`.
- An answer of `hi + 1` ("no feasible value") used as if it were a valid index.
- `int` overflow of `mid` or inside the check.
- Using C#/Java `BinarySearch` on arrays with duplicates and expecting the first occurrence.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`binary_search.hpp`](../../../cpp/include/core_techniques/binary_search.hpp) | [`binary_search_test.cpp`](../../../cpp/tests/core_techniques/binary_search_test.cpp) |
| C# | [`BinarySearch.cs`](../../../csharp/src/Algorithms/CoreTechniques/BinarySearch.cs) | [`BinarySearchTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/BinarySearchTests.cs) |
| Java | [`BinarySearch.java`](../../../java/src/main/java/algorithms/coretechniques/BinarySearch.java) | [`BinarySearchTest.java`](../../../java/src/test/java/algorithms/coretechniques/BinarySearchTest.java) |

Implemented: `lower_bound`, `upper_bound`, `first_true`, `last_true`, `bisect` (real), `isqrt`, `factory_machines`.
Tests compare against linear scans / `std::lower_bound`, search the full signed 64-bit range, check `isqrt(2⁶³ − 1)`,
and check `factory_machines` against a brute-force simulation.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 704 · Binary Search](https://leetcode.com/problems/binary-search/) | Easy | the basic template |
| [LeetCode 35 · Search Insert Position](https://leetcode.com/problems/search-insert-position/) | Easy | lower bound |
| [LeetCode 34 · Find First and Last Position of Element in Sorted Array](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) | Medium | lower and upper bound |
| [LeetCode 69 · Sqrt(x)](https://leetcode.com/problems/sqrtx/) | Easy | last true, overflow in the predicate |
| [LeetCode 33 · Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | Medium | decide which half is sorted |
| [LeetCode 153 · Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) | Medium | predicate `a[i] ≤ a[n−1]` |
| [LeetCode 875 · Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) | Medium | binary search on the answer |
| [LeetCode 1011 · Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) | Medium | minimise the maximum |
| [CSES 1620 · Factory Machines](https://cses.fi/problemset/task/1620) | Sorting and Searching | binary search on time |
| [CSES 1085 · Array Division](https://cses.fi/problemset/task/1085) | Sorting and Searching | minimise the largest segment sum |
| [Codeforces 1613C · Poisoned Dagger](https://codeforces.com/problemset/problem/1613/C) | 1200 | binary search on `k`, 64-bit |
| [Codeforces 165B · Burning Midnight Oil](https://codeforces.com/problemset/problem/165/B) | 1500 | binary search on the first value |
| [Codeforces 670D2 · Magic Powder - 2](https://codeforces.com/problemset/problem/670/D2) | 1500 | binary search on the number of cookies |
| [Codeforces 780B · The Meeting Place Cannot Be Changed](https://codeforces.com/problemset/problem/780/B) | 1600 | bisection on real time |
| [LeetCode 4 · Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | Hard | binary search on a partition |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2300 · Successful Pairs of Spells and Potions](https://leetcode.com/problems/successful-pairs-of-spells-and-potions/) | Medium | [01.01](../01-sorting/README.md) | sort once, binary search per query |
| [Codeforces 1166C · A Tale of Two Lands](https://codeforces.com/problemset/problem/1166/C) | 1500 | [01.01](../01-sorting/README.md) | sort absolute values, count with upper bound |
| [Codeforces 2051D · Counting Pairs](https://codeforces.com/problemset/problem/2051/D) | 1200 | [01.01](../01-sorting/README.md) | sort, count partners in a value range |
| [Codeforces 1201C · Maximum Median](https://codeforces.com/problemset/problem/1201/C) | 1400 | [01.01](../01-sorting/README.md) | sort, binary search on the median value |

## 10. Exercises

1. Write `last_true` using only `first_true`.
2. Given a sorted array and `q` queries `(l, r)`, count elements in `[l, r]` in `O(log n)` per query.
3. "Aggressive cows": place `c` cows in `n` stalls (positions given) to maximise the minimum distance. Write the check
   function and its complexity.
4. Find the k-th smallest number in an `n × n` multiplication table, `n ≤ 10⁵`.
5. Why does bisection with 100 iterations give full `double` precision on `[−10⁹, 10⁹]`?

<details>
<summary>Answers</summary>

1. `last_true(lo, hi, P) = first_true(lo, hi, not P) − 1` when `P` is true…true, false…false.
2. `upper_bound(r) − lower_bound(l)`.
3. Sort positions; greedily place a cow in the first stall, then in the first stall at distance `≥ D` from the last cow;
   feasible if at least `c` cows fit. `O(n)` per check, `O(n log n + n log(range))` in total.
4. Binary search on the value `x`: `count(x) = Σ min(n, ⌊x / i⌋)` for `i = 1..n` is monotone; find the first `x` with
   `count(x) ≥ k`. `O(n log n²)`.
5. The interval length is `2 · 10⁹ / 2¹⁰⁰ ≈ 1.6 · 10⁻²¹`, far below the spacing of doubles near any value in that range,
   so the loop has converged long before it ends.

</details>

## References

- [cp-algorithms · Binary search](https://cp-algorithms.com/num_methods/binary_search.html)
- [USACO Guide · Binary Search](https://usaco.guide/silver/binary-search)
- [Codeforces EDU · ITMO Academy pilot course (binary search section)](https://codeforces.com/edu/courses)
