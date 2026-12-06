# 12.07 · Closest pair of points

> Among `n` points, find the two that are closest. Checking all pairs is `O(n²)`. Divide and conquer splits the points
> by `x`, solves both halves, and then only has to look at a narrow **strip** around the split line — where each point
> needs to be compared with a constant number of neighbours — for `O(n log n)` in total. Squared integer distances
> keep the whole computation exact.

---

## 1. The idea

Sort by `x`. Split into a left and a right half at the middle point, solve each half recursively, and let `δ` be the
smaller of the two answers. A pair closer than `δ` must have one point on each side and both within `δ` of the split
line — inside the **strip**.

![strip](images/strip.svg)

**Why the strip is cheap.** Sort the strip by `y` (the recursion returns each half sorted by `y`, so a merge does it in
linear time). A point only needs to be compared with strip points less than `δ` below it: they all lie in a `2δ × δ`
rectangle, and since points on the same side are at least `δ` apart, at most 8 points fit — a constant.

| Variant | Approach |
|---|---|
| Euclidean closest pair | divide and conquer (this topic), or a sweep with an ordered set by `y` |
| Manhattan / Chebyshev closest pair | the same strip idea with that distance |
| closest pair among red–blue points | strip check only between colours |
| expected `O(n)` | random order + grid of cell size `δ`, rebuilt when `δ` shrinks |

```mermaid
flowchart TD
    A["points sorted by x"] --> B{"≤ 3 points?"}
    B -- yes --> C["check all pairs, sort by y"]
    B -- no --> D["solve left half and right half"]
    D --> E["δ = min of the two; merge by y"]
    E --> F["strip: |x − split| < δ"]
    F --> G["compare each strip point with earlier strip points while dy < δ"]
    G --> H["return the best"]
```

## 2. Complexity

| Algorithm | Time | Memory |
|---|---|---|
| all pairs | `O(n²)` | `O(1)` |
| divide and conquer with merging by `y` | `O(n log n)` | `O(n)` |
| sweep line with an ordered set | `O(n log n)` | `O(n)` |
| randomised grid | `O(n)` expected | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum distance between any two of `n ≤ 2 · 10⁵` points" | closest pair |
| a minimum over pairs of `f(i, j)` that can be read as a distance between points `(i, prefix_i)` | transform, then closest pair |
| duplicates possible | the answer may be 0 — handled naturally |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the **farthest** pair | the strip argument is about closeness | rotating calipers (12.06) |
| nearest neighbour of every point | one global answer only | k-d tree / Voronoi diagram |
| `n ≤ 5000` | `O(n²)` is simpler | all pairs |

## 5. Pitfalls

- Using `sqrt` inside comparisons: compare squared distances in 64-bit integers.
- Re-sorting the strip by `y` at every level: `O(n log² n)` — merge instead (still accepted, but slower).
- Taking the strip as `|x − split| ≤ δ` with floats and missing pairs at exactly `δ` (irrelevant for the minimum, but
  dangerous when counting pairs).
- Forgetting the base case of 2–3 points, which keeps the recursion from splitting a single point.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`closest_pair.hpp`](../../../cpp/include/geometry/closest_pair.hpp) | [`closest_pair_test.cpp`](../../../cpp/tests/geometry/closest_pair_test.cpp) |
| C# | [`ClosestPair.cs`](../../../csharp/src/Algorithms/Geometry/ClosestPair.cs) | [`ClosestPairTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/ClosestPairTests.cs) |
| Java | [`ClosestPair.java`](../../../java/src/main/java/algorithms/geometry/ClosestPair.java) | [`ClosestPairTest.java`](../../../java/src/test/java/algorithms/geometry/ClosestPairTest.java) |

Implemented: `closest_pair` (squared distance and the pair). Tests compare with all `O(n²)` pairs on 400 random sets of
up to 200 points, with tiny coordinates (many duplicates and ties) and with coordinates up to `10⁹`.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2194 · Minimum Euclidean Distance](https://cses.fi/problemset/task/2194) | Geometry | squared distance, `n = 2 · 10⁵` |
| [Library Checker closest_pair · Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair) | geo | many test cases, print the indices |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 429D · Tricky Function](https://codeforces.com/problemset/problem/429/D) | 2200 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | `(i − j)² + (prefix_i − prefix_j)²` is a squared distance |

## 8. Exercises

1. In the diagram, why is the final pair not found by either half on its own?
2. Why can a strip point skip every earlier strip point that is more than `δ` below it?
3. What is the recurrence for the running time, with and without merging by `y`?
4. How do you turn "minimise `(i − j)² + (s_i − s_j)²` over `i ≠ j`" into a closest-pair problem?

<details>
<summary>Answers</summary>

1. Its two points are on opposite sides of the split line; each half only sees its own points.
2. Its vertical distance alone is `≥ δ`, so it cannot beat the current best; and because the strip is sorted by `y`,
   every point before it is even further below.
3. `T(n) = 2T(n/2) + O(n)` = `O(n log n)` with merging; re-sorting the strip gives `2T(n/2) + O(n log n)` = `O(n log² n)`.
4. Take the points `(i, s_i)`; the expression is their squared distance.

</details>

## References

- [cp-algorithms · Finding the nearest pair of points](https://cp-algorithms.com/geometry/nearest_points.html)
- CLRS, chapter 33.4 · Finding the closest pair of points
- [Wikipedia · Closest pair of points problem](https://en.wikipedia.org/wiki/Closest_pair_of_points_problem)
