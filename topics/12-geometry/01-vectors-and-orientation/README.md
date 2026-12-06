# 12.01 · Vectors, products and orientation

> Almost every geometry algorithm reduces to two products of vectors. The **dot product** measures how much two
> vectors point the same way; the **cross product** is the signed area of the parallelogram they span, and its sign
> says whether a turn is left, right or straight. With integer coordinates these are exact — no epsilon, no rounding —
> which is why contest geometry keeps points as integers for as long as possible.

---

## 1. The idea

For `a = (a.x, a.y)` and `b = (b.x, b.y)`:

| Product | Formula | Meaning |
|---|---|---|
| dot `a · b` | `a.x·b.x + a.y·b.y` | `|a||b| cos θ`: `> 0` acute, `= 0` perpendicular, `< 0` obtuse |
| cross `a × b` | `a.x·b.y − a.y·b.x` | `|a||b| sin θ` = signed parallelogram area: `> 0` if `b` is counter-clockwise from `a` |
| `cross(a, b, c)` | `(b − a) × (c − a)` | twice the signed area of triangle `abc` |
| `|a|²` | `a · a` | squared length, exact |

![cross product](images/cross-product.svg)

**Orientation.** `orientation(a, b, c) = sign(cross(a, b, c))`: `+1` when `a → b → c` turns left, `−1` when it turns
right, `0` when the three points are collinear. Every later topic is built from this one test.

**Sorting by angle.** Comparing `atan2` values is inexact. Split the plane into halves (below the x-axis, then the
non-negative x-axis, then above, then the negative x-axis) and inside one half compare by the sign of the cross
product: `a` comes first when `a × b > 0`. This sorts by argument in `(−π, π]` exactly.

| Task | Formula |
|---|---|
| distance from `p` to the line `ab` | `|cross(a, b, p)| / |b − a|` |
| projection length of `p − a` on `ab` | `(p − a) · (b − a) / |b − a|` |
| angle between `a` and `b` | `atan2(a × b, a · b)` |
| rotate `a` by 90° counter-clockwise | `(−a.y, a.x)` |
| are `a`, `b` parallel? | `a × b = 0` |

```mermaid
flowchart TD
    A["three points a, b, c"] --> B["v = cross(b − a, c − a)"]
    B --> C{"sign of v"}
    C -- "> 0" --> D["left turn / counter-clockwise"]
    C -- "< 0" --> E["right turn / clockwise"]
    C -- "= 0" --> F["collinear: use dot products to order them"]
```

## 2. Complexity

Every primitive is `O(1)`; sorting `n` points by angle is `O(n log n)`.

| Coordinates up to | Cross product up to | Type |
|---|---|---|
| `10⁴` | `2 · 10⁸` | `int` is enough |
| `10⁹` | `4 · 10¹⁸` | `long long` (just fits) |
| `10⁹`, products of cross products | `10³⁶` | `__int128` or a careful rearrangement |

## 3. When to use

| Signal | Use |
|---|---|
| "is the point left / right / on the line?" | orientation |
| "are three points collinear?" | `cross = 0` |
| angular order around a point, sweeping a ray | sort by argument |
| areas, signed or unsigned | cross product |
| perpendicularity, projections | dot product |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| comparing angles with `atan2` | rounding makes equal angles unequal | exact half-plane + cross comparison |
| non-integer input (reals with decimals) | exactness is gone | scale to integers if the precision is fixed, else doubles with an epsilon |
| many points on a line and you need the slope as a key | doubles are not hashable reliably | reduced fraction `(dx, dy) / gcd` with a sign convention (03.01) |

## 5. Pitfalls

- Overflow: coordinates of `10⁹` give cross products of `4 · 10¹⁸` — use 64-bit, and do not multiply two cross
  products without 128-bit.
- Mixing up `cross(a, b)` and `cross(b, a)` — the sign flips.
- Using floating point for a predicate that has an exact integer answer.
- Sorting by angle with a comparator that is not a strict weak ordering (cross product alone over the whole plane is
  not transitive).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`point.hpp`](../../../cpp/include/geometry/point.hpp) | [`point_test.cpp`](../../../cpp/tests/geometry/point_test.cpp) |
| C# | [`Point.cs`](../../../csharp/src/Algorithms/Geometry/Point.cs) | [`PointTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/PointTests.cs) |
| Java | [`Point.java`](../../../java/src/main/java/algorithms/geometry/Point.java), [`Vectors.java`](../../../java/src/main/java/algorithms/geometry/Vectors.java) | [`VectorsTest.java`](../../../java/src/test/java/algorithms/geometry/VectorsTest.java) |

Implemented: `Point` (integer coordinates, `+ − *`, lexicographic order, used by the whole phase), `dot`, `cross`,
`norm2`, `orientation`, `sort_by_argument` and `distance_to_line`. Tests compare orientation with a floating-point
area on 20 000 random triples and the angular order with `atan2`.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2189 · Point Location Test](https://cses.fi/problemset/task/2189) | Geometry | orientation of a point and a line |
| [LeetCode 1232 · Check If It Is a Straight Line](https://leetcode.com/problems/check-if-it-is-a-straight-line/) | Easy | cross product with the first two points |
| [LeetCode 593 · Valid Square](https://leetcode.com/problems/valid-square/) | Medium | squared distances, dot products |
| [Library Checker sort_points_by_argument · Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | geo | exact angular sort |
| [Codeforces 961D · Pair Of Lines](https://codeforces.com/problemset/problem/961/D) | 2000 | the first three points fix a line, collinearity tests |
| [Codeforces 598C · Nearest vectors](https://codeforces.com/problemset/problem/598/C) | 2300 | sort by angle, compare neighbours exactly |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 149 · Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/) | Hard | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | reduced direction `(dx, dy) / gcd` as a hash key |
| [Codeforces 552D · Vanya and Triangles](https://codeforces.com/problemset/problem/552/D) | 1900 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | count collinear triples by direction |

## 8. Exercises

1. Compute `cross` and `dot` for `a = (4, 1)`, `b = (1, 3)` and say which way `b` lies from `a`.
2. Are `(1, 1)`, `(3, 7)`, `(−2, −8)` collinear?
3. Why is comparing by the cross product alone not a valid sort order for all angles?
4. How do you get the area of triangle `(0, 0), (6, 0), (2, 5)` without square roots?

<details>
<summary>Answers</summary>

1. `cross = 11` (counter-clockwise, `b` to the left), `dot = 7` (acute angle).
2. `cross((3, 7) − (1, 1), (−2, −8) − (1, 1)) = 2·(−9) − 6·(−3) = −18 + 18 = 0`: yes.
3. For vectors at 0°, 120° and 240°, each one is counter-clockwise (cross `> 0`) from the previous one **and** the
   first is counter-clockwise from the last: `a < b < c < a`. The relation is not transitive, so sorting breaks.
4. `|cross((6, 0), (2, 5))| / 2 = |30| / 2 = 15`.

</details>

## References

- [cp-algorithms · Basic Geometry](https://cp-algorithms.com/geometry/basic-geometry.html)
- [USACO Guide · Geometry Primitives](https://usaco.guide/plat/geo-pri)
- [cp-algorithms · Oriented area of a triangle](https://cp-algorithms.com/geometry/oriented-triangle-area.html)
