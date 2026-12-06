# 12.09 · Circles

> Circles bring square roots and therefore floating point into geometry. The core operations — where a circle meets a
> line or another circle, the circle through three points — are short formulas that reduce to a right triangle. On top
> of them sits the **minimum enclosing circle**: the smallest circle containing all points, found by Welzl's
> randomised incremental algorithm in expected `O(n)` time.

---

## 1. The idea

**Circle and line.** Project the centre onto the line to get the foot `F` and the distance `d`. If `d > r` there is no
intersection; if `d = r` the line is tangent at `F`; otherwise the two points are `F ± u·√(r² − d²)` with `u` the unit
direction of the line.

**Two circles.** With centres `d` apart, the common chord crosses the centre line at distance
`x = (d² + r₁² − r₂²) / 2d` from the first centre, and the points are `h = √(r₁² − x²)` away on both sides. No
intersection when `d > r₁ + r₂` (apart) or `d < |r₁ − r₂|` (one inside the other); identical circles have infinitely
many.

**Circumcircle.** The centre is equidistant from the three points — the intersection of two perpendicular bisectors,
`centre = a + (ac.y·|ab|² − ab.y·|ac|², ab.x·|ac|² − ac.x·|ab|²) / (2·ab × ac)`. Collinear points have none.

**Minimum enclosing circle (Welzl).** Shuffle the points. Keep the best circle for the points seen so far; when a new
point is outside, it must lie on the new circle's boundary — rebuild with it fixed, and if another earlier point falls
outside, fix that one too; with two points fixed, a third outside point determines the circle through all three.
Because a random point lies on the final boundary with probability `≤ 3/i`, the expected work is `O(n)`.

![circles](images/circles.svg)

| Operation | Result |
|---|---|
| circle ∩ line | 0, 1 or 2 points from the foot of the perpendicular |
| circle ∩ circle | 0, 1, 2 points (or infinitely many) from the chord |
| circumcircle | centre from bisectors; none for collinear points |
| minimum enclosing circle | Welzl, defined by 2 or 3 boundary points |
| area of two intersecting circles | two circular segments `r²(θ − sin θ)/2` |

```mermaid
flowchart TD
    A["shuffle the points; circle = point 0, r = 0"] --> B["point i outside?"]
    B -- no --> B
    B -- yes --> C["circle = point i; for j < i: outside → circle on diameter i, j"]
    C --> D["for k < j: outside → circumcircle(i, j, k)"]
    D --> B
```

## 2. Complexity

| Operation | Time |
|---|---|
| intersections, circumcircle | `O(1)` |
| minimum enclosing circle (Welzl, shuffled) | `O(n)` expected |
| minimum enclosing circle (all pairs and triples) | `O(n⁴)` |

## 3. When to use

| Signal | Use |
|---|---|
| "smallest circle / tower range covering all points" | minimum enclosing circle |
| "where do these two ranges overlap?" | circle ∩ circle |
| "at most `k` points can be covered by a circle of radius `r`" | candidate centres from pairs of points at distance `≤ 2r` |
| polygon with all vertices on a circle | circumcircle of any three vertices |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the decision has an exact integer answer (e.g. is a point inside a circle with integer data) | `sqrt` is unnecessary | compare squared distances in integers |
| largest circle **inside** a polygon | the enclosing circle is the opposite question | binary search + half-plane intersection (12.08) |
| huge coordinates and tiny radii | catastrophic cancellation | translate near the origin first, use `long double` |

## 5. Pitfalls

- Comparing floating-point distances without an epsilon (tangency becomes "0 or 2 points" at random).
- `sqrt` of a slightly negative number from rounding — clamp `h² ≥ 0` after the tolerance check.
- Not shuffling the input to Welzl's algorithm: adversarial orders make it `O(n³)`.
- Treating identical circles like tangent ones.
- Computing intersection points with absolute coordinates `10⁹` apart from radius `1`: shift to the first centre.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`circles.hpp`](../../../cpp/include/geometry/circles.hpp) | [`circles_test.cpp`](../../../cpp/tests/geometry/circles_test.cpp) |
| C# | [`Circles.cs`](../../../csharp/src/Algorithms/Geometry/Circles.cs) | [`CirclesTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/CirclesTests.cs) |
| Java | [`Circles.java`](../../../java/src/main/java/algorithms/geometry/Circles.java) | [`CirclesTest.java`](../../../java/src/test/java/algorithms/geometry/CirclesTest.java) |

Implemented: `Circle`, `circle_line_intersection`, `circle_circle_intersection`, `circumcircle` and
`minimum_enclosing_circle` (Welzl). Tests check the counts of intersection points against distance comparisons and that
every returned point lies on both curves (2 000 random cases), and compare the enclosing circle with every circle
through 2 or 3 of the points.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1401 · Circle and Rectangle Overlapping](https://leetcode.com/problems/circle-and-rectangle-overlapping/) | Medium | closest point of the rectangle to the centre |
| [Library Checker minimum_enclosing_circle · Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) | geo | Welzl |
| [LeetCode 1453 · Maximum Number of Darts Inside of a Circular Dartboard](https://leetcode.com/problems/maximum-number-of-darts-inside-of-a-circular-dartboard/) | Hard | candidate centres from circle ∩ circle |
| [Codeforces 935C · Fifa and Fafa](https://codeforces.com/problemset/problem/935/C) | 1600 | the largest circle inside one circle avoiding a point |
| [Codeforces 600D · Area of Two Circles' Intersection](https://codeforces.com/problemset/problem/600/D) | 2000 | two circular segments, `long double` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1C · Ancient Berland Circus](https://codeforces.com/problemset/problem/1/C) | 2100 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | circumcircle, then a real-valued `gcd` of the central angles |

## 8. Exercises

1. Where does the line `y = 3` meet the circle of radius 5 around the origin?
2. Two circles of radius 5 have centres `(0, 0)` and `(8, 0)`. Find their intersection points.
3. Why does the minimum enclosing circle always have 2 or 3 points on its boundary?
4. Why is the expected running time of Welzl's algorithm linear?

<details>
<summary>Answers</summary>

1. The foot is `(0, 3)`, `d = 3`, `√(25 − 9) = 4`: the points `(±4, 3)`.
2. `x = (64 + 25 − 25) / 16 = 4`, `h = √(25 − 16) = 3`: `(4, 3)` and `(4, −3)`.
3. With fewer boundary points the circle could shrink (or move and shrink) while still containing all points; a circle
   is fixed by 2 diametrically opposite points or by 3 points not on a semicircle.
4. Processing the points in random order, the `i`-th point changes the circle only if it is one of the at most 3
   points that define the circle of the first `i` points — probability `≤ 3/i` — and then the rebuild costs `O(i)`;
   the sum `Σ (3/i)·O(i)` is `O(n)` (the same argument applies to the inner loops).

</details>

## References

- [cp-algorithms · Circle-Line Intersection](https://cp-algorithms.com/geometry/circle-line-intersection.html)
- [cp-algorithms · Circle-Circle Intersection](https://cp-algorithms.com/geometry/circle-circle-intersection.html)
- [Wikipedia · Smallest-circle problem](https://en.wikipedia.org/wiki/Smallest-circle_problem)
