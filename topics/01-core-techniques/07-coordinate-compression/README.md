# 01.07 · Coordinate compression

> Values up to `10⁹` (or negative, or real) cannot index an array — but when only their **order** matters, you can
> replace them by their ranks `0 … k − 1` among the distinct values. Arrays, prefix sums, difference arrays, Fenwick
> trees and segment trees then work on the compressed values.

---

## 1. The idea

1. Collect every value that can ever matter (all inputs **and** all query values).
2. Sort and remove duplicates → `sorted`.
3. Replace each value `x` by `lower_bound(sorted, x)`, its rank.

The mapping is strictly increasing, so comparisons (`<`, `=`) give the same answer before and after compression. Sums
and differences of values are **not** preserved: you must use `sorted[rank]` to get the real value back whenever a
length or distance matters.

![compression](images/compression.svg)

## 2. Compressed grids

In geometry-like problems, only the edges of the objects matter. With `n` rectangles there are at most `2n` distinct
x-coordinates and `2n` y-coordinates; between consecutive coordinates nothing changes. Compress both axes, solve on a
`2n × 2n` grid of **cells with real widths and heights**, and weight each cell by its real area.

**Area of a union of rectangles**: put each rectangle on the compressed grid with a 2D difference array
([01.06](../06-prefix-sums-and-difference-arrays/README.md)), rebuild the coverage counts with a 2D prefix sum, and add
the real area of every covered cell. `O(n²)` for any coordinates up to `10⁹`.

![union area grid](images/union-area-grid.svg)

```mermaid
flowchart LR
    A["values up to 1e9"] --> B["collect everything that matters<br/>(data + queries)"]
    B --> C["sort + unique"]
    C --> D["rank = lower_bound"]
    D --> E["array / Fenwick / segment tree<br/>of size k ≤ n + q"]
    E --> F["need real values? sorted[rank]"]
```

## 3. Complexity

| Step | Cost |
|---|---|
| build (sort + unique) | `O(k log k)` |
| rank of a value | `O(log k)` with binary search; `O(1)` with a hash map built once |
| real value of a rank | `O(1)` |
| union of `n` rectangles on the compressed grid | `O(n²)` time and memory |

## 4. When to use

| Signal | Example |
|---|---|
| values up to `10⁹` used as array indices | counting sort, frequency arrays, difference arrays over time |
| only the relative order matters | inversions, "count smaller elements" with a Fenwick tree (phase 7) |
| intervals with huge endpoints | sweep line, union length, painting segments |
| rectangles / points with large coordinates and small `n` | union area, counting points in regions |
| DP indexed by values | LIS with a Fenwick tree over ranks |

## 5. When not to (and what to do instead)

| Situation | Why not | Instead |
|---|---|---|
| the answer depends on distances between values | ranks destroy distances | keep `sorted[]` for real values, or work on real coordinates |
| online queries with values never seen before | ranks of new values are unknown | collect all queries first (offline), or a dynamic structure (balanced BST, dynamic segment tree) |
| values are already small (`≤ 10⁶`) | extra `O(n log n)` for nothing | index directly |
| a hash map from value to count is enough | no ordering needed | `unordered_map` / `Dictionary` / `HashMap` |
| union of `10⁵` rectangles | `O(n²)` grid is too big | sweep line + segment tree, `O(n log n)` (phase 7) |

## 6. Pitfalls

- Compressing only the array and then querying a value that is not in it — `index_of` throws; use `count_less`
  (`lower_bound`) for "how many values are smaller than x".
- Forgetting to include query values or interval endpoints `r + 1` when the query uses them.
- Using compressed values to compute lengths (`rank2 − rank1` is not a distance).
- In grid problems, treating each compressed cell as area `1`.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`coordinate_compression.hpp`](../../../cpp/include/core_techniques/coordinate_compression.hpp) | [`coordinate_compression_test.cpp`](../../../cpp/tests/core_techniques/coordinate_compression_test.cpp) |
| C# | [`CoordinateCompression.cs`](../../../csharp/src/Algorithms/CoreTechniques/CoordinateCompression.cs) | [`CoordinateCompressionTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/CoordinateCompressionTests.cs) |
| Java | [`CoordinateCompression.java`](../../../java/src/main/java/algorithms/coretechniques/CoordinateCompression.java) | [`CoordinateCompressionTest.java`](../../../java/src/test/java/algorithms/coretechniques/CoordinateCompressionTest.java) |

Implemented: a `CoordinateCompressor` (`index_of`, `count_less`, `value_at`, `size`), `compress(array)` → ranks, and
`union_area(rectangles)`. Tests check that order and equality are preserved on random arrays and compare `union_area`
with cell-by-cell counting on a 12 × 12 board, plus a `10⁹ × 10⁹` rectangle (area `10¹⁸`).

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1331 · Rank Transform of an Array](https://leetcode.com/problems/rank-transform-of-an-array/) | Easy | ranks among distinct values |
| [LeetCode 850 · Rectangle Area II](https://leetcode.com/problems/rectangle-area-ii/) | Hard | union area on a compressed grid |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1000C · Covered Points Count](https://codeforces.com/problemset/problem/1000/C) | 1700 | [01.06](../06-prefix-sums-and-difference-arrays/README.md) | compress endpoints, difference array over ranks |
| [LeetCode 732 · My Calendar III](https://leetcode.com/problems/my-calendar-iii/) | Hard | [01.06](../06-prefix-sums-and-difference-arrays/README.md) | compressed difference array of bookings |

## 9. Exercises

1. `n ≤ 2 · 10⁵` intervals with endpoints up to `10⁹`: for every point that is an endpoint, how many intervals cover it?
2. Why must the compressed grid in `union_area` store the real width of each column?
3. Compress a list of `double` values safely.

<details>
<summary>Answers</summary>

1. Compress all endpoints, then a difference array over ranks: `+1` at `rank(l)`, `−1` at `rank(r) + 1`; prefix sums.
2. Neighbouring compressed columns can be 1 or `10⁹` apart; the area of a cell is `(x[i+1] − x[i]) · (y[j+1] − y[j])`.
3. Sorting and `unique` with exact equality works if the values are produced identically; if they come from
   computations, round or merge values closer than an epsilon first, otherwise equal points get different ranks.

</details>

## References

- [USACO Guide · Coordinate Compression](https://usaco.guide/silver/sorting-custom)
