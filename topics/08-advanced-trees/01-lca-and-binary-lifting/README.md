# 08.01 · LCA and binary lifting

> The lowest common ancestor of `u` and `v` is the deepest vertex that is an ancestor of both; every path in a rooted
> tree goes `u → lca → v`, so distances, path lengths and "the `k`-th vertex on a path" all reduce to it. Binary
> lifting stores the `2ʲ`-th ancestor of every vertex and answers each query in `O(log n)`; the same table jumps `k`
> steps in any functional graph.

---

## 1. The idea

**Jump table.** `up[0][v]` is the parent (the root points to itself) and `up[j][v] = up[j − 1][up[j − 1][v]]`.
Any `k` is a sum of powers of two, so the `k`-th ancestor takes one jump per set bit.

```
lca(u, v):
    if depth[u] < depth[v]: swap
    u = kth_ancestor(u, depth[u] − depth[v])          same depth now
    if u == v: return u
    for j from high to low:
        if up[j][u] != up[j][v]: u, v = up[j][u], up[j][v]
    return up[0][u]
```

![lifting](images/lifting-table.svg)

The loop keeps `u` and `v` strictly below the LCA, jumping whenever the jump stays below it; at the end they are its
two children.

**Derived queries.**

| Query | Formula |
|---|---|
| distance | `depth[u] + depth[v] − 2 · depth[lca]` |
| `k`-th vertex on the path `u → v` | `k ≤ depth[u] − depth[lca]` ? ancestor of `u` : ancestor of `v` from the other end |
| is `a` on the path `u → v`? | `dist(u, a) + dist(a, v) == dist(u, v)` |
| maximum edge on a path | store `max` of the jumped edges next to `up[j][v]` |

**Euler tour + sparse table.** In the walk of length `2n − 1` (04.04) the LCA of `u` and `v` is the shallowest
vertex between their first occurrences: `O(n log n)` build and `O(1)` per query with a sparse table (07.01).

**Functional graphs.** Every vertex has exactly one successor (06.11); the same doubling answers "where am I after
`k` steps" for `k` up to `10¹⁸` with `⌈log₂ k⌉` levels.

```mermaid
flowchart TD
    A["queries about paths in a static tree"] --> B{"need k-th ancestor / path aggregates?"}
    B -- yes --> C["binary lifting: O(n log n) table, O(log n) query"]
    B -- "only LCA, many queries" --> D["Euler tour + sparse table: O(1) query"]
    A --> E{"successor graph, k up to 10^18?"}
    E -- yes --> F["doubling table on next[]"]
```

## 2. Complexity

| Method | Build | Query | Memory |
|---|---|---|---|
| binary lifting | `O(n log n)` | `O(log n)` LCA, `k`-th ancestor | `n ⌈log₂ n⌉` |
| Euler tour + sparse table | `O(n log n)` | `O(1)` LCA | `2n log n` |
| successor doubling | `O(n log K)` | `O(log K)` | `n log K` |
| HLD (08.05) | `O(n)` | `O(log n)` LCA | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| distances between many pairs of vertices in a tree | LCA + depths |
| "`k`-th ancestor", "the vertex `k` steps along the path" | binary lifting |
| maximum / minimum edge on a path, static tree | lifting with an aggregate per jump |
| "after `k` moves" with one successor per vertex | doubling on the functional graph |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a single query | building the table is wasted | walk up from both vertices |
| path aggregates with updates | the table is static | heavy-light decomposition (08.05) |
| memory limit tight, `n = 10⁶` | `20n` integers | Euler tour + sparse table on blocks, or HLD |
| all queries offline, only LCA | — | Tarjan's offline LCA with DSU (04.05) |

## 5. Pitfalls

- Letting the root's parent be `−1`: `up[j][−1]` crashes. Point the root to itself.
- Too few levels: you need `2^levels > max depth`.
- Recursive DFS on a path of `2 · 10⁵` vertices overflows the stack; root the tree iteratively (04.01).
- `k`-th on path: `k` counts edges from `u`, so `k = 0` is `u` itself.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`lca.hpp`](../../../cpp/include/advanced_trees/lca.hpp) | [`lca_test.cpp`](../../../cpp/tests/advanced_trees/lca_test.cpp) |
| C# | [`Lca.cs`](../../../csharp/src/Algorithms/AdvancedTrees/Lca.cs) | [`LcaTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/LcaTests.cs) |
| Java | [`BinaryLifting.java`](../../../java/src/main/java/algorithms/advancedtrees/BinaryLifting.java), [`EulerLca.java`](../../../java/src/main/java/algorithms/advancedtrees/EulerLca.java), [`SuccessorLifting.java`](../../../java/src/main/java/algorithms/advancedtrees/SuccessorLifting.java) | [`LcaTest.java`](../../../java/src/test/java/algorithms/advancedtrees/LcaTest.java) |

Implemented: `BinaryLifting` (`kth_ancestor`, `lca`, `distance`, `kth_on_path`), `EulerLca` (walk + sparse table) and
`SuccessorLifting` (`jump` up to a prepared bound, tested with `10¹⁸` steps). Tests compare everything with walking
the explicit path on random relabelled trees and random functional graphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1687 · Company Queries I](https://cses.fi/problemset/task/1687) | Tree Algorithms | `k`-th ancestor |
| [CSES 1688 · Company Queries II](https://cses.fi/problemset/task/1688) | Tree Algorithms | LCA |
| [CSES 1135 · Distance Queries](https://cses.fi/problemset/task/1135) | Tree Algorithms | distances through the LCA |
| [Library Checker lca · Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) | tree | fast LCA for `5 · 10⁵` vertices |
| [Library Checker jump_on_tree · Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) | tree | `k`-th vertex on a path |
| [Codeforces 832D · Misha, Grisha and Underground](https://codeforces.com/problemset/problem/832/D) | 1900 | common part of two paths |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1750 · Planets Queries I](https://cses.fi/problemset/task/1750) | Graph Algorithms | [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | successor doubling |
| [CSES 1160 · Planets Queries II](https://cses.fi/problemset/task/1160) | Graph Algorithms | [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | distance inside a functional graph |
| [CSES 1136 · Counting Paths](https://cses.fi/problemset/task/1136) | Tree Algorithms | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | `+1` at ends, `−1` at LCA and its parent, subtree sums |
| [Codeforces 1328E · Tree Queries](https://codeforces.com/problemset/problem/1328/E) | 1900 | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | parents of the vertices on one root path |
| [Codeforces 609E · Minimum spanning tree for each edge](https://codeforces.com/problemset/problem/609/E) | 2100 | [06.05](../../06-graph-algorithms/05-minimum-spanning-trees/README.md) | maximum edge on the MST path |

## 8. Exercises

1. Using the diagram's table, compute `lca(5, 4)`.
2. How many levels does `n = 2 · 10⁵` need, and how much memory with 32-bit integers?
3. Write the `k`-th vertex on the path `u → v` using only `lca` and `kth_ancestor`.
4. How do you get the maximum edge weight on a path with binary lifting?

<details>
<summary>Answers</summary>

1. `depth 5 = 3`, `depth 4 = 2`: lift 5 by one to 3. `up[1][3] = up[1][4] = 0` (same), `up[0][3] = up[0][4] = 1`
   (same), so the answer is `up[0][3] = 1`.
2. `⌈log₂ 2 · 10⁵⌉ = 18` levels; `18 · 2 · 10⁵ · 4` bytes ≈ 14 MB.
3. Let `a = depth[u] − depth[w]`, `b = depth[v] − depth[w]`. If `k ≤ a` the answer is `kth_ancestor(u, k)`, otherwise
   `kth_ancestor(v, a + b − k)`.
4. Keep `mx[j][v]` = the maximum edge among the `2ʲ` edges above `v`, built like `up`. Every jump during the LCA
   search also folds `mx[j][·]` into the answer.

</details>

## References

- [cp-algorithms · Lowest Common Ancestor – Binary Lifting](https://cp-algorithms.com/graph/lca_binary_lifting.html)
- [cp-algorithms · Lowest Common Ancestor (Euler tour)](https://cp-algorithms.com/graph/lca.html)
- [USACO Guide · Binary Jumping](https://usaco.guide/plat/binary-jump)
