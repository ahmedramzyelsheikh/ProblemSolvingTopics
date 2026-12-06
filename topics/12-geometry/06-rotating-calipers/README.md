# 12.06 · Rotating calipers

> Put two parallel lines against opposite sides of a convex polygon and rotate them together around it — like the jaws
> of a caliper. Every pair of vertices they touch (an **antipodal pair**) is visited once, and both pointers only move
> forward, so one pass of `O(h)` finds the farthest pair of points (the diameter), the width, and many other
> "extreme pair" quantities of the convex hull.

---

## 1. The idea

Take the convex hull (12.05) counter-clockwise, `h` vertices. For an edge `p_i → p_{i+1}`, the vertex farthest from
its line is found by moving a pointer `j` forward while the triangle `(p_i, p_{i+1}, p_{j+1})` is larger than
`(p_i, p_{i+1}, p_j)` — i.e. while `cross(p_{i+1} − p_i, p_{j+1} − p_j) > 0`. When `i` advances to the next edge, the
farthest vertex can only move forward too, so `j` never goes back: two pointers around a convex polygon.

![antipodal pairs](images/antipodal.svg)

| Quantity | From the pass |
|---|---|
| diameter (farthest pair) | `max |p_i − p_j|` and `|p_{i+1} − p_j|` over the visited pairs |
| width | `min` over edges of the distance from the edge line to its antipodal vertex |
| largest-area triangle / quadrilateral with hull vertices | pointer methods of the same kind |
| minimum-area / -perimeter bounding rectangle | four calipers (one per side) rotating together |
| distance between two convex polygons | calipers on both polygons |

```mermaid
flowchart TD
    A["points"] --> B["convex hull, counter-clockwise"]
    B --> C["i = 0, j = 1"]
    C --> D["advance j while cross(p_{i+1} − p_i, p_{j+1} − p_j) > 0"]
    D --> E["update: |p_i p_j|, |p_{i+1} p_j|, height of p_j over edge i"]
    E --> F{"i < h − 1?"}
    F -- yes --> G["i++"]
    G --> D
    F -- no --> H["diameter, width"]
```

## 2. Complexity

| Step | Time |
|---|---|
| convex hull | `O(n log n)` |
| calipers pass | `O(h)` — `j` moves at most `2h` times |
| brute-force diameter | `O(n²)` |

## 3. When to use

| Signal | Use |
|---|---|
| "maximum distance between two of `n ≤ 2 · 10⁵` points" | hull + calipers |
| "narrowest strip / slot that the shape fits through" | width |
| an optimum over pairs of hull vertices that is unimodal around the hull | two pointers like calipers |
| `n ≤ 5000` | `O(n²)` brute force is fine — skip the subtlety |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| Manhattan (L1) distance, farthest pair | the Euclidean hull does not apply | `max` and `min` of `x + y` and `x − y` |
| nearest pair | calipers find extremes, not closest | divide and conquer (12.07) |
| farthest neighbour of **every** point | one pass gives only the global maximum | per-point queries on the hull (ternary search / SMAWK) |

## 5. Pitfalls

- Running calipers on points that are not the convex hull, or on a hull with collinear vertices: unimodality breaks
  around collinear runs; build the hull with corners only.
- Hulls of 1 or 2 points: handle them before the loop (the pointer never stops on a degenerate "polygon").
- Comparing distances with square roots — compare squared integer distances.
- Width from a vertex-to-vertex pair: the minimum width always has one side flush with an edge, so measure from edges.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`rotating_calipers.hpp`](../../../cpp/include/geometry/rotating_calipers.hpp) | [`rotating_calipers_test.cpp`](../../../cpp/tests/geometry/rotating_calipers_test.cpp) |
| C# | [`RotatingCalipers.cs`](../../../csharp/src/Algorithms/Geometry/RotatingCalipers.cs) | [`RotatingCalipersTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/RotatingCalipersTests.cs) |
| Java | [`RotatingCalipers.java`](../../../java/src/main/java/algorithms/geometry/RotatingCalipers.java) | [`RotatingCalipersTest.java`](../../../java/src/test/java/algorithms/geometry/RotatingCalipersTest.java) |

Implemented: `farthest_pair` (squared diameter and the pair) and `width`. Tests compare the diameter with all `O(n²)`
pairs and the width with "farthest point from every hull edge, minimised" on random point sets, with small coordinates
(many collinear and duplicate points) and large ones.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker furthest_pair · Furthest Pair of Points](https://judge.yosupo.jp/problem/furthest_pair) | geo | the diameter, many test cases |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 682E · Alyona and Triangles](https://codeforces.com/problemset/problem/682/E) | 2600 | [12.05](../05-convex-hull/README.md) | the largest-area triangle on the hull, then scale it |
| [Codeforces 611G · New Year and Cake](https://codeforces.com/problemset/problem/611/G) | 2900 | [12.03](../03-polygon-area-and-picks-theorem/README.md), [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | two pointers around a convex polygon with prefix sums of cross products |

## 8. Exercises

1. Check the diagram: which edges give the width, and why is `P2–P5` the diameter?
2. Why can the antipodal pointer `j` only move forward as `i` moves forward?
3. Show that the minimum width of a convex polygon is attained with one supporting line along an edge.
4. How do you get the farthest pair under the Manhattan distance without any hull?

<details>
<summary>Answers</summary>

1. Edge `P0P1` with antipodal vertex `P4`: height `6.472`, the minimum over edges. `P2 = (8, 2)` and `P5 = (−1, 3)` are
   `81 + 1 = 82` apart squared, more than every other antipodal pair.
2. As the edge direction rotates counter-clockwise around a convex polygon, the support point in the opposite direction
   rotates the same way; it never needs to come back.
3. Between two consecutive edge directions the two touching vertices stay the same, and the width in direction θ is
   `|v| · |sin(θ − φ)|` for the fixed vector `v` between them — a concave function of θ on that interval. A concave
   function is minimal at an end of the interval, and the ends are edge directions.
4. `max(x + y) − min(x + y)` and `max(x − y) − min(x − y)`; the answer is the larger of the two.

</details>

## References

- [Wikipedia · Rotating calipers](https://en.wikipedia.org/wiki/Rotating_calipers)
- Shamos, M. I. · Computational Geometry, PhD thesis (1978)
