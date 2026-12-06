# 12.03 · Polygon area and Pick's theorem

> The area of any simple polygon is half the sum of the cross products of consecutive vertices — the **shoelace
> formula**, exact with integers and signed by the orientation of the vertex order. For polygons with lattice vertices,
> **Pick's theorem** ties that area to lattice points: `A = I + B/2 − 1`, where `B` (points on the boundary) comes from a
> `gcd` per edge, so `I` (points strictly inside) follows without visiting a single point.

---

## 1. The idea

**Shoelace.** `2A = Σ cross(p_i, p_{i+1})` (indices mod `n`). Each term is twice the signed area of the triangle
`(origin, p_i, p_{i+1})`; triangles outside the polygon are added once and subtracted once, so only the polygon remains.
The sign is `+` for counter-clockwise order and `−` for clockwise — a free orientation test for the whole polygon.

**Boundary points.** An edge with integer vector `(dx, dy)` contains `gcd(|dx|, |dy|) + 1` lattice points including both
ends; counting each vertex once, the boundary has `B = Σ gcd(|dx|, |dy|)`.

**Pick's theorem.** For a simple polygon with lattice vertices, `A = I + B/2 − 1`, so `I = (2A − B + 2) / 2` —
everything in integers.

![pick](images/pick.svg)

| Quantity | Formula |
|---|---|
| twice the signed area | `Σ x_i·y_{i+1} − x_{i+1}·y_i` |
| orientation of the polygon | sign of the signed area |
| lattice points on the boundary | `Σ gcd(|dx|, |dy|)` |
| lattice points strictly inside | `(2A − B + 2) / 2` |
| centroid | `(Σ (x_i + x_{i+1})·c_i / 6A, Σ (y_i + y_{i+1})·c_i / 6A)`, `c_i = cross(p_i, p_{i+1})` |

```mermaid
flowchart TD
    A["vertices p_0 .. p_{n−1} in order"] --> B["2A = Σ cross(p_i, p_{i+1})"]
    B --> C["sign: counter-clockwise or clockwise"]
    A --> D["B = Σ gcd(|dx|, |dy|) over edges"]
    B --> E["I = (|2A| − B + 2) / 2 (Pick)"]
    D --> E
```

## 2. Complexity

| Operation | Time |
|---|---|
| area, orientation, centroid | `O(n)` |
| boundary and interior lattice points | `O(n log C)` for the `gcd`s |

## 3. When to use

| Signal | Use |
|---|---|
| area of a polygon given by its vertices | shoelace |
| "is the vertex list clockwise?" | sign of the shoelace sum |
| "how many lattice points inside / on the polygon?" | Pick + `gcd` |
| area of a triangle from three points | `|cross(b − a, c − a)| / 2` |
| centre of mass of a plate | centroid formula |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| self-intersecting polygon | shoelace gives a signed sum of the pieces, not the area | split at intersections |
| non-lattice vertices | Pick does not apply | count by scanning rows with exact arithmetic |
| union of many rectangles | polygons overlap | sweep line with a segment tree (01.08, 07.04) |

## 5. Pitfalls

- Forgetting the closing edge `p_{n−1} → p_0`.
- Dividing by 2 too early and losing the half: keep `2A` as an integer.
- Using `B = Σ (gcd + 1)` — that counts vertices twice.
- Using Pick on a polygon whose vertices are not lattice points, or that is not simple.
- Overflow: `2A` for coordinates of `10⁹` with many vertices can exceed 64 bits only in pathological inputs, but each
  term already uses up to `2 · 10¹⁸`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`polygon_area.hpp`](../../../cpp/include/geometry/polygon_area.hpp) | [`polygon_area_test.cpp`](../../../cpp/tests/geometry/polygon_area_test.cpp) |
| C# | [`PolygonArea.cs`](../../../csharp/src/Algorithms/Geometry/PolygonArea.cs) | [`PolygonAreaTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/PolygonAreaTests.cs) |
| Java | [`PolygonArea.java`](../../../java/src/main/java/algorithms/geometry/PolygonArea.java) | [`PolygonAreaTest.java`](../../../java/src/test/java/algorithms/geometry/PolygonAreaTest.java) |

Implemented: `twice_signed_area`, `area`, `boundary_lattice_points`, `interior_lattice_points` and `centroid`. Tests
generate random simple (star-shaped) lattice polygons, count the lattice points on and inside them one by one, and
check both counts and Pick's identity; the centroid is compared with a fan of triangles.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2191 · Polygon Area](https://cses.fi/problemset/task/2191) | Geometry | shoelace, print `2A` |
| [CSES 2193 · Polygon Lattice Points](https://cses.fi/problemset/task/2193) | Geometry | `B` by `gcd`, `I` by Pick |
| [LeetCode 812 · Largest Triangle Area](https://leetcode.com/problems/largest-triangle-area/) | Easy | `|cross| / 2` over all triples |
| [LeetCode 223 · Rectangle Area](https://leetcode.com/problems/rectangle-area/) | Medium | two areas minus the overlap |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1030D · Vasya and Triangle](https://codeforces.com/problemset/problem/1030/D) | 1800 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | a right triangle of area `nm/k`: split `2nm/k` with `gcd` |

## 8. Exercises

1. Check the diagram: compute `2A` with the shoelace formula and verify Pick's theorem.
2. How many lattice points lie strictly inside the triangle `(0, 0), (10, 0), (0, 10)`?
3. Why is `B = Σ gcd(|dx|, |dy|)` and not `Σ (gcd + 1)`?
4. The shoelace sum of a polygon is `−24`. What do you know?

<details>
<summary>Answers</summary>

1. `2A = 0 + 26 + 13 + 11 + 0 = 50`; `B = 6`, `I = (50 − 6 + 2) / 2 = 23` — the 23 green points.
2. `2A = 100`, `B = 10 + 10 + 10 = 30`, `I = (100 − 30 + 2) / 2 = 36`.
3. Each edge's `gcd + 1` points include both endpoints; every vertex would be counted by two edges.
4. The area is 12 and the vertices are listed clockwise.

</details>

## References

- [cp-algorithms · Area of simple polygon](https://cp-algorithms.com/geometry/area-of-simple-polygon.html)
- [cp-algorithms · Pick's Theorem](https://cp-algorithms.com/geometry/picks-theorem.html)
- [Wikipedia · Shoelace formula](https://en.wikipedia.org/wiki/Shoelace_formula)
