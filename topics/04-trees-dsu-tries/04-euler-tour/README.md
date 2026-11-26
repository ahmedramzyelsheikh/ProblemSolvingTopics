# 04.04 · Euler tour and subtree ranges

> Write the vertices down in the order a DFS first enters them. Every subtree then occupies one contiguous block of that
> list, from the entry time `tin[v]` to the exit time `tout[v]`. Subtree questions become array-range questions, and
> "is `u` an ancestor of `v`?" becomes two comparisons.

---

## 1. The idea

During a preorder walk give each vertex the next free index: `tin[v]`. When the walk leaves `v`, the last index used
inside its subtree is `tout[v] = tin[v] + size(v) − 1`. Because the walk finishes a whole subtree before moving to a
sibling, the subtree of `v` is exactly `order[tin[v] .. tout[v]]`.

![ranges](images/subtree-ranges.svg)

| Question | Answer with the tour |
|---|---|
| is `u` an ancestor of `v` (or `v` itself)? | `tin[u] ≤ tin[v] && tout[v] ≤ tout[u]` |
| sum / count / XOR over the subtree of `v` (static values) | prefix sums over `order`: `prefix[tout+1] − prefix[tin]` |
| subtree values with point updates | Fenwick or segment tree over `order` (Phase 7) |
| add to a whole subtree | difference array or range-update tree over `order` |
| vertices at depth `d` inside the subtree of `v` | per-depth sorted `tin` lists + binary search |

**Two kinds of tours.** The tour above (each vertex once, `n` entries) is the one for subtree ranges. The **Euler
walk** records a vertex every time the walk passes through it (`2n − 1` entries); the minimum depth between the first
occurrences of `u` and `v` in it is their LCA, which Phase 8 uses with a sparse table.

```mermaid
flowchart TD
    A["rooted tree"] --> B["preorder walk: tin[v] = next index"]
    B --> C["tout[v] = tin[v] + size(v) − 1"]
    C --> D["order[] = vertices by tin"]
    D --> E["subtree of v = order[tin[v] .. tout[v]]"]
    E --> F["static: prefix sums"]
    E --> G["dynamic: Fenwick / segment tree (Phase 7)"]
    C --> H["ancestor test: interval containment"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| compute `tin`, `tout`, `order` | `O(n)` |
| ancestor test | `O(1)` |
| all static subtree sums | `O(n)` |
| Euler walk of `2n − 1` entries | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "queries on the subtree of `v`" | flatten with the tour, answer as a range |
| "is `u` on the path from the root to `v`?" | ancestor test |
| "for each query, vertices in the subtree at depth `d`" | `tin` lists per depth + binary search |
| cut one edge and compare the two parts | the part below is one subtree range |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries on the **path** between `u` and `v` | a path is not one range | LCA (Phase 8), heavy-light decomposition (Phase 8) |
| the tree changes shape (links / cuts) | `tin` / `tout` become invalid | link-cut tree or offline methods (Phase 8, Phase 14) |
| one subtree aggregate per vertex, no queries | the tour adds nothing | a bottom-up pass in reverse preorder (04.01) |

## 5. Pitfalls

- Inclusive versus exclusive `tout`: decide whether the range is `[tin, tout]` or `[tin, tout)` and stick to it.
- Indexing a range structure by vertex id instead of by `tin` — every value must be stored at position `tin[v]`.
- The ancestor test counts `v` as its own ancestor; exclude it explicitly when needed.
- Recursive DFS depth on long chains; the implementation reuses the iterative rooting of 04.01.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`euler_tour.hpp`](../../../cpp/include/trees/euler_tour.hpp) | [`euler_tour_test.cpp`](../../../cpp/tests/trees/euler_tour_test.cpp) |
| C# | [`EulerTour.cs`](../../../csharp/src/Algorithms/Trees/EulerTour.cs) | [`EulerTourTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/EulerTourTests.cs) |
| Java | [`EulerTour.java`](../../../java/src/main/java/algorithms/trees/EulerTour.java) | [`EulerTourTest.java`](../../../java/src/test/java/algorithms/trees/EulerTourTest.java) |

Implemented: `euler_tour` (`tin`, `tout`, `order` from the iterative rooting), `is_ancestor`, `subtree_sums`,
`euler_walk` (`2n − 1` entries). Tests check every ancestor pair and every subtree sum against all-pairs distances on 150
random trees, and that consecutive walk entries are adjacent.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 1006E · Military Problem](https://codeforces.com/problemset/problem/1006/E) | 1600 | `k`-th vertex of the subtree = `order[tin + k − 1]` |
| [Codeforces 1328E · Tree Queries](https://codeforces.com/problemset/problem/1328/E) | 1900 | ancestor tests against the deepest query vertex |
| [LeetCode 2322 · Minimum Score After Removals on a Tree](https://leetcode.com/problems/minimum-score-after-removals-on-a-tree/) | Hard | subtree XORs + ancestor tests for two cut edges |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1519 · Number of Nodes in the Sub-Tree With the Same Label](https://leetcode.com/problems/number-of-nodes-in-the-sub-tree-with-the-same-label/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | per-letter prefix counts over `order` |
| [Codeforces 570D · Tree Requests](https://codeforces.com/problemset/problem/570/D) | 2200 | [01.02](../../01-core-techniques/02-binary-search/README.md), [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | per-depth `tin` lists, binary search, letter-parity masks |

## 8. Exercises

1. In the tree of the picture, what are `tin[2]` and `tout[2]`? Is `4` an ancestor of `6`?
2. How many entries does the Euler walk of a tree with `n` vertices have, and why?
3. Values change one vertex at a time and you must report subtree sums. What do you add to this topic?
4. Why can't `tin` / `tout` alone answer "sum of values on the path from `u` to `v`"?

<details>
<summary>Answers</summary>

1. `tin[2] = 5`, `tout[2] = 6`; yes, `[4, 4]` lies inside `[3, 4]`.
2. `2n − 1`: the walk starts at the root and records one vertex for each of the `2(n − 1)` edge traversals (down and
   back up).
3. A Fenwick tree over the `order` array (Phase 7): point update at `tin[v]`, range sum over `[tin, tout]`.
4. A path goes up to the lowest common ancestor and down again, which is not a contiguous range of `order`; you need
   LCA (Phase 8).

</details>

## References

- [USACO Guide · Euler Tour Technique](https://usaco.guide/gold/tree-euler)
- [cp-algorithms · Lowest Common Ancestor (Euler walk)](https://cp-algorithms.com/graph/lca.html)
