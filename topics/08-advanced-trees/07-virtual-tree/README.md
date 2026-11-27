# 08.07 · Virtual tree (auxiliary tree)

> A query names `k` important vertices of a huge tree. Everything interesting happens at those vertices and at the
> points where their paths branch — the LCAs. Sort the keys by DFS entry time, add the LCA of every adjacent pair, and
> connect each vertex to its nearest kept ancestor: a tree of at most `2k − 1` vertices that preserves all branching,
> built in `O(k log n)`. Run any per-query algorithm on it instead of on the `n`-vertex tree.

---

## 1. The idea

**Why adjacent pairs suffice.** In DFS order, the LCA of any two keys equals the LCA of some *adjacent* pair between
them (the shallowest one). So `keys ∪ {lca(sᵢ, sᵢ₊₁)}` is closed under LCA.

```
build(keys):
    sort keys by tin; append lca(s[i], s[i + 1]) for all i; sort by tin, deduplicate
    stack = []
    for v in order:
        while stack top is not an ancestor of v: pop
        parent_virtual[v] = stack top (or none);  push v
```

![virtual tree](images/keys-and-lcas.svg)

A virtual edge `p → v` stands for the real path between them; its length is `depth[v] − depth[p]`, and any path
aggregate (minimum edge, sum) comes from binary lifting (08.01). Ancestor tests use `tin`/`tout` from the Euler tour
(04.04).

**Typical uses.** Many queries, each with its own set of vertices, `Σ k ≤ 2 · 10⁵`: minimal subtree connecting the
keys (Steiner tree), the minimum number of vertices to cut to separate them, multi-source searches restricted to the
keys.

```mermaid
flowchart TD
    A["each query: a set of k important vertices"] --> B["sort by DFS entry time"]
    B --> C["add LCA of adjacent pairs"]
    C --> D["stack of ancestors gives virtual parents"]
    D --> E["≤ 2k − 1 vertices, edges = compressed paths"]
    E --> F["run the per-query algorithm in O(k log n)"]
```

## 2. Complexity

| Step | Cost |
|---|---|
| preprocessing (Euler tour + LCA) | `O(n log n)` once |
| build for `k` keys | `O(k log k + k log n)` |
| size | `≤ 2k − 1` vertices |
| all queries | `O(Σ k · log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| many queries, each names a few vertices, `Σ k` bounded | virtual tree per query |
| minimal subtree / Steiner tree of a vertex set | sum of virtual edge lengths |
| "cut vertices so that marked vertices are separated" | greedy on the virtual tree |
| per-colour processing where each colour has few vertices | one virtual tree per colour |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| one query with all vertices | the virtual tree is the whole tree | work on the tree directly |
| queries ask about all pairs of vertices | — | centroid decomposition (08.06) |
| the per-query algorithm needs vertices that are not keys or LCAs | they were compressed away | keep extra vertices as keys |

## 5. Pitfalls

- Sorting by vertex id instead of entry time.
- Forgetting to deduplicate after adding the LCAs (adjacent pairs repeat LCAs).
- Resetting per-query arrays with `memset` over `n`: reset only the `≤ 2k` vertices you touched.
- Virtual edges stand for whole paths: lengths and path aggregates must come from the original tree.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`virtual_tree.hpp`](../../../cpp/include/advanced_trees/virtual_tree.hpp) | [`virtual_tree_test.cpp`](../../../cpp/tests/advanced_trees/virtual_tree_test.cpp) |
| C# | [`VirtualTree.cs`](../../../csharp/src/Algorithms/AdvancedTrees/VirtualTree.cs) | [`VirtualTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/VirtualTreeTests.cs) |
| Java | [`VirtualTreeBuilder.java`](../../../java/src/main/java/algorithms/advancedtrees/VirtualTreeBuilder.java) | [`VirtualTreeTest.java`](../../../java/src/test/java/algorithms/advancedtrees/VirtualTreeTest.java) |

Implemented: `VirtualTreeBuilder(adjacency, root)` with `build(keys)` (vertices in DFS order and virtual parent
indices) and `steiner_edges(keys)`. Tests compare the vertex set with "keys plus all pairwise LCAs", every virtual
parent with the nearest kept ancestor, and the Steiner size with the union of key-to-top paths.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 613D · Kingdom and its Cities](https://codeforces.com/problemset/problem/613/D) | 2800 | greedy cuts on the virtual tree |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1702G2 · Passable Paths (hard version)](https://codeforces.com/problemset/problem/1702/G2) | 2000 | [08.01](../01-lca-and-binary-lifting/README.md) | is the key set one path? |
| [Codeforces 1681F · Unique Occurrences](https://codeforces.com/problemset/problem/1681/F) | 2300 | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | one virtual tree per edge colour, component sizes |
| [Codeforces 1320E · Treeland and Viruses](https://codeforces.com/problemset/problem/1320/E) | 3000 | [06.01](../../06-graph-algorithms/01-dijkstra/README.md) | multi-source Dijkstra on the virtual tree |

## 8. Exercises

1. Prove that the virtual tree has at most `2k − 1` vertices.
2. For the diagram's keys, list the virtual vertices in DFS order and their virtual parents.
3. How do you get the number of edges of the minimal subtree connecting the keys?
4. Why must per-query arrays be reset only on the virtual vertices?

<details>
<summary>Answers</summary>

1. `k` keys plus `k − 1` adjacent-pair LCAs.
2. `0, 1, 3, 7, 6, 14, 10, 11, 13` with parents `−, 0, 1, 3, 3, 1, 0, 10, 10`.
3. Sum over virtual edges of `depth[v] − depth[parent]`; equivalently, half the sum of `dist(sᵢ, sᵢ₊₁)` over the
   cyclic DFS order of the keys.
4. Resetting `n` entries per query costs `O(n · q)`, which is exactly what the virtual tree was meant to avoid.

</details>

## References

- [cp-algorithms · Lowest Common Ancestor (Euler tour + sparse table)](https://cp-algorithms.com/graph/lca.html)
- [Codeforces · Tutorial on Virtual/Auxiliary Trees](https://codeforces.com/blog/entry/76955)
- [OI Wiki · Virtual tree (虚树)](https://oi-wiki.org/graph/virtual-tree/)
