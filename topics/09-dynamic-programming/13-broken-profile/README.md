# 09.13 · Broken profile DP

> Filling a grid with dominoes (or any pieces that stick out by one row) row by row needs to remember which cells of
> the next row are already covered: a mask of `m` bits — the **profile**. Processing one cell at a time instead of one
> row at a time makes the profile "broken" at the current column, and every transition touches only one or two bits:
> `O(n · m · 2^m)` with `m` the narrower side.

---

## 1. The idea

Scan cells in row-major order. Bit `c` of the mask says whether the next unprocessed cell of column `c` is already
covered by a vertical domino from above.

```
at cell (r, c) with mask:
    bit c = 1      → covered from above: clear bit c, nothing to place
    blocked cell   → only allowed with bit c = 0
    bit c = 0:
        vertical   → if (r + 1, c) is free: set bit c            (covers the cell below)
        horizontal → if (r, c + 1) is free and bit c+1 = 0: set bit c+1
answer = ways[mask 0] after the last cell
```

![profile](images/profile.svg)

**Row-at-a-time masks.** Some problems keep a whole row as the state and enumerate the next row's mask:
"no two adjacent chosen cells", "paint a 3-column grid". Then transitions are `O(2^m · 2^m)` per row (or `O(3^m)`
with submask tricks) — still a profile DP, just not broken.

```mermaid
flowchart TD
    A["grid with a narrow side m ≤ 12–20"] --> B{"pieces span two rows?"}
    B -- yes --> C["profile of m bits: what sticks into the next row"]
    C --> D["cell by cell: O(n m 2^m)"]
    B -- "rows interact only with the previous row" --> E["row mask: O(n · valid pairs)"]
```

## 2. Complexity

| Variant | Time | Memory |
|---|---|---|
| cell by cell (broken profile) | `O(n · m · 2^m)` | `O(2^m)` |
| row by row, all pairs of masks | `O(n · 4^m)` | `O(2^m)` |
| row by row, only compatible pairs | `O(n · pairs)` | `O(2^m)` |

Transpose so that `m = min(rows, cols)`.

## 3. When to use

| Signal | Use |
|---|---|
| count tilings with dominoes / L-pieces, one side ≤ 12 | broken profile |
| choose cells with constraints between adjacent rows | row masks |
| colour a grid of width 3–5 with neighbour constraints | row masks (or colour profiles) |
| `n` up to `10¹⁸` with a tiny width | row-mask transition matrix + exponentiation (03.16) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| both sides large (`50 × 50`) | `2^50` profiles | other structure: matching (phase 11) for max dominoes |
| only "can it be tiled at all" with dominoes | counting is overkill | bipartite matching / parity arguments |
| one-dimensional strip (width 1–2) | the profile is trivial | plain DP (09.01) |

## 5. Pitfalls

- Placing a horizontal domino in the last column or over the next row's first cell.
- Forgetting to transpose: `m = 20, n = 3` would cost `2²⁰` instead of `2³`.
- Blocked cells must reject masks where the bit is already set.
- The answer is `ways[0]` at the end — any set bit means a domino sticks out of the grid.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`broken_profile.hpp`](../../../cpp/include/dynamic_programming/broken_profile.hpp) | [`broken_profile_test.cpp`](../../../cpp/tests/dynamic_programming/broken_profile_test.cpp) |
| C# | [`BrokenProfile.cs`](../../../csharp/src/Algorithms/DynamicProgramming/BrokenProfile.cs) | [`BrokenProfileTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/BrokenProfileTests.cs) |
| Java | [`BrokenProfile.java`](../../../java/src/main/java/algorithms/dp/BrokenProfile.java) | [`BrokenProfileTest.java`](../../../java/src/test/java/algorithms/dp/BrokenProfileTest.java) |

Implemented: `count_domino_tilings` for an `n × m` board and for grids with blocked cells (transposed to the narrow
side). Tests compare with backtracking over random grids and check known values (`4 × 7 = 781`, `8 × 8 = 12988816`).

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2181 · Counting Tilings](https://cses.fi/problemset/task/2181) | Dynamic Programming | dominoes, `n ≤ 10`, `m ≤ 1000` |
| [LeetCode 1411 · Number of Ways to Paint N × 3 Grid](https://leetcode.com/problems/number-of-ways-to-paint-n-3-grid/) | Hard | colour profiles of a row |
| [LeetCode 1931 · Painting a Grid With Three Different Colors](https://leetcode.com/problems/painting-a-grid-with-three-different-colors/) | Hard | compatible row pairs |
| [LeetCode 1349 · Maximum Students Taking Exam](https://leetcode.com/problems/maximum-students-taking-exam/) | Hard | row masks with diagonal rules |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1391D · 505](https://codeforces.com/problemset/problem/1391/D) | 2000 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | parity rule forces `n ≤ 3`, then row masks |

## 8. Exercises

1. How many tilings does a `2 × 3` board have, and why?
2. In the diagram, the current cell has bit 1. What happens, and what is the new mask?
3. Why does a set bit at the very end mean an invalid tiling?
4. Estimate the cost for `n = 1000`, `m = 10`.

<details>
<summary>Answers</summary>

1. Three: three vertical dominoes; or one vertical domino at the left or the right end with two horizontal ones
   stacked in the other two columns.
2. The cell is already covered by a vertical domino from the row above: clear bit 2 and move to the next cell; no
   piece is placed.
3. It marks a cell below the last row as covered: a domino would stick out of the board.
4. `1000 · 10 · 2¹⁰ ≈ 10⁷` transitions, each with at most two choices.

</details>

## References

- [cp-algorithms · Dynamic Programming on Broken Profile](https://cp-algorithms.com/dynamic_programming/profile-dynamics.html)
- [USACO Guide · Broken Profile DP](https://usaco.guide/adv/dp-broken-profile)
- [CSES · Counting Tilings](https://cses.fi/problemset/task/2181)
