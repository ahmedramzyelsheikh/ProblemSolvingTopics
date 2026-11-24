# 00.01 · Complexity analysis

> Before writing a single line, read the constraints and decide **how fast** the solution has to be. This topic shows how
> to count the work of an algorithm, how to turn input limits into a target complexity, and where Big-O stops telling
> the truth.

---

## 1. The idea

An online judge gives you roughly **1–2 seconds**. A modern CPU executes about **10⁸ – 10⁹ simple operations per
second** in C++ (Java and C# are usually 1.5–3× slower because of JIT warm-up, bounds checks and allocation). Complexity
analysis answers one question: *how does the number of operations grow when the input grows?* If the growth is too
steep for the given `n`, no amount of micro-optimisation will save the solution.

| Notation | Meaning | Read it as |
|---|---|---|
| `O(f(n))` | upper bound — grows **at most** like `f` | "no worse than" |
| `Ω(f(n))` | lower bound — grows **at least** like `f` | "no better than" |
| `Θ(f(n))` | tight bound — both at once | "exactly like" |
| amortised `O(f)` | average per operation over a whole **sequence** of operations | "cheap on average, even if one call is expensive" |

In contests and interviews "complexity" almost always means the **worst-case Big-O** of time and of memory.

![growth rates](images/growth-rates.svg)

## 2. Counting rules

| Code shape | Cost | Why |
|---|---|---|
| a fixed number of statements | `O(1)` | does not depend on `n` |
| one loop over `n` | `O(n)` | body runs `n` times |
| two nested loops over `n` | `O(n²)` | `n · n` |
| loop `j = i+1 .. n` inside `i = 0 .. n` | `O(n²)` | `n(n−1)/2`, constants are dropped |
| two loops one **after** the other | `O(n + m)` | costs add, they do not multiply |
| `while (n > 1) n /= 2` | `O(log n)` | the value halves each step |
| `for (i = 1; i * i <= n; i++)` | `O(√n)` | stops at `√n` |
| `for i in 1..n: for (j = i; j <= n; j += i)` | `O(n log n)` | `n/1 + n/2 + … + n/n` = harmonic series |
| recursion with branching factor `b`, depth `d` | `O(bᵈ)` | the recursion tree has `bᵈ` leaves |
| sort | `O(n log n)` | comparison sort lower bound |
| hash map insert / find | `O(1)` average, `O(n)` worst | collisions, see the anti-hash note below |
| balanced BST / `set` / `map` / `TreeMap` / `SortedSet` | `O(log n)` | tree height |

### Recurrences and the master theorem

For `T(n) = a·T(n/b) + O(nᵈ)`:

| Case | Result | Example |
|---|---|---|
| `d > log_b a` | `O(nᵈ)` | `T(n) = T(n/2) + O(n)` → `O(n)` |
| `d = log_b a` | `O(nᵈ log n)` | merge sort `T(n) = 2T(n/2) + O(n)` → `O(n log n)` |
| `d < log_b a` | `O(n^(log_b a))` | `T(n) = 3T(n/2) + O(n)` (Karatsuba) → `O(n^1.585)` |

Recurrences that do not shrink the input by a factor are usually exponential: `T(n) = 2T(n−1) + O(1)` → `O(2ⁿ)`
(naive Fibonacci, subsets), `T(n) = n·T(n−1)` → `O(n!)` (permutations).

![divide and conquer levels](images/divide-and-conquer-levels.svg)

## 3. From constraints to the target complexity

This table is the most useful thing in this topic. Read `n` in the statement, find the row, and you know which family
of algorithms the author had in mind.

| Largest `n` | Target complexity | Typical techniques |
|---|---|---|
| `n ≤ 10–11` | `O(n!)`, `O(n! · n)` | all permutations, brute force |
| `n ≤ 20–25` | `O(2ⁿ · n)` | subsets, bitmask DP, meet in the middle for `n ≤ 40` |
| `n ≤ 100` | `O(n⁴)` | 4 nested loops, some interval DP |
| `n ≤ 500` | `O(n³)` | Floyd–Warshall, interval DP, matrix multiplication |
| `n ≤ 5 000` | `O(n²)` | 2D DP (LCS, knapsack on small capacity), all pairs |
| `n ≤ 10⁵ – 10⁶` | `O(n log n)` or `O(n)` | sorting, binary search, heaps, segment tree, two pointers, prefix sums |
| `n ≤ 10⁷ – 10⁸` | `O(n)` with a small constant | sieve, linear scan, no `log` factor |
| `n ≤ 10¹⁸` | `O(log n)`, `O(√n)`, `O(1)` | binary search on the answer, fast exponentiation, math formula |

```mermaid
flowchart TD
    A[Read the statement] --> B[Find the largest n, the number of queries q, the time limit]
    B --> C{"n · q small enough<br/>for brute force?"}
    C -- yes --> D[Write the brute force first, it is also your stress-test oracle]
    C -- no --> E[Pick the row of the constraints table]
    E --> F[List techniques with that complexity]
    F --> G{Does one of them fit<br/>the structure of the problem?}
    G -- yes --> H[Estimate operations: plug n into the formula]
    G -- no --> I[Look for a hidden property: sortedness, monotonicity, small values, graph shape]
    I --> F
    H --> J{"≤ ~10⁸ simple ops?"}
    J -- yes --> K[Implement]
    J -- no --> L[Reduce a factor: precompute, prefix sums, better data structure]
    L --> H
```

Also check **memory**: 256 MB ≈ 6.4 · 10⁷ `int` or 3.2 · 10⁷ `long`. A `5000 × 5000` table of `long` is
200 MB — too big for most limits, while the same table of `int` (100 MB) fits.

## 4. Case study: one problem, four complexities

**Maximum subarray sum** — given an array, find the largest sum of a non-empty contiguous subarray
([CSES 1643](https://cses.fi/problemset/task/1643), [LeetCode 53](https://leetcode.com/problems/maximum-subarray/)).

| Version | Idea | Complexity | `n = 10⁵` |
|---|---|---|---|
| cubic | try every `(l, r)`, sum it with a third loop | `O(n³)` | 10¹⁵ ops — never finishes |
| quadratic | fix `l`, extend `r` and keep a running sum | `O(n²)` | 10¹⁰ ops — too slow |
| divide & conquer | best of: left half, right half, best suffix of left + best prefix of right | `O(n log n)` | ~1.7 · 10⁶ ops |
| Kadane | best subarray **ending at `i`** is either `a[i]` alone or the best ending at `i−1` plus `a[i]` | `O(n)` | 10⁵ ops |

Each improvement removes **repeated work**: the quadratic version reuses the sum of `[l, r−1]`; Kadane reuses the
best answer that ends one position earlier. Spotting "I am recomputing something I already know" is the most common
way to drop a factor of `n`.

![kadane trace](images/kadane-trace.svg)

Kadane's rule in one line: `cur = max(a[i], cur + a[i])`. If the running sum is negative it can only hurt whatever
comes next, so restart at `a[i]`.

## 5. When to rely on Big-O

- Always: estimate before you code. A solution whose complexity does not fit the table will get *Time Limit Exceeded*
  regardless of language or tricks.
- Comparing approaches whose complexities differ by a factor of `n`, `log n` matters only when `n` is large.
- Explaining your solution in an interview: state time **and** space, and justify the dominant term.

## 6. When Big-O is not enough (and what to do instead)

| Situation | Why Big-O misleads | Do this instead |
|---|---|---|
| both options have the same Big-O | constants decide: `std::map` vs sorted vector + binary search, `unordered_map` vs array indexing | prefer arrays and contiguous memory; measure |
| `n` is tiny (≤ 50) | an `O(n²)` insertion sort beats `O(n log n)` merge sort | simplest correct code wins |
| hidden costs | `s = s + c` in a loop is `O(n²)` in Java/C#/C++; copying a `vector` passed by value; `list.Contains` inside a loop | use `StringBuilder`, pass by reference, use a hash set |
| hash tables in adversarial judges | Codeforces hacks craft inputs that make `unordered_map` / `HashMap` degrade to `O(n)` per operation | custom hash with a random seed, or a sorted container |
| deep recursion | `O(n)` time but `O(n)` **stack** — `n = 10⁶` overflows the stack in Java/C# and often in C++ | convert to an explicit stack or iteration |
| amortised structures in real-time systems | one `push_back` can cost `O(n)` when the array grows | reserve capacity, or use a structure with worst-case bounds |
| average case vs worst case | quicksort with a fixed pivot is `O(n²)` on sorted input | randomised pivot, or `std::sort` / introsort |

## 7. Pitfalls

- `for (int i = 0; i < v.size() - 1; i++)` — `size()` is unsigned; for an empty vector `size() - 1` is huge.
- Using `endl` in C++ or unbuffered `Console.WriteLine` / `System.out.println` in loops: the I/O dominates the run time
  (see [fast I/O](../03-fast-io-and-contest-templates/README.md)).
- Counting only the outer loop: a `while` inside a `for` may run `O(n)` **in total** (two pointers) or `O(n)` **each
  time** — check what moves.
- Forgetting the number of test cases `t`: "sum of `n` over all tests ≤ 2 · 10⁵" is very different from
  "`t ≤ 10⁴` and `n ≤ 2 · 10⁵` each".

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`max_subarray.hpp`](../../../cpp/include/foundations/max_subarray.hpp) | [`max_subarray_test.cpp`](../../../cpp/tests/foundations/max_subarray_test.cpp) |
| C# | [`MaxSubarray.cs`](../../../csharp/src/Algorithms/Foundations/MaxSubarray.cs) | [`MaxSubarrayTests.cs`](../../../csharp/tests/Algorithms.Tests/Foundations/MaxSubarrayTests.cs) |
| Java | [`MaxSubarray.java`](../../../java/src/main/java/algorithms/foundations/MaxSubarray.java) | [`MaxSubarrayTest.java`](../../../java/src/test/java/algorithms/foundations/MaxSubarrayTest.java) |

All four versions are implemented in every language; the tests check them against each other on 500 random arrays and
check that the range returned by `kadane_range` really sums to the answer.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 268 · Missing Number](https://leetcode.com/problems/missing-number/) | Easy | `O(n)` with the sum formula instead of searching |
| [LeetCode 121 · Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Easy | `O(n²)` pairs → one pass with the running minimum |
| [CSES 1069 · Repetitions](https://cses.fi/problemset/task/1069) | Introductory Problems | one linear scan |
| [LeetCode 53 · Maximum Subarray](https://leetcode.com/problems/maximum-subarray/) | Medium | Kadane's algorithm |
| [LeetCode 918 · Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/) | Medium | Kadane on the complement |
| [LeetCode 1186 · Maximum Subarray Sum with One Deletion](https://leetcode.com/problems/maximum-subarray-sum-with-one-deletion/) | Medium | Kadane with two running states |

### Mix (with earlier topics)

First topic — there is nothing earlier to mix with.

## 10. Exercises

1. What is the complexity of this loop? `for (i = 1; i <= n; i *= 2) for (j = 0; j < i; j++) work();`
2. `n ≤ 2 · 10⁵` and `q ≤ 2 · 10⁵` range-sum queries. Why is `O(n · q)` too slow, and what complexity is the target?
3. Solve `T(n) = 2T(n/2) + O(1)` and `T(n) = T(n/2) + O(1)`.
4. Extend Kadane to return the **shortest** subarray among those with the maximum sum.
5. Maximum **circular** subarray sum ([LeetCode 918](https://leetcode.com/problems/maximum-sum-circular-subarray/)).

<details>
<summary>Answers</summary>

1. `1 + 2 + 4 + … + n < 2n` → `O(n)`, not `O(n log n)`.
2. `4 · 10¹⁰` operations. Target is `O(n + q)` with prefix sums (or `O((n + q) log n)` with a Fenwick tree if values change).
3. `O(n)` (case `d < log_b a` with `a = 2, b = 2, d = 0`) and `O(log n)` (binary search).
4. Restart when `cur ≤ 0` instead of `cur < 0`, and update the best range only on a strictly larger sum or an equal sum with a shorter length.
5. Answer = `max(kadane(a), total − minSubarray(a))`, except when every element is negative — then it is `kadane(a)`.

</details>

## References

- [USACO Guide · Time Complexity](https://usaco.guide/bronze/time-comp)
- [cp-algorithms](https://cp-algorithms.com/)
- CLRS, *Introduction to Algorithms*, chapters 2–4 (growth of functions, divide and conquer, master theorem)
