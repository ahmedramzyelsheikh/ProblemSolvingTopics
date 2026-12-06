# Phase 12 · Geometry

Computational geometry in contests is mostly about **robust primitives**: the cross product decides orientation,
intersection and area exactly when coordinates are integers. This phase builds those primitives, then the classic
algorithms on top of them — polygons, convex hulls, rotating calipers, closest pairs, half-plane intersection and
circles — and keeps track of where floating point is unavoidable and how to live with it.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Vectors, products and orientation](01-vectors-and-orientation/README.md) | dot and cross products, orientation tests, sorting by angle, exact integer predicates |
| 02 | [Segment intersection](02-segment-intersection/README.md) | do two segments touch? where? distance from a point to a segment |
| 03 | [Polygon area and Pick's theorem](03-polygon-area-and-picks-theorem/README.md) | shoelace area, lattice points on the boundary and inside |
| 04 | [Point in polygon](04-point-in-polygon/README.md) | inside / boundary / outside in `O(n)`; in a convex polygon in `O(log n)` |
| 05 | [Convex hull](05-convex-hull/README.md) | Andrew's monotone chain in `O(n log n)`, collinear points, upper and lower hulls |
| 06 | [Rotating calipers](06-rotating-calipers/README.md) | diameter (farthest pair) and width of a point set in `O(n)` after the hull |
| 07 | [Closest pair of points](07-closest-pair/README.md) | the closest pair in `O(n log n)` by divide and conquer |
| 08 | [Half-plane intersection](08-half-plane-intersection/README.md) | the region satisfying many linear constraints, in `O(n log n)` |
| 09 | [Circles](09-circles/README.md) | circle–line and circle–circle intersection, circumcircles, minimum enclosing circle |

| Question | Primitive |
|---|---|
| which side of a line? | `cross(b − a, p − a)` (12.01) |
| do segments intersect? | four orientations + collinear overlap (12.02) |
| area, lattice points | shoelace, `gcd` on edges, Pick (12.03) |
| is a point inside? | ray casting / binary search on a convex polygon (12.04) |
| the outer boundary of a point set | convex hull (12.05) |
| farthest pair, width | rotating calipers on the hull (12.06) |
| nearest pair | divide and conquer (12.07) |
| feasible region of linear inequalities | half-plane intersection (12.08) |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
