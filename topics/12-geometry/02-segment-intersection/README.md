# 12.02 · Segment intersection

> Do two segments touch? With integer endpoints the answer is exact: four orientation tests decide the proper crossing
> case, and an "is this endpoint on the other segment?" check handles touching and collinear overlap. The same
> building blocks give the intersection point, the overlap of collinear segments, and the distance between segments.

---

## 1. The idea

Let `o1 = orient(a, b, c)`, `o2 = orient(a, b, d)`, `o3 = orient(c, d, a)`, `o4 = orient(c, d, b)`.

| Case | Test |
|---|---|
| proper crossing (one interior point) | `o1 · o2 < 0` and `o3 · o4 < 0`: each segment has the other's endpoints on opposite sides |
| touching, or collinear overlap | some endpoint lies **on** the other segment: orientation `0` and inside the bounding box |
| otherwise | no common point |

![cases](images/cases.svg)

**Intersection point** of non-parallel segments: write `P(t) = a + t (b − a)`; the crossing is at
`t = cross(c − a, d − c) / cross(b − a, d − c)`. The parameter is a fraction of integers — keep it as one if the
answer must be exact, or convert to a double at the very end.

**Collinear overlap.** When all four orientations are zero, sort each segment's endpoints lexicographically (this is
monotone along a line); the overlap is `[max(starts), min(ends)]` if it is non-empty.

**Distance between segments.** Zero if they intersect; otherwise the minimum of the four endpoint-to-segment distances.
The distance from `p` to segment `ab` is to the nearer endpoint when the projection falls outside (a dot product is
`≤ 0`), and to the line otherwise.

```mermaid
flowchart TD
    A["segments ab, cd"] --> B["o1..o4 = four orientations"]
    B --> C{"o1·o2 < 0 and o3·o4 < 0?"}
    C -- yes --> D["proper crossing"]
    C -- no --> E{"an endpoint on the other segment?"}
    E -- yes --> F["touch / overlap"]
    E -- no --> G["no intersection"]
    D --> H["point: a + t(b − a), t = cross(c − a, d − c) / cross(b − a, d − c)"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| intersection test, point, overlap, distance | `O(1)` |
| does any pair among `n` segments intersect? (Shamos–Hoey sweep) | `O(n log n)` |
| all `k` intersections (Bentley–Ottmann) | `O((n + k) log n)` |
| horizontal × vertical segments, count intersections | sweep + Fenwick tree `O(n log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "do these two segments / walls / roads cross?" | the orientation test |
| a polyline that must not self-intersect | test non-adjacent edges (or a sweep for large `n`) |
| "closest distance between two moving or fixed segments" | segment distance |
| axis-parallel segments only | sweep line (01.08) with a Fenwick tree (07.02) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| many segments, any pair intersecting? | `O(n²)` pairs | sweep line with an ordered set (Shamos–Hoey) |
| only the intersection of two **lines** | segment checks are unnecessary | solve the 2×2 system directly |
| floating-point input | orientation becomes approximate | epsilon comparisons, or scale to integers |

## 5. Pitfalls

- Forgetting the collinear and touching cases (`o = 0`) — the strict sign test alone misses them.
- Degenerate segments (`a = b`): every orientation against them is zero; check the bounding box (or equality) too.
- Computing the intersection point with doubles before deciding **whether** the segments intersect.
- Overflow when the intersection numerator `cross(…) · coordinate` is formed in 64-bit for coordinates of `10⁹`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`segments.hpp`](../../../cpp/include/geometry/segments.hpp) | [`segments_test.cpp`](../../../cpp/tests/geometry/segments_test.cpp) |
| C# | [`Segments.cs`](../../../csharp/src/Algorithms/Geometry/Segments.cs) | [`SegmentsTests.cs`](../../../csharp/tests/Algorithms.Tests/Geometry/SegmentsTests.cs) |
| Java | [`Segments.java`](../../../java/src/main/java/algorithms/geometry/Segments.java) | [`SegmentsTest.java`](../../../java/src/test/java/algorithms/geometry/SegmentsTest.java) |

Implemented: `on_segment`, `segments_intersect`, `intersection_point`, `collinear_overlap`, `distance_to_segment` and
`segment_distance`. Tests compare the intersection test with an independent parametric solution in exact integer
fractions on 50 000 random pairs (tiny coordinates for many degenerate cases, large ones for overflow), check that the
returned point lies on both segments, and compare distances with dense sampling.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2190 · Line Segment Intersection](https://cses.fi/problemset/task/2190) | Geometry | the full test, including touching and overlap |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1740 · Intersection Points](https://cses.fi/problemset/task/1740) | Geometry | [01.08](../../01-core-techniques/08-sweep-line/README.md), [07.02](../../07-range-queries/02-fenwick-tree/README.md) | horizontal × vertical segments, sweep + Fenwick |
| [Codeforces 1036E · Covered Points](https://codeforces.com/problemset/problem/1036/E) | 2400 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md) | lattice points on segments by `gcd`, minus shared intersection points |

## 8. Exercises

1. Compute `o1..o4` for `a = (0, 0), b = (4, 3), c = (0, 3), d = (4, 0)` and decide.
2. Why is the strict test `o1·o2 < 0 && o3·o4 < 0` not enough on its own?
3. Where do `(0, 0)–(4, 4)` and `(0, 4)–(4, 0)` cross? Give `t` as a fraction.
4. How many lattice points lie on the segment `(1, 1)–(7, 10)`?

<details>
<summary>Answers</summary>

1. `o1 = +`, `o2 = −`, `o3 = −`, `o4 = +`: both products are negative — a proper crossing.
2. It misses every case with a zero orientation: an endpoint on the other segment, and collinear overlaps.
3. `t = cross((0, 4), (4, −4)) / cross((4, 4), (4, −4)) = −16 / −32 = 1/2`, the point `(2, 2)`.
4. `gcd(6, 9) + 1 = 4`: `(1, 1), (3, 4), (5, 7), (7, 10)`.

</details>

## References

- [cp-algorithms · Check if two segments intersect](https://cp-algorithms.com/geometry/check-segments-intersection.html)
- [cp-algorithms · Finding intersection of two segments](https://cp-algorithms.com/geometry/segments-intersection.html)
- CLRS, chapter 33.1 · Line-segment properties
