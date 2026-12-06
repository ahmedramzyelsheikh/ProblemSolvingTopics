# 12.04 · Point in polygon

> Is a point inside a polygon, outside, or exactly on its boundary? For any simple polygon, shoot a ray from the point
> and count how many edges it crosses: odd means inside. With integer coordinates and a careful half-open rule the
> answer is exact in `O(n)`. For a convex polygon, a binary search over the fan of triangles around one vertex answers
> each query in `O(log n)`.

---

## 1. The idea

**Ray casting (crossing number).** Walk the edges. First, if the point is on the edge (orientation 0 and inside the
bounding box), answer **boundary**. Otherwise an edge `a → b` crosses the horizontal ray to the right of `p` when
exactly one endpoint is strictly above `p` and `p` lies on the correct side of the edge: left of it for an upward edge,
right of it for a downward one. Toggle on every crossing.

![ray casting](images/ray-casting.svg)

The half-open rule ("strictly above") makes a ray through a vertex count once, not twice or zero times, and ignores
horizontal edges — so no epsilon and no special cases.

**Winding number.** Count signed crossings instead (`+1` upward with `p` on the left, `−1` downward with `p` on the
right). For a simple counter-clockwise polygon it is 1 inside and 0 outside; for self-intersecting polylines it says how
many times the curve wraps around the point (the "non-zero" fill rule).

**Convex polygon in `O(log n)`.** With vertices `p₀ … p_{n−1}` counter-clockwise and no three collinear, `p` is outside
unless it lies in the angle `p₁ p₀ p_{n−1}`. Binary search the last `i` with `p` left of `p₀ → p_i`; then the answer is
decided by the single edge `p_i → p_{i+1}`.

| Method | Polygon | Time per query |
|---|---|---|
| ray casting | any simple polygon | `O(n)` |
| winding number | any closed polyline (non-zero rule) | `O(n)` |
| fan binary search | strictly convex | `O(log n)` |
| trapezoidal decomposition / sweep, offline | many queries, simple polygon | `O((n + q) log n)` |

```mermaid
flowchart TD
    A["point p, polygon"] --> B{"p on some edge?"}
    B -- yes --> C["boundary"]
    B -- no --> D["count edges crossing the ray to the right (half-open rule)"]
    D --> E{"odd?"}
    E -- yes --> F["inside"]
    E -- no --> G["outside"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| ray casting / winding number | `O(n)` | `O(1)` |
| convex locator | `O(log n)` per query | the polygon |

## 3. When to use

| Signal | Use |
|---|---|
| "is the point inside the fence / room / region?" | ray casting |
| many queries against one convex polygon | fan binary search |
| self-intersecting outlines with a fill rule | winding number |
| "points strictly inside" vs "on the border" matter | exact boundary check first |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `10⁵` queries on a non-convex polygon with `10⁵` vertices | `O(nq)` | offline sweep, or decompose into convex parts |
| the region is a union of axis-aligned rectangles | polygon tests are overkill | 2D prefix sums (01.06) |
| floating-point vertices | the half-open rule needs exact comparisons | epsilon checks for the boundary, or scale to integers |

## 5. Pitfalls

- Counting a ray through a vertex twice (or not at all) — use "one endpoint strictly above".
- Computing the crossing x-coordinate with division; the cross-product sign does it exactly.
- Forgetting the boundary check — it changes the answer only on the edge, which is exactly what judges test.
- Using the convex locator on a polygon given clockwise or with collinear vertices.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`point_in_polygon.hpp`](../../../cpp/include/geometry/point_in_polygon.hpp) | [`point_in_polygon_test.cpp`](../../../cpp/tests/geometry/point_in_polygon_test.cpp) |
| C# | [`PointInPolygon.cs`](../../../csharp/src/Algorithms/Geometry/PointInPolygon.cs) | [`PointInPolygonTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/PointInPolygonTests.cs) |
| Java | [`PointInPolygon.java`](../../../java/src/main/java/algorithms/geometry/PointInPolygon.java) | [`PointInPolygonTest.java`](../../../java/src/test/java/algorithms/geometry/PointInPolygonTest.java) |

Implemented: `locate` (ray casting, exact), `winding_number`, and `ConvexPolygonLocator` (`O(log n)`). Tests compare
every lattice point around random simple polygons with an independent swept-angle reference, and the convex locator
with ray casting on random strictly convex polygons.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2192 · Point in Polygon](https://cses.fi/problemset/task/2192) | Geometry | inside / outside / boundary |
| [Codeforces 166B · Polygons](https://codeforces.com/problemset/problem/166/B) | 2100 | every vertex of B strictly inside convex A, `O(log n)` each |

### Mix (with earlier topics)

The ray-casting test appears inside larger problems later in this phase: convex hulls (12.05) to decide which points
are enclosed, and half-plane intersection (12.08) to test feasibility. Revisit these problems from there.

## 8. Exercises

1. Follow the diagram: list the edges each ray crosses.
2. A ray passes exactly through a vertex where the polygon goes down and then up again (a "valley"). How many crossings
   does the half-open rule count there?
3. Why must the boundary check come before counting crossings?
4. What winding number does a figure-eight drawn once around each loop give for a point inside each loop?

<details>
<summary>Answers</summary>

1. From `(1, 3)`: both notch edges and the right side (3, inside); from `(4, 4)`: the notch edge `(8, 6)–(5, 2)` and
   the right side (2, outside); from `(6, 1)`: only the right side (1, inside).
2. Zero or two: both edges have their other endpoint above (or both below) — the ray touches the polygon without
   entering it, and the parity is unchanged either way.
3. A point on an edge may produce any parity depending on the edge's direction; boundary points must be reported
   separately.
4. `+1` in one loop and `−1` in the other: the two loops are traversed in opposite directions.

</details>

## References

- [cp-algorithms · Point location in convex polygon](https://cp-algorithms.com/geometry/point-in-convex-polygon.html)
- [Wikipedia · Point in polygon](https://en.wikipedia.org/wiki/Point_in_polygon)
- [cp-algorithms · Basic Geometry](https://cp-algorithms.com/geometry/basic-geometry.html)
