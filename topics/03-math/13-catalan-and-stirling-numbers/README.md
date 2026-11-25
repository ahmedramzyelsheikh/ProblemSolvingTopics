# 03.13 · Catalan and Stirling numbers

> Some counting sequences appear again and again. **Catalan numbers** count balanced bracket sequences, binary trees,
> triangulations and non-crossing structures. **Stirling numbers of the second kind** count partitions of a set into
> blocks, **Stirling numbers of the first kind** count permutations by their number of cycles, and **Bell numbers**
> count all set partitions. Recognising the sequence turns a hard problem into a table lookup.

---

## 1. Catalan numbers

```
C₀ = 1,   Cₙ₊₁ = Σ_{i=0}^{n} Cᵢ · Cₙ₋ᵢ,   Cₙ = C(2n, n) / (n + 1) = C(2n, n) − C(2n, n + 1)
1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796, …
```

The recurrence splits a structure at its first "return to ground": a balanced sequence is `( A ) B` with `A` and `B`
balanced. The closed form comes from the **reflection principle**: every bad path (one that dips below the ground)
reflects after its first bad step to a path ending at height `−2`, and there are `C(2n, n + 1)` of those.

![catalan](images/catalan-mountains.svg)

| Objects counted by `Cₙ` | Size |
|---|---|
| balanced sequences of `n` bracket pairs, Dyck paths | `2n` steps |
| binary trees / binary search trees with `n` nodes | `n` nodes |
| full binary trees with `n` internal nodes (`n + 1` leaves) | `n` |
| triangulations of a convex polygon | `n + 2` vertices |
| non-crossing matchings of `2n` points on a circle | `2n` points |
| ways to parenthesise a product of `n + 1` factors | `n + 1` factors |
| monotone lattice paths below the diagonal | `n × n` grid |

The general ballot count — sequences with `a` opening and `b ≤ a` closing brackets whose prefixes never close too
many — is `C(a + b, b) − C(a + b, b − 1)`, again by reflection.

## 2. Stirling and Bell numbers

| Numbers | Counts | Recurrence |
|---|---|---|
| `S(n, k)` second kind | partitions of `n` labelled items into `k` non-empty **unlabelled** blocks | `S(n, k) = S(n−1, k−1) + k · S(n−1, k)` |
| `c(n, k)` first kind (unsigned) | permutations of `n` items with exactly `k` cycles | `c(n, k) = c(n−1, k−1) + (n − 1) · c(n−1, k)` |
| `B(n)` Bell | all partitions of `n` items | `B(n) = Σₖ S(n, k)` |

Reading the recurrences: element `n` either forms a block (cycle) of its own, or joins one of the `k` existing blocks
(or is inserted after one of the `n − 1` elements in an existing cycle).

![stirling](images/stirling-second-kind.svg)

Useful identities:

- surjections from `n` items onto `k` labelled boxes: `k! · S(n, k) = Σⱼ (−1)ʲ C(k, j) (k − j)ⁿ` (03.10);
- `xⁿ = Σₖ S(n, k) · x(x − 1)…(x − k + 1)` — converts powers into falling factorials, which is how `E[Xᵏ]` of a
  binomial variable is computed;
- `Σₖ c(n, k) = n!`.

```mermaid
flowchart TD
    A["counting structure"] --> B{"what is it?"}
    B -- "nested / non-crossing / never below zero" --> C["Catalan or ballot numbers"]
    B -- "split items into k groups (groups unlabelled)" --> D["S(n, k)"]
    B -- "groups labelled, all non-empty" --> E["k! · S(n, k)"]
    B -- "permutations by number of cycles" --> F["c(n, k)"]
    B -- "any number of groups" --> G["Bell B(n)"]
```

## 3. Complexity

| Quantity | Method | Cost |
|---|---|---|
| `C₀ … Cₙ` modulo a prime | binomial tables (03.12) | `O(n)` |
| `C₀ … Cₙ` exact or any modulus | the convolution recurrence | `O(n²)` |
| `S(n, k)` / `c(n, k)` table | the recurrences | `O(n²)` |
| one row `S(n, ·)` for large `n` | convolution of `(−1)ʲ/j!` and `jⁿ/j!` | `O(n log n)` with NTT (03.18) |

## 4. When to use

| Signal | Use |
|---|---|
| "balanced", "valid parentheses", "never goes below", "non-crossing" | Catalan / ballot numbers |
| "number of distinct BSTs / binary tree shapes" | Catalan |
| "split `n` people into `k` (non-empty, unnamed) teams" | `S(n, k)` |
| "permutations with exactly `k` cycles", "`k` visible from the left" | `c(n, k)` |
| brute force gives `1, 2, 5, 14, 42` or `1, 2, 5, 15, 52` | look the sequence up, then derive the recurrence |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| brackets with a fixed prefix or several bracket types | plain `Cₙ` is wrong | ballot formula with the remaining counts; multiply by `typesⁿ` for types |
| block sizes are restricted | `S(n, k)` counts all sizes | DP over items or exponential generating functions |
| groups are labelled and may be empty | not a partition | `kⁿ` |
| `n` up to `10⁶` for a whole row of `S(n, k)` | `O(n²)` table too slow | the explicit formula with NTT (03.18) |

## 6. Pitfalls

- `S(0, 0) = 1` but `S(n, 0) = 0` for `n > 0`; the same for `c`.
- Catalan via `C(2n, n) / (n + 1)` needs the inverse of `n + 1` modulo a prime, and a table of size `2n`.
- Labelled versus unlabelled blocks: multiply by `k!` when the teams have names.
- The signed Stirling numbers of the first kind alternate in sign; most counting problems want the unsigned ones.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`catalan_stirling.hpp`](../../../cpp/include/math/catalan_stirling.hpp) | [`catalan_stirling_test.cpp`](../../../cpp/tests/math/catalan_stirling_test.cpp) |
| C# | [`CatalanStirling.cs`](../../../csharp/src/Algorithms/Mathematics/CatalanStirling.cs) | [`CatalanStirlingTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/CatalanStirlingTests.cs) |
| Java | [`CatalanStirling.java`](../../../java/src/main/java/algorithms/mathematics/CatalanStirling.java) | [`CatalanStirlingTest.java`](../../../java/src/test/java/algorithms/mathematics/CatalanStirlingTest.java) |

Implemented: `catalan_numbers`, `stirling_second_kind`, `stirling_first_kind`, `bell_numbers` (all modulo a prime).
Tests count balanced bracket strings for every `n ≤ 10`, check the convolution recurrence up to 30, and enumerate all
set partitions and all permutations of up to 8 elements.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 96 · Unique Binary Search Trees](https://leetcode.com/problems/unique-binary-search-trees/) | Medium | Catalan by the convolution recurrence |
| [CSES 2064 · Bracket Sequences I](https://cses.fi/problemset/task/2064) | Mathematics | `C(n/2)` modulo a prime |
| [LeetCode 1866 · Number of Ways to Rearrange Sticks With K Sticks Visible](https://leetcode.com/problems/number-of-ways-to-rearrange-sticks-with-k-sticks-visible/) | Hard | unsigned Stirling numbers of the first kind |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 22 · Generate Parentheses](https://leetcode.com/problems/generate-parentheses/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | backtracking that lists all `Cₙ` sequences |
| [CSES 2187 · Bracket Sequences II](https://cses.fi/problemset/task/2187) | Mathematics | [03.12](../12-binomial-coefficients-and-lucas/README.md) | ballot formula after a fixed prefix |
| [LeetCode 894 · All Possible Full Binary Trees](https://leetcode.com/problems/all-possible-full-binary-trees/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | Catalan recursion that builds the trees |

## 9. Exercises

1. How many full binary trees have 4 internal nodes?
2. In how many ways can 5 people be split into 2 non-empty unnamed groups? Into teams "red" and "blue"?
3. How many permutations of 5 elements have exactly 2 cycles?
4. How many triangulations does a convex hexagon have?
5. Compute `B(4)` from the table and list the partitions of `{1, 2, 3, 4}` into 2 blocks.

<details>
<summary>Answers</summary>

1. `C₄ = 14`.
2. `S(5, 2) = 15`; named teams give `2! · 15 = 30 = 2⁵ − 2`.
3. `c(5, 2) = 50`.
4. A hexagon has `n + 2 = 6` vertices, so `C₄ = 14`.
5. `B(4) = 1 + 7 + 6 + 1 = 15`. The `S(4, 2) = 7` partitions: `1|234, 2|134, 3|124, 4|123, 12|34, 13|24, 14|23`.

</details>

## References

- [cp-algorithms · Catalan numbers](https://cp-algorithms.com/combinatorics/catalan-numbers.html)
- [cp-algorithms · Balanced bracket sequences](https://cp-algorithms.com/combinatorics/bracket_sequences.html)
- [Wikipedia · Stirling numbers of the second kind](https://en.wikipedia.org/wiki/Stirling_numbers_of_the_second_kind)
- [Wikipedia · Stirling numbers of the first kind](https://en.wikipedia.org/wiki/Stirling_numbers_of_the_first_kind)
