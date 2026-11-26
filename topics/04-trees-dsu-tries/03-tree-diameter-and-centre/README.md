# 04.03 · Tree diameter and centre

> The **diameter** is the longest path in a tree. With non-negative edge weights it takes two searches: the vertex
> farthest from anywhere is an endpoint of some diameter, and the vertex farthest from it is the other endpoint. The
> same two searches give every vertex's **eccentricity** (its farthest distance), and the vertex minimising it — the
> **centre** — sits in the middle of the diameter.

---

## 1. The idea

**Two searches.** Run a search (DFS or BFS, accumulating edge weights) from any vertex `s`; let `a` be the farthest
vertex. Search again from `a`; the farthest vertex `b` gives the diameter `dist(a, b)`, and the parent pointers of the
second search give the path.

Why `a` is an endpoint: suppose a diameter is `u – v`. The path from `s` to `a` must meet the path `u – v`; if `a` were
not as far from that meeting point as `u` or `v`, then `s` would reach `u` or `v` farther than `a`. The argument needs
**non-negative** weights.

![diameter](images/two-searches.svg)

**Eccentricity.** For every vertex `v`, the farthest vertex is one of the two diameter endpoints, so
`ecc(v) = max(dist(a, v), dist(b, v))` — three searches in total for all vertices.

**Centre.** The centre minimises the eccentricity. In an unweighted tree it is the middle vertex of a diameter (two
adjacent middle vertices when the diameter has odd length), and `radius = ⌈diameter / 2⌉`. A second way: remove all
leaves repeatedly; the last one or two vertices are the centre.

![peeling](images/peeling-leaves.svg)

**The DP view.** Rooted at any vertex, the longest path through `v` uses the two longest downward chains from `v`:
`best = max over v of (down₁(v) + down₂(v))`. This is the form used for binary trees (LeetCode 543, 124) and when
vertices have weights.

```mermaid
flowchart TD
    A["tree with non-negative weights"] --> B["search from any vertex s"]
    B --> C["a = farthest from s"]
    C --> D["search from a (keep parents)"]
    D --> E["b = farthest from a; diameter = dist(a, b)"]
    E --> F["path: follow parents from b"]
    E --> G["search from b: ecc(v) = max(dist_a, dist_b)"]
    F --> H["centre = middle of the path"]
```

## 2. Complexity

| Task | Time |
|---|---|
| diameter (two searches) | `O(n)` |
| all eccentricities | `O(n)` (three searches) |
| centre by peeling leaves | `O(n)` |
| diameter by DP over a rooted tree | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "longest path", "maximum distance between two vertices" | diameter |
| "for each vertex, the distance to the farthest vertex" | eccentricities from the two endpoints |
| "choose a root minimising the height", "minimum height trees" | centre |
| "minimise the maximum distance to a set of marked vertices" | diameter of the marked vertices |
| binary tree "longest path / maximum path sum" | two-longest-chains DP |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| negative edge weights | the farthest vertex need not be an endpoint | DP with the two best chains (still `O(n)`) |
| the graph has cycles | longest simple path is NP-hard in general | only DAG longest paths are easy (Phase 9) |
| sum of distances to all vertices for every root | eccentricity is a max, not a sum | rerooting DP (Phase 8) |
| distances between many arbitrary pairs | one search per pair is too slow | LCA with depths (Phase 8) |

## 5. Pitfalls

- Using `int` distances with weights up to `10⁹` on `2 · 10⁵` edges — use 64-bit.
- Reporting the diameter in vertices instead of edges (or the reverse); read the statement.
- `n = 1`: diameter 0, the single vertex is the centre.
- Recursive DFS depth on a path; the implementation is iterative.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`diameter.hpp`](../../../cpp/include/trees/diameter.hpp) | [`diameter_test.cpp`](../../../cpp/tests/trees/diameter_test.cpp) |
| C# | [`TreeDiameter.cs`](../../../csharp/src/Algorithms/Trees/TreeDiameter.cs) | [`TreeDiameterTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/TreeDiameterTests.cs) |
| Java | [`TreeDiameter.java`](../../../java/src/main/java/algorithms/trees/TreeDiameter.java) | [`TreeDiameterTest.java`](../../../java/src/test/java/algorithms/trees/TreeDiameterTest.java) |

Implemented: `distances_from` (weighted, iterative), `tree_diameter` (length and path), `eccentricities`,
`tree_centers` (leaf peeling), `unit_weights`. Tests compare with all-pairs distances on 200 random trees (diameter,
path validity, every eccentricity, the set of centres).

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 543 · Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/) | Easy | two longest chains per node |
| [CSES 1131 · Tree Diameter](https://cses.fi/problemset/task/1131) | Tree Algorithms | two searches |
| [CSES 1132 · Tree Distances I](https://cses.fi/problemset/task/1132) | Tree Algorithms | eccentricities from the diameter endpoints |
| [LeetCode 310 · Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/) | Medium | centre by peeling leaves |
| [LeetCode 124 · Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | Hard | DP with negative values |
| [LeetCode 2246 · Longest Path With Different Adjacent Characters](https://leetcode.com/problems/longest-path-with-different-adjacent-characters/) | Hard | two best chains with a filter |
| [Codeforces 1881F · Minimum Maximum Distance](https://codeforces.com/problemset/problem/1881/F) | 1700 | diameter of the marked vertices |
| [Codeforces 337D · Book of Evil](https://codeforces.com/problemset/problem/337/D) | 2000 | two farthest marked vertices bound every distance |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1805D · A Wide, Wide Graph](https://codeforces.com/problemset/problem/1805/D) | 1800 | [01.01](../../01-core-techniques/01-sorting/README.md) | sort eccentricities, count vertices that stay connected |
| [LeetCode 1617 · Count Subtrees With Max Distance Between Cities](https://leetcode.com/problems/count-subtrees-with-max-distance-between-cities/) | Hard | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | every subset as a bitmask, diameter of each subtree |
| [Codeforces 911F · Tree Destruction](https://codeforces.com/problemset/problem/911/F) | 2400 | [01.09](../../01-core-techniques/09-greedy/README.md) | greedy: remove off-diameter vertices pairing with the farther endpoint |

## 8. Exercises

1. What are the diameter and the centre of a path with `n` vertices?
2. Show a tree with a negative edge where "farthest from 0, then farthest from that" gives the wrong diameter.
3. A star has `n` leaves. What are its diameter, radius and centre?
4. Prove that in an unweighted tree `radius = ⌈diameter / 2⌉`.

<details>
<summary>Answers</summary>

1. Diameter `n − 1`; one centre (the middle vertex) when `n` is odd, two adjacent centres when `n` is even.
2. Path `0 –(1)– 1 –(−5)– 2 –(4)– 3`. From 0 the distances are `0, 1, −4, 0`, so `a = 1`. From 1 they are
   `1, 0, −5, −1`, so the method answers 1 — but the path `2 – 3` has length 4. With negative weights use the DP.
3. Diameter 2, radius 1, centre = the middle vertex.
4. The middle vertex of a diameter path reaches both ends within `⌈d/2⌉`, and any vertex farther than that from some
   vertex would extend a longer path; conversely no vertex can be closer than `⌈d/2⌉` to both ends of the diameter.

</details>

## References

- [cp-algorithms · Finding the diameter of a tree (via DFS)](https://cp-algorithms.com/graph/depth-first-search.html)
- [USACO Guide · Introduction to Tree Algorithms (diameter section)](https://usaco.guide/silver/intro-tree)
- [Wikipedia · Distance (graph theory): eccentricity, radius, diameter](https://en.wikipedia.org/wiki/Distance_(graph_theory))
