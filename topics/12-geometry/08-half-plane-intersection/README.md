# 12.08 · Half-plane intersection

> Every linear inequality `a·x + b·y ≤ c` cuts the plane in half. The points satisfying all of them form a convex
> polygon (possibly empty or unbounded). Sorting the boundary lines by angle and sweeping them with a **deque** — new
> lines evict the ones they make useless from both ends — builds that polygon in `O(n log n)`. It answers "is this
> system feasible?", "what is the region where a guard sees every wall?" (the kernel of a polygon), and gives
> two-variable linear programming.

---

## 1. The idea

Represent a half-plane by a directed line `p + t·d` and keep the **left** side: `cross(d, r − p) ≥ 0`. Add four
half-planes for a large bounding box so the result is always bounded.

1. Sort the half-planes by the angle of `d`.
2. Sweep them. Before pushing a new half-plane `h`, pop from the **back** while the intersection of the last two lines
   is outside `h`, then from the **front** while the intersection of the first two is outside `h`.
3. Parallel lines with the same direction: keep only the more restrictive one. Opposite parallel lines that meet in the
   deque mean the region is empty.
4. At the end, pop from the back while the first line rejects the last intersection, and from the front symmetrically.
5. The vertices are the intersections of consecutive lines in the deque; fewer than three lines (or zero area) means
   the region is empty or degenerate.

![region](images/region.svg)

| Use | Model |
|---|---|
| feasibility of linear constraints in two variables | non-empty intersection? |
| 2-variable LP: maximise `u·x + v·y` | intersect, then check the vertices (or binary search on the hull) |
| kernel of a simple polygon (points that see every edge) | the left half-plane of every edge |
| largest circle inside a convex polygon | binary search the radius, push every edge inward by `r` |
| Voronoi cell of one site | half-planes of the perpendicular bisectors to every other site |

```mermaid
flowchart TD
    A["half-planes + 4 bounding-box sides"] --> B["sort by direction angle"]
    B --> C["for each h: pop back / front while their intersection is outside h"]
    C --> D{"parallel to the back?"}
    D -- "same direction" --> E["keep the stricter one"]
    D -- "opposite, adjacent" --> F["empty"]
    D -- no --> G["push h"]
    E --> C
    G --> C
    C --> H["final cleanup of both ends"]
    H --> I["vertices = intersections of neighbours"]
```

## 2. Complexity

| Step | Time |
|---|---|
| sort by angle | `O(n log n)` |
| deque sweep | `O(n)` amortised |
| incremental clipping (Sutherland–Hodgman) | `O(n²)` |

## 3. When to use

| Signal | Use |
|---|---|
| "find any point satisfying all these linear inequalities" | half-plane intersection |
| visibility from inside a polygon (art gallery with one guard) | polygon kernel |
| "largest shape that fits", binary search with a feasibility test | intersection as the check |
| `n` up to `10⁵` constraints | the deque algorithm; for `n ≤ 3000`, clipping one by one is simpler |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| more than two variables | half-planes are planar | linear programming (simplex), or Seidel's randomised LP |
| integer solutions required | the region gives real points | lattice reasoning / integer programming |
| only a few constraints | sorting and the deque are overhead | clip a box by each half-plane (`O(n²)`) |

## 5. Pitfalls

- Floating-point comparisons without an epsilon on the "outside" test.
- Popping from only one end: the new half-plane can make lines at both ends useless.
- Forgetting the final cleanup of the two ends against each other.
- Parallel half-planes: the intersection of parallel lines is undefined — handle them before intersecting.
- An unbounded region without a bounding box: the deque can end with fewer than three lines for a non-empty region.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`half_plane_intersection.hpp`](../../../cpp/include/geometry/half_plane_intersection.hpp) | [`half_plane_intersection_test.cpp`](../../../cpp/tests/geometry/half_plane_intersection_test.cpp) |
| C# | [`HalfPlaneIntersection.cs`](../../../csharp/src/Algorithms/Geometry/HalfPlaneIntersection.cs) | [`HalfPlaneIntersectionTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/HalfPlaneIntersectionTests.cs) |
| Java | [`HalfPlaneIntersection.java`](../../../java/src/main/java/algorithms/geometry/HalfPlaneIntersection.java) | [`HalfPlaneIntersectionTest.java`](../../../java/src/test/java/algorithms/geometry/HalfPlaneIntersectionTest.java) |

Implemented: `PointD`, `HalfPlane`, `half_plane_intersection` (bounded by a box, empty for empty or degenerate
regions) and `polygon_area`. Tests compare the area with clipping the box by every half-plane in turn
(Sutherland–Hodgman) on 1 000 random systems of up to 12 constraints, and check that every returned vertex satisfies
every constraint.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

Half-plane intersection is a standard ICPC-regional tool but appears very rarely on the four judges whose problem
lists this repo verifies (CSES, Codeforces, LeetCode, Library Checker). Practise it through the exercises below, and
use it as the feasibility check inside binary searches in later problems (for example "largest circle inside a
convex polygon", exercise 3). The polygon kernel and LP formulations above are the patterns to recognise.

## 8. Exercises

1. Write the five constraints of the diagram as directed lines with the region on the left.
2. Is `{x + y ≤ 2, x ≥ 2, y ≥ 1}` feasible? What does the algorithm do?
3. How do you find the largest circle inside a convex polygon with this topic?
4. Why must the half-planes be sorted by angle before the sweep?

<details>
<summary>Answers</summary>

1. `x ≥ 0`: through `(0, 0)` pointing down `(0, −1)`; `y ≥ 0`: through `(0, 0)` pointing right `(1, 0)`;
   `x + y ≤ 7`: through `(7, 0)` with direction `(−1, 1)`; `y ≤ x + 3`: through `(0, 3)` with direction `(−1, −1)`;
   `2x − y ≤ 9`: through `(4.5, 0)` with direction `(1, 2)`.
2. No: `x ≥ 2, y ≥ 1` gives `x + y ≥ 3`. The deque collapses to fewer than three useful lines (or a zero-area
   polygon) and the result is empty.
3. Binary search the radius `r`: shift every edge inward by `r` (its half-plane moves along the inner normal) and check
   that the intersection is non-empty.
4. The sweep relies on consecutive deque lines being neighbours on the boundary; in angular order, each new line can
   only make lines at the two ends of the deque redundant.

</details>

## References

- [cp-algorithms · Half-plane intersection - S&I Algorithm in O(N log N)](https://cp-algorithms.com/geometry/halfplane-intersection.html)
- de Berg, M. et al. · Computational Geometry, chapter 4 · Linear Programming
- [Wikipedia · Star-shaped polygon (the kernel)](https://en.wikipedia.org/wiki/Star-shaped_polygon)
