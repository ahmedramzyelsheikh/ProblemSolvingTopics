# 12.05 · Convex hull

> The convex hull is the smallest convex polygon containing every point — the shape a rubber band takes around nails.
> **Andrew's monotone chain** sorts the points and sweeps twice, keeping a stack that only ever turns left; every point
> is pushed and popped at most once, so after sorting the hull costs `O(n)`. The hull is the starting point for
> diameters (12.06), widths, and many "extreme point" questions.

---

## 1. The idea

Sort the points by `x`, then `y`. The **lower hull** is built left to right: push each point, but first pop the top
while the last two stack points and the new one do **not** make a left turn (`cross ≤ 0`). The **upper hull** is the
same sweep from right to left. Concatenate them (dropping the repeated endpoints) to get the hull counter-clockwise.

![monotone chain](images/monotone-chain.svg)

**Collinear points.** Popping on `cross ≤ 0` keeps only the corners. Popping on `cross < 0` keeps every point on the
boundary, which some problems require; then the degenerate case "all points on one line" must be handled separately,
or the two sweeps return the same points twice.

| Variant | Change |
|---|---|
| corners only | pop on `cross ≤ 0` |
| every boundary point | pop on `cross < 0`, special-case all-collinear input |
| upper hull only (e.g. for `max(a·x + b)` queries) | the second sweep alone |
| online insertions | ordered set of the upper and lower hulls (07.06) |
| points already sorted by angle around a hull point | Graham scan |

```mermaid
flowchart TD
    A["sort points by (x, y), remove duplicates"] --> B["lower hull: left → right"]
    B --> C["pop while cross(top₂, top₁, p) ≤ 0, push p"]
    C --> D["upper hull: right → left, same rule"]
    D --> E["concatenate, drop the repeated endpoints"]
    E --> F["hull counter-clockwise"]
```

## 2. Complexity

| Step | Time | Memory |
|---|---|---|
| sorting | `O(n log n)` | `O(n)` |
| the two sweeps | `O(n)` amortised | `O(n)` |
| Jarvis march (gift wrapping) | `O(n h)` for `h` hull points | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "smallest fence around all points", perimeter or area of the enclosure | hull |
| farthest pair, width, minimum bounding rectangle | hull, then rotating calipers (12.06) |
| "which points can be extreme in some direction?" | hull vertices |
| maximise `a·x + b·y` for many query directions | hull + binary search over its edges |
| lines `y = m·x + c` and minimum at query `x` | the convex hull trick (09.15) is the dual |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| points are inserted and deleted | rebuilding is `O(n log n)` each time | dynamic hull (ordered sets / offline divide and conquer) |
| "concave hull" / alpha shapes | not convex | other algorithms entirely |
| 3D points | the 2D chain does not apply | 3D hull (incremental, `O(n²)`) |

## 5. Pitfalls

- Duplicated points: remove them after sorting, or the turn test sees zero-length edges.
- All points collinear with "keep collinear" on: both sweeps return the same line — handle it first.
- Mixing up the pop condition (`< 0` vs `≤ 0`) with what the problem wants on the boundary.
- Starting the upper sweep without the "do not pop below the lower hull" guard.
- Overflow of the cross product for coordinates near `10⁹` with `int`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`convex_hull.hpp`](../../../cpp/include/geometry/convex_hull.hpp) | [`convex_hull_test.cpp`](../../../cpp/tests/geometry/convex_hull_test.cpp) |
| C# | [`ConvexHull.cs`](../../../csharp/src/Algorithms/Geometry/ConvexHull.cs) | [`ConvexHullTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/ConvexHullTests.cs) |
| Java | [`ConvexHull.java`](../../../java/src/main/java/algorithms/geometry/ConvexHull.java) | [`ConvexHullTest.java`](../../../java/src/test/java/algorithms/geometry/ConvexHullTest.java) |

Implemented: `convex_hull(points, keep_collinear)`. Tests check, on 500 random small point sets full of duplicates and
collinear triples, that the corners are exactly the points not covered by a triangle or segment of the others, that
the boundary points are exactly the points with a supporting line, and that the output turns left (or straight) at
every vertex.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2195 · Convex Hull](https://cses.fi/problemset/task/2195) | Geometry | keep every boundary point |
| [Library Checker static_convex_hull · Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull) | geo | many test cases, degenerate inputs |
| [LeetCode 587 · Erect the Fence](https://leetcode.com/problems/erect-the-fence/) | Hard | hull with collinear points |
| [Codeforces 1142C · U2](https://codeforces.com/problemset/problem/1142/C) | 2400 | `y − x²` turns parabolas into lines: count upper-hull edges |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 70D · Professor's task](https://codeforces.com/problemset/problem/70/D) | 2700 | [07.06](../../07-range-queries/06-ordered-sets/README.md), [12.04](../04-point-in-polygon/README.md) | dynamic upper and lower hulls in ordered maps, inside queries |

## 8. Exercises

1. Follow the diagram: why is `(2, 5)` popped while building the lower hull but kept in the upper hull?
2. Which points does the hull of `(0, 0), (1, 1), (2, 2), (0, 2)` contain with and without collinear points?
3. Why is every point pushed and popped at most once per sweep?
4. How many hull vertices can `n` random points in a square have, roughly?

<details>
<summary>Answers</summary>

1. In the lower sweep `(3, 1)` arrives below the line from `(2, 2)` to `(2, 5)` — a right turn — so `(2, 5)` cannot be on
   the lower hull. In the upper sweep from the right it is the highest point and every turn around it is to the left.
2. Corners only: `(0, 0), (2, 2), (0, 2)`. With collinear points `(1, 1)` is added between `(0, 0)` and `(2, 2)`.
3. A point enters the stack once; once popped it never returns in that sweep, so pops ≤ pushes = `n`.
4. `O(log n)` in expectation for a square — far fewer than `n`, which is why `O(n h)` gift wrapping is often fast.

</details>

## References

- [cp-algorithms · Convex Hull construction](https://cp-algorithms.com/geometry/convex-hull.html)
- [USACO Guide · Convex Hull](https://usaco.guide/plat/convex-hull)
- de Berg, M. et al. · Computational Geometry: Algorithms and Applications, chapter 1
