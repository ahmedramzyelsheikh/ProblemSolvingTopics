# 08.05 · Heavy-light decomposition

> Mark the child with the largest subtree as **heavy**; the heavy edges form vertex-disjoint chains. Lay the chains
> out consecutively, each subtree still contiguous. Any root path crosses at most `log₂ n` light edges, so any path
> splits into `O(log n)` ranges of one array — and a segment tree (07.03, 07.04) over that array answers path and
> subtree queries with updates in `O(log² n)`.

---

## 1. The idea

**Why `log n`.** If `c` is a light child of `v`, then `size(c) ≤ size(v) / 2`. Walking up from any vertex, each light
edge at least doubles the subtree size, so there are at most `log₂ n` of them.

**Layout.** Visit each chain from its head down, assigning consecutive positions, and push the light children as new
heads. The heavy child always gets `pos[v] + 1`; light subtrees follow later, so the subtree of `v` is still
`[pos[v], pos[v] + size[v])`.

```
path(u, v):
    while head[u] != head[v]:
        if depth[head[u]] < depth[head[v]]: swap(u, v)
        take range [pos[head[u]], pos[u]];  u = parent[head[u]]
    take range between u and v on the common chain       (skip the top one for edge values)
```

![chains](images/chains.svg)

**Edge values.** Store an edge's value at its deeper endpoint; a path query then excludes the LCA (the "edges only"
flag).

**Order matters.** For non-commutative aggregates (composition of functions) collect the `u`-side ranges top-down
reversed and the `v`-side ranges in order, then combine.

```mermaid
flowchart TD
    A["path / subtree queries with updates"] --> B["sizes, heavy child"]
    B --> C["chains laid out consecutively"]
    C --> D["segment tree / lazy tree over positions"]
    D --> E["path = O(log n) ranges: O(log² n)"]
    D --> F["subtree = one range: O(log n)"]
    C --> G["LCA by climbing chains: O(log n)"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| build | `O(n)` |
| LCA | `O(log n)` |
| path query / range update | `O(log n)` ranges × `O(log n)` per range |
| subtree query / update | `O(log n)` |
| point update | `O(log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| path sum / max with point updates | HLD + segment tree |
| "assign on a path", "add on a subtree" | HLD + lazy propagation (07.04) |
| non-commutative path aggregates | HLD with ordered combination |
| LCA without extra memory | climb heads |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| static tree, path max / min | updates are not needed | binary lifting with aggregates (08.01) |
| only subtree queries | chains are unnecessary | Euler tour + Fenwick (04.04, 07.02) |
| only root-to-vertex sums with updates | — | Euler tour + range-add Fenwick |
| the tree itself changes (link / cut) | HLD is static | link-cut tree (phase 8, part 2) |

## 5. Pitfalls

- Recursive `dfs_size` / `dfs_hld` on a path of `10⁵` vertices: compute sizes and positions iteratively.
- Laying out light children before the heavy child: chains stop being contiguous.
- Comparing `depth[u]` instead of `depth[head[u]]` while climbing.
- Edge values: forgetting to skip the LCA's position on the final chain.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`heavy_light.hpp`](../../../cpp/include/advanced_trees/heavy_light.hpp) | [`heavy_light_test.cpp`](../../../cpp/tests/advanced_trees/heavy_light_test.cpp) |
| C# | [`HeavyLight.cs`](../../../csharp/src/Algorithms/AdvancedTrees/HeavyLight.cs) | [`HeavyLightTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/HeavyLightTests.cs) |
| Java | [`HeavyLight.java`](../../../java/src/main/java/algorithms/advancedtrees/HeavyLight.java), [`PathQueries.java`](../../../java/src/main/java/algorithms/advancedtrees/PathQueries.java) | [`HeavyLightTest.java`](../../../java/src/test/java/algorithms/advancedtrees/HeavyLightTest.java) |

Implemented: `HeavyLight` (iterative layout, `lca`, `path_segments` with an edges-only flag, `subtree_range`) and
`PathQueries` (point set, path sum, path max, subtree sum over a bottom-up segment tree). Tests check that segments
cover exactly the path, that their number is at most `2 · bit_width(n)`, that subtree ranges are contiguous, and all
queries against brute force with random updates.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2134 · Path Queries II](https://cses.fi/problemset/task/2134) | Tree Algorithms | path maximum with point updates |
| [CSES 1138 · Path Queries](https://cses.fi/problemset/task/1138) | Tree Algorithms | root-path sums with point updates |
| [Library Checker vertex_add_path_sum · Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) | tree | path sums |
| [Library Checker vertex_add_subtree_sum · Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) | tree | subtree ranges from the same layout |
| [Codeforces 165D · Beard Graph](https://codeforces.com/problemset/problem/165/D) | 2100 | edge values, "all edges black" on a path |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker vertex_set_path_composite · Vertex Set Path Composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) | tree | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md), [07.03](../../07-range-queries/03-segment-tree/README.md) | non-commutative path aggregate |
| [Codeforces 343D · Water Tree](https://codeforces.com/problemset/problem/343/D) | 2100 | [07.04](../../07-range-queries/04-lazy-propagation/README.md) | subtree assign, root-path assign |
| [Codeforces 1555F · Good Graph](https://codeforces.com/problemset/problem/1555/F) | 2700 | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md), [07.04](../../07-range-queries/04-lazy-propagation/README.md) | offline spanning forest, cover cycle paths |

## 8. Exercises

1. In the diagram, list the chains and check the subtree range of vertex 1.
2. Prove that a light child has at most half of its parent's subtree.
3. How do you store and query edge weights on paths?
4. Why can the layout push light children onto a stack and still keep subtrees contiguous?

<details>
<summary>Answers</summary>

1. Chains `0-1-4-9-12`, `8`, `5`, `3-7`, `2-6-10`, `11`. Subtree of 1 has size 6 and occupies positions `[1, 7)`:
   `1, 4, 9, 12, 8, 5`.
2. The heavy child is at least as large as the light child `c`, and both fit inside `v`'s subtree:
   `2 · size(c) ≤ size(c) + size(heavy) < size(v)`.
3. Put the weight of edge `(p, c)` at position `pos[c]`; on a path query, skip the position of the LCA on the last
   chain (`edges_only`).
4. Children pushed while walking a chain are popped (deepest first) only after the chain itself is finished, and
   each popped subtree is laid out completely before the next pop; so `v`'s chain part, then all light subtrees hanging
   below `v` on the chain, come before anything outside `v`'s subtree.

</details>

## References

- [cp-algorithms · Heavy-light decomposition](https://cp-algorithms.com/graph/hld.html)
- [USACO Guide · Heavy-Light Decomposition](https://usaco.guide/plat/hld)
- [Codeforces · Easiest HLD with subtree queries](https://codeforces.com/blog/entry/53170)
