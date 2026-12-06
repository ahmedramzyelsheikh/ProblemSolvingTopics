# 14.07 · Constructive problems

> "Print any array / permutation / graph such that …, or say it is impossible." There is no single algorithm for
> constructive problems — they are about finding a **structure that obviously works** and a **condition that decides
> possibility**. The useful habits: solve tiny cases by hand, look for an invariant that every valid answer must
> satisfy, and build greedily so that the invariant is kept at every step.

---

## 1. The idea

**Find the necessary condition, then show it is sufficient by construction.** Most constructive problems have the
shape "answer exists ⇔ condition C", and the construction is the proof of `⇐`.

**Permutation with exactly `k` inversions.** Necessary: `0 ≤ k ≤ n(n − 1)/2`. Construction (greedy Lehmer code): the
first position can create at most `n − 1` inversions; take the largest remaining value while the remaining `k` allows
it; then place the value `k + 1` among the remaining `1 … m`, and the rest ascending.

**Degree sequences (Havel–Hakimi).** Necessary and sufficient: after removing the vertex with the largest degree `d`
and subtracting 1 from the `d` next-largest degrees, the rest must again be graphic. The construction connects exactly
those vertices — repeat until all degrees are 0 or it gets stuck.

![havel-hakimi](images/havel-hakimi.svg)

**No two equal neighbours.** Necessary: no value occurs more than `⌈n/2⌉` times. Sufficient by construction: sort the
values by frequency and fill positions `0, 2, 4, …`, then `1, 3, 5, …`.

| Pattern | Typical construction |
|---|---|
| a permutation with a given count (inversions, cycles, fixed points) | greedy from the end, or a few blocks |
| an array whose prefix sums / differences avoid something | alternate signs, sort, or interleave |
| a graph with given degrees / distances | Havel–Hakimi, a star, a path plus pendants |
| a string with given substrings or periods | repeat a block, then fix the boundary |
| "make all equal / sorted with operations" | find an invariant (parity, sum mod k), then a canonical sequence of moves |

```mermaid
flowchart TD
    A["solve n = 1, 2, 3, 4 by hand"] --> B["guess the condition for 'possible'"]
    B --> C["prove necessity: an invariant every answer has"]
    C --> D["build an answer greedily that keeps the invariant"]
    D --> E["verify the construction with a brute-force checker on small inputs"]
```

## 2. Complexity

| Construction | Time |
|---|---|
| permutation with `k` inversions | `O(n)` |
| Havel–Hakimi | `O(m log n)` with a heap |
| no equal neighbours | `O(n log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "print any …", "if there are several answers, print any" | constructive thinking |
| "or print −1 if impossible" | find the exact condition first |
| a parity / sum / count that never changes under the operations | invariant-based impossibility |
| constraints too large for search | the answer must follow a simple pattern |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the answer must be optimal (minimum operations) | any valid answer is not enough | greedy with a proof, DP, flows |
| small constraints (`n ≤ 10`) | a pattern hunt wastes time | backtracking (01.11) |
| the object must be counted, not built | constructions give one example | combinatorics (03.12) |

## 5. Pitfalls

- Constructing without checking: always write a brute-force checker for small `n` (the repo's tests do exactly this).
- Missing the edge cases `n = 1`, `k = 0`, `k = max`.
- Assuming "impossible" from failed attempts — prove it with an invariant.
- Printing an answer that is valid but violates an output format detail (1-based values, a separating space).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`constructive.hpp`](../../../cpp/include/advanced_techniques/constructive.hpp) | [`constructive_test.cpp`](../../../cpp/tests/advanced_techniques/constructive_test.cpp) |
| C# | [`Constructive.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/Constructive.cs) | [`ConstructiveTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/ConstructiveTests.cs) |
| Java | [`Constructive.java`](../../../java/src/main/java/algorithms/advancedtechniques/Constructive.java) | [`ConstructiveTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/ConstructiveTest.java) |

Implemented: `permutation_with_inversions`, `havel_hakimi` and `rearrange_no_adjacent_equal`. Tests check every `k` for
`n ≤ 8`, compare Havel–Hakimi's verdict with the Erdős–Gallai theorem on 2 000 random sequences and validate the
graphs (simple, exact degrees), and check rearrangements for validity and for impossibility exactly when a value is too
frequent.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 667 · Beautiful Arrangement II](https://leetcode.com/problems/beautiful-arrangement-ii/) | Medium | exactly `k` distinct differences: zig-zag, then ascending |
| [LeetCode 1253 · Reconstruct a 2-Row Binary Matrix](https://leetcode.com/problems/reconstruct-a-2-row-binary-matrix/) | Medium | columns with sum 2 first, then fill greedily |
| [LeetCode 932 · Beautiful Array](https://leetcode.com/problems/beautiful-array/) | Medium | odds then evens, recursively |
| [Codeforces 1352F · Binary String Reconstruction](https://codeforces.com/problemset/problem/1352/F) | 1500 | blocks of 0s, alternation, blocks of 1s |
| [Codeforces 1352G · Special Permutation](https://codeforces.com/problemset/problem/1352/G) | 1600 | odds descending, then `4 2`, then evens |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1091E · New Year and the Acquaintance Estimation](https://codeforces.com/problemset/problem/1091/E) | 2400 | [01.02](../../01-core-techniques/02-binary-search/README.md) | Erdős–Gallai, binary search the range of the missing degree |

## 8. Exercises

1. Build a permutation of 5 with exactly 7 inversions using the greedy Lehmer code.
2. Run Havel–Hakimi on `3, 3, 1, 1`. Why does it fail?
3. Why can a value occurring more than `⌈n/2⌉` times never be separated?
4. Design a permutation of `1 … n` with exactly `k` distinct absolute differences between neighbours (`1 ≤ k < n`).

<details>
<summary>Answers</summary>

1. Position 1 can give 4 (`k = 3` left): `5`; position 2 can give 3 (`k = 0` left): `4`; then `1, 2, 3`:
   `5 4 1 2 3` has `4 + 3 = 7` inversions.
2. Take a vertex of degree 3: it needs three neighbours `3, 1, 1` → `2, 0, 0`; the remaining vertex needs 2 neighbours
   but no other vertex has degree left. (Erdős–Gallai: `3 + 3 > 2 + min(1, 2) + min(1, 2) = 4`.)
3. Between any two of its copies there must be another value, so `c` copies need at least `c − 1` other elements:
   `c + (c − 1) ≤ n`, i.e. `c ≤ ⌈n/2⌉`.
4. Zig-zag `1, k + 1, 2, k, 3, …` uses differences `k, k − 1, …, 1`; then continue with `k + 2, k + 3, …, n` (difference 1).

</details>

## References

- [Wikipedia · Havel–Hakimi algorithm](https://en.wikipedia.org/wiki/Havel%E2%80%93Hakimi_algorithm)
- [Wikipedia · Erdős–Gallai theorem](https://en.wikipedia.org/wiki/Erd%C5%91s%E2%80%93Gallai_theorem)
