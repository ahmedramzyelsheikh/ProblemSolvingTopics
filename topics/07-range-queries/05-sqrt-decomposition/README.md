# 07.05 · Sqrt decomposition

> Split the array into blocks of about `√n` elements and keep a summary per block. A range is then at most two partial
> blocks (handled element by element) plus whole blocks (handled by their summary), so every operation costs
> `O(√n)`. It is slower than a segment tree, but it handles operations that do not merge nicely — and the same idea
> splits queries, values or time into heavy and light parts.

---

## 1. The idea

![blocks](images/blocks.svg)

For each block keep what the queries need (sum, minimum, a sorted copy, a frequency table…) and a lazy tag for whole-block
updates:

| Operation | Partial blocks | Whole blocks |
|---|---|---|
| range add | update elements, rebuild the block summary | add to the block's tag |
| range sum / min | read elements (+ tag) | read the summary (+ tag) |
| count elements `< x` | scan elements | binary search the block's sorted copy (01.02) |
| complex per-element rules ("jump" structures, CF 13E) | recompute the block from its right end | jump block by block |

**Choosing the block size.** If partial work costs `B` and whole-block work costs `n / B`, `B = √n` balances them; when
one side has a log factor (binary search inside blocks), `B = √(n log n)` is better. Measure if in doubt.

**Other square-root ideas.**

- **Sqrt on queries:** buffer `√q` updates, answer queries against the last rebuild plus the buffer, rebuild every
  `√q` updates.
- **Sqrt on values / heavy–light split:** treat values (or vertices) with frequency `> √n` separately from the light
  ones.
- **Mo's algorithm** (next batch) is sqrt decomposition of the query order.

```mermaid
flowchart TD
    A["operation on [l, r)"] --> B["left partial block: element by element"]
    A --> C["whole blocks: summary or tag"]
    A --> D["right partial block: element by element"]
    B --> E["rebuild touched block summaries"]
    D --> E
```

## 2. Complexity

| Operation | Time |
|---|---|
| build | `O(n)` |
| range update / query with `B = √n` | `O(√n)` |
| with sorted blocks (count `< x`) | `O(√n log n)` |

`n = q = 2 · 10⁵` → about `2 · 10⁵ · 450 ≈ 9 · 10⁷` simple steps.

## 3. When to use

| Signal | Use |
|---|---|
| the operation does not decompose into mergeable node summaries | blocks |
| "count elements ≥ x in a range" with point updates | sorted blocks |
| teleport / jump arrays with updates (Holes) | per-block "exit position and jump count" |
| many queries on residues `i mod k` | small `k`: precompute; large `k`: brute force |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| sums or min with range updates | `O(√n)` is slow vs `O(log n)` | lazy segment tree (07.04) |
| static data | updates absent | prefix sums, sparse table |
| `n = 10⁶` and `q = 10⁶` | `10⁹` operations | a logarithmic structure |

## 5. Pitfalls

- The last block is shorter — use `min(n, begin + B)`.
- Forgetting the block tag when reading single elements of a partial block.
- Rebuilding after every single element change (makes updates `O(B²)`); rebuild each touched block once.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sqrt_decomposition.hpp`](../../../cpp/include/range_queries/sqrt_decomposition.hpp) | [`sqrt_decomposition_test.cpp`](../../../cpp/tests/range_queries/sqrt_decomposition_test.cpp) |
| C# | [`SqrtDecomposition.cs`](../../../csharp/src/Algorithms/RangeQueries/SqrtDecomposition.cs) | [`SqrtDecompositionTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/SqrtDecompositionTests.cs) |
| Java | [`SqrtDecomposition.java`](../../../java/src/main/java/algorithms/rangequeries/SqrtDecomposition.java) | [`SqrtDecompositionTest.java`](../../../java/src/test/java/algorithms/rangequeries/SqrtDecompositionTest.java) |

Implemented: `SqrtDecomposition` with configurable block size, `range_add` (tags on whole blocks), `range_sum`,
`range_min`. Tests use random block sizes 1–9 and compare with a plain array.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 1207F · Remainder Problem](https://codeforces.com/problemset/problem/1207/F) | 2100 | small moduli precomputed, large ones brute force |
| [Codeforces 13E · Holes](https://codeforces.com/problemset/problem/13/E) | 2700 | per-block exit and jump count |
| [Codeforces 455D · Serega and Fun](https://codeforces.com/problemset/problem/455/D) | 2700 | blocks as deques with per-block counts |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 785E · Anton and Permutation](https://codeforces.com/problemset/problem/785/E) | 2200 | [01.02](../../01-core-techniques/02-binary-search/README.md) | sorted blocks to count inversions after swaps |

## 8. Exercises

1. With `n = 10⁵`, partial work `B` and whole-block work `n / B · log n`, which `B` balances the two?
2. Why rebuild each touched block once per update and not once per element?
3. How does "sqrt on queries" handle `q` updates and queries on a structure that is expensive to update but cheap to
   rebuild?

<details>
<summary>Answers</summary>

1. `B = √(n log n) ≈ √(1.7 · 10⁶) ≈ 1300`.
2. A block has `B` elements; rebuilding it per element makes a partial update `O(B²)` instead of `O(B)`.
3. Keep up to `√q` pending updates in a list; each query combines the last rebuilt structure with a scan of the pending
   list; every `√q` updates rebuild from scratch — about `O(q √q)` work in total plus `√q` rebuilds.

</details>

## References

- [cp-algorithms · Sqrt Decomposition](https://cp-algorithms.com/data_structures/sqrt_decomposition.html)
- [USACO Guide · Square Root Decomposition](https://usaco.guide/plat/sqrt)
