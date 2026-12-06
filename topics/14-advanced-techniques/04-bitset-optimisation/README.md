# 14.04 · Bitset optimisation

> A machine word holds 64 booleans, and one AND, OR, XOR or shift processes all 64 at once. Packing a boolean DP row or
> an adjacency row into words divides the work by 64: an `O(n²)` or `O(n · W)` algorithm that is too slow by a small
> factor often becomes fast enough unchanged. Typical uses: subset sums, reachability in DAGs, counting common
> neighbours (triangles), and Hamming distances.

---

## 1. The idea

A bitset of `N` bits is an array of `⌈N / 64⌉` 64-bit words. The operations that matter:

| Operation | Words touched | Use |
|---|---|---|
| `a |= b`, `a &= b`, `a ^= b` | `N / 64` | union of reachable sets, intersections |
| `a |= a << k` | `N / 64` | subset sum: add item of weight `k` to every reachable sum |
| `popcount(a & b)` | `N / 64` | common neighbours, matching bits, Hamming distance (`popcount(a ^ b)`) |
| set / test one bit | 1 | marking |

![subset sums](images/subset-sums.svg)

**Subset sums.** `dp[s]` = "sum `s` is reachable". Adding an item of weight `w` is `dp[s] |= dp[s − w]` for all `s` —
exactly `dp |= dp << w`. With `n` items and sums up to `W`: `O(n · W / 64)`.

**Reachability in a DAG.** In reverse topological order, `reach[v] = {v} ∪ ⋃ reach[child]`: `O(n · m / 64)` time and
`O(n² / 64)` memory.

**Triangles.** For every edge `(u, v)`, the triangles through it are `|N(u) ∩ N(v)| = popcount(adj[u] & adj[v])`; every
triangle is counted three times: `O(m · n / 64)`.

```mermaid
flowchart TD
    A["boolean DP / adjacency with n·W or n² cells"] --> B{"each step = OR / AND / shift of whole rows?"}
    B -- yes --> C["pack rows into 64-bit words"]
    C --> D["word operations + popcount"]
    D --> E["work / 64"]
    B -- no --> F["look for another optimisation"]
```

## 2. Complexity

| Problem | Plain | With bitsets |
|---|---|---|
| subset sums, `n` items, sums ≤ `W` | `O(n W)` | `O(n W / 64)` |
| DAG reachability counts | `O(n m)` | `O(n m / 64)` |
| triangle counting | `O(m n)` | `O(m n / 64)` |
| pairwise Hamming distances of `n` strings of length `k` | `O(n² k)` | `O(n² k / 64)` |

## 3. When to use

| Signal | Use |
|---|---|
| `n ≈ 5 · 10⁴` and an `O(n²)` boolean algorithm | bitsets (`≈ 4 · 10⁷` word operations) |
| "can we form sum `s`?" with many items | shifted ORs |
| "how many vertices can each vertex reach?" on a DAG | bitset DP |
| counting pairs of rows / columns sharing ones | AND + popcount |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| counts or maximums, not booleans | bitsets store one bit per cell | other optimisations (09.14–09.19) |
| the sum range is huge (`10⁹`) | the bitset is too big | meet in the middle (01.12), number theory |
| sparse data | most words are zero | sparse structures / adjacency lists |
| a better asymptotic algorithm exists | `/64` is a constant | use it |

## 5. Pitfalls

- Bits beyond the logical size after a left shift: mask the last word, or a later popcount counts garbage.
- Shifts by multiples of 64 and the carry between words (`>> (64 − k)` with `k = 0` is undefined in C++).
- `std::bitset` needs a compile-time size; use a fixed maximum or a dynamic bitset.
- Memory: `n` bitsets of `n` bits is `n² / 8` bytes — `5 · 10⁴` vertices take about 300 MB.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bitset_optimisation.hpp`](../../../cpp/include/advanced_techniques/bitset_optimisation.hpp) | [`bitset_optimisation_test.cpp`](../../../cpp/tests/advanced_techniques/bitset_optimisation_test.cpp) |
| C# | [`BitsetOptimisation.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/BitsetOptimisation.cs) | [`BitsetOptimisationTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/BitsetOptimisationTests.cs) |
| Java | [`BitsetOptimisation.java`](../../../java/src/main/java/algorithms/advancedtechniques/BitsetOptimisation.java) | [`BitsetOptimisationTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/BitsetOptimisationTest.java) |

Implemented: `DynamicBitset` (set, test, count, OR, AND-count, shift-left-OR across word boundaries), `subset_sums`,
`reachable_counts` (DAG) and `count_triangles`. Tests compare shifts with a boolean array for every shift amount,
subset sums with the plain DP, reachability with a per-vertex search, and triangles with all triples.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2136 · Hamming Distance](https://cses.fi/problemset/task/2136) | Advanced Techniques | `popcount(a ^ b)` over all pairs |
| [CSES 3360 · Corner Subgrid Check](https://cses.fi/problemset/task/3360) | Advanced Techniques | two rows sharing two columns |
| [CSES 2137 · Corner Subgrid Count](https://cses.fi/problemset/task/2137) | Advanced Techniques | `C(popcount(row_i & row_j), 2)` summed over row pairs |
| [CSES 2138 · Reachable Nodes](https://cses.fi/problemset/task/2138) | Advanced Techniques | DAG reachability with bitsets |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2143 · Reachability Queries](https://cses.fi/problemset/task/2143) | Advanced Techniques | [06.06](../../06-graph-algorithms/06-strongly-connected-components/README.md) | condense SCCs, then DAG bitsets |
| [Codeforces 1097F · Alex and a TV Show](https://codeforces.com/problemset/problem/1097/F) | 2500 | [03.11](../../03-math/11-mobius-function/README.md) | bitsets mod 2 over divisors, Möbius to answer |
| [Codeforces 1856E2 · PermuTree (hard version)](https://codeforces.com/problemset/problem/1856/E2) | 2700 | [09.11](../../09-dynamic-programming/11-tree-dp/README.md), [09.02](../../09-dynamic-programming/02-knapsack/README.md) | subset sums of child sizes with bitsets |

## 8. Exercises

1. Follow the diagram: which sums are reachable from `{3, 5, 9}` and which new ones does 9 add?
2. How many word operations does a subset sum with `n = 100` items and `W = 10⁶` need?
3. How do you compute the Hamming distance of two 1000-bit strings with bitsets?
4. Why must the bits above the logical size be cleared after `a |= a << k`?

<details>
<summary>Answers</summary>

1. `0, 3, 5, 8, 9, 12, 14, 17`; 9 adds `9, 12, 14, 17`.
2. About `100 · 10⁶ / 64 ≈ 1.6 · 10⁶` word operations.
3. `popcount(a ^ b)`: 16 XORs and 16 popcounts of 64-bit words.
4. They are not real sums; left in place, they would be counted by `count()` and shifted further in later steps.

</details>

## References

- [USACO Guide · (Optional) Bitsets](https://usaco.guide/plat/bitsets)
- [cppreference · std::bitset](https://en.cppreference.com/w/cpp/utility/bitset)
