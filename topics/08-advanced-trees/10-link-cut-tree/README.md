# 08.10 · Link-cut tree

> A link-cut tree maintains a **forest that changes**: add an edge, remove an edge, re-root, ask for a path aggregate
> or an LCA — each in `O(log n)` amortised. It splits every tree into "preferred paths", stores each path as a splay
> tree (08.09) ordered by depth, and connects the splay trees with path-parent pointers. One primitive, `access(v)`,
> reorganises the paths so that the root-to-`v` path becomes a single splay tree.

---

## 1. The idea

Each node has two splay children and a parent pointer. If the node is a child of its parent in the splay tree, the
pointer is a splay edge; otherwise it is a **path-parent** pointer from the top of a preferred path to the vertex
above it. `is_root(x)` (of its splay tree) is "my parent does not list me as a child".

```
access(x):
    last = none
    for y = x; y; y = parent[y]:
        splay(y); right_child[y] = last; pull(y); last = y        deeper part becomes another path
    splay(x); return last                                          last = where the climb ended
make_root(x): access(x); flip the reversal tag of x               reverse the depth order of the path
find_root(x): access(x); walk to the leftmost node; splay it
link(u, v):   make_root(u); parent[u] = v                         only if not already connected
cut(u, v):    make_root(u); access(v); if left(v) == u and right(u) empty: detach
path(u, v):   make_root(u); access(v); read the aggregate at v
```

![operations](images/operations.svg)

**LCA.** With root `r`: `make_root(r); access(u);` then `access(v)` returns the last node where the climb from `v`
switched paths — the lowest common ancestor.

**Aggregates.** Each splay node keeps the sum (or max, or a composition) of its splay subtree; after `access(v)` with
`u` as root, `v`'s splay tree is exactly the path `u … v`. Reversal tags must be pushed before any rotation.

```mermaid
flowchart TD
    A["forest with link / cut and path queries"] --> B["preferred paths as splay trees by depth"]
    B --> C["access(v): root → v becomes one splay tree"]
    C --> D["make_root: access + reversal tag"]
    D --> E["link / cut / path aggregate / LCA"]
    E --> F["O(log n) amortised each"]
```

## 2. Complexity

| Operation | Amortised time |
|---|---|
| access | `O(log n)` |
| link, cut, make_root, find_root | `O(log n)` |
| path aggregate, point update, LCA | `O(log n)` |
| subtree aggregates | need "virtual subtree" sums (extra fields) |

## 3. When to use

| Signal | Use |
|---|---|
| edges added **and** removed online, connectivity in a forest | link-cut tree |
| path sums / maxima while the tree changes shape | link-cut tree with aggregates |
| dynamic MST / maintaining a spanning forest under insertions | LCT: replace the heaviest edge on the cycle |
| re-rooting a tree many times | `make_root` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the tree is static | heavy constant | HLD (08.05), binary lifting (08.01) |
| only edge insertions (connectivity) | — | DSU (04.05) |
| deletions known offline | — | DSU with rollback over a segment tree of time (04.06) |
| subtree queries dominate | LCT is path-oriented | Euler tour trees, or augment with virtual sums |

## 5. Pitfalls

- Pushing reversal tags only at `x` instead of along the whole splay path before rotating.
- Using `parent[p] == 0` as "root" in a link-cut tree: a path-parent pointer is not a splay edge; use `is_root`.
- Linking vertices that are already connected creates a cycle and corrupts the structure.
- `cut(u, v)` without checking that `u – v` is an edge.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`link_cut_tree.hpp`](../../../cpp/include/advanced_trees/link_cut_tree.hpp) | [`link_cut_tree_test.cpp`](../../../cpp/tests/advanced_trees/link_cut_tree_test.cpp) |
| C# | [`LinkCutTree.cs`](../../../csharp/src/Algorithms/AdvancedTrees/LinkCutTree.cs) | [`LinkCutTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/LinkCutTreeTests.cs) |
| Java | [`LinkCutTree.java`](../../../java/src/main/java/algorithms/advancedtrees/LinkCutTree.java) | [`LinkCutTreeTest.java`](../../../java/src/test/java/algorithms/advancedtrees/LinkCutTreeTest.java) |

Implemented: `LinkCutTree(values)` with `connected`, `link`, `cut` (returns whether the edge existed), `set`,
`path_sum` and `lca(root, u, v)`. Tests run random links, cuts, updates, path sums and LCAs with random roots
against an explicit forest searched by BFS.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker dynamic_tree_vertex_add_path_sum · Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | tree | link, cut, path sums |
| [Codeforces 1137F · Matches Are Not a Child's Play](https://codeforces.com/problemset/problem/1137/F) | 3400 | access colours whole root paths |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker dynamic_tree_vertex_set_path_composite · Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | tree | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | non-commutative aggregates with reversals |
| [Codeforces 1386C · Joker](https://codeforces.com/problemset/problem/1386/C) | 2800 | [01.04](../../01-core-techniques/04-two-pointers/README.md), [05.08](../../05-graph-traversal/08-bipartite-graphs/README.md) | two pointers, odd cycles via a spanning forest |
| [Codeforces 603E · Pastoral Oddities](https://codeforces.com/problemset/problem/603/E) | 3000 | [06.05](../../06-graph-algorithms/05-minimum-spanning-trees/README.md) | dynamic MST, edges as vertices |

## 8. Exercises

1. Why does `access(v)` followed by `access(w)` return the LCA of `v` and `w`?
2. How do you put weights on edges instead of vertices?
3. What does `make_root(x)` change in the represented tree, and what does it change in the splay trees?
4. How would you keep a minimum spanning forest while edges arrive online?

<details>
<summary>Answers</summary>

1. After `access(v)` the root-to-`v` path is preferred. Climbing from `w`, the last splay tree entered before reaching
   the root's path is where `w`'s path joins it — the deepest vertex shared by both root paths.
2. Create one extra node per edge carrying its weight and link `u – e – v`; vertex nodes carry the identity.
3. It re-roots the represented tree at `x`. In the splay tree of the root-to-`x` path it reverses the order (depths
   flip), done lazily with a reversal tag.
4. For a new edge `(u, v, w)`: if `u, v` are not connected, link. Otherwise find the maximum edge on the `u – v` path;
   if it is heavier than `w`, cut it and link the new edge.

</details>

## References

- [Wikipedia · Link/cut tree](https://en.wikipedia.org/wiki/Link/cut_tree)
- [OI Wiki · Link Cut Tree](https://oi-wiki.org/ds/lct/)
- [USACO Guide · Link Cut Tree](https://usaco.guide/adv/link-cut-tree)
