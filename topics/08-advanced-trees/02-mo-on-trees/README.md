# 08.02 · Mo's algorithm on trees

> Mo's algorithm (07.07) needs ranges of an array. A tree path is not a range of the preorder, but it *is* a range of
> the **entry/exit order**, where every vertex is written when the DFS enters it and again when it leaves: inside the
> range, vertices that appear once are exactly the path (the LCA sometimes added separately). Toggle a vertex at each
> pointer step and the whole Mo machinery works on paths.

---

## 1. The idea

Run a DFS that writes `v` at entry (`in[v]`) and at exit (`out[v]`): `2n` positions. For a query `(u, v)` with
`in[u] ≤ in[v]` and `w = lca(u, v)` (08.01):

| Case | Range | Extra |
|---|---|---|
| `w == u` (`u` is an ancestor) | `[in[u], in[v]]` | — |
| otherwise | `[out[u], in[v]]` | add `w` separately |

![path ranges](images/path-ranges.svg)

A vertex whose whole subtree lies inside the range appears twice (entered and left) and cancels; vertices on the path
appear once. So instead of `add` / `remove`, **toggle**: flip `inside[x]` and add or remove `x`'s value accordingly.

```
toggle(x):  inside[x] ^= 1;  if inside[x]: add(value[x]) else: remove(value[x])
answer = current (+ value of w if w is not counted)
```

The rest is classic Mo: sort the `[l, r)` ranges by `(block(l), r)`, block `≈ 2n / √q`. Subtree queries need nothing of
this: a subtree is already a range of the preorder (04.04).

```mermaid
flowchart TD
    A["offline path queries, add/remove of a vertex is O(1)"] --> B["entry/exit order of length 2n"]
    B --> C["LCA of each query (08.01)"]
    C --> D{"u ancestor of v?"}
    D -- yes --> E["[in u, in v]"]
    D -- no --> F["[out u, in v] + the LCA"]
    E --> G["Mo with toggles"]
    F --> G
```

## 2. Complexity

| Part | Cost |
|---|---|
| order + LCA table | `O(n log n)` |
| Mo over `2n` positions | `O(n √q)` toggles |
| with updates (time dimension) | `O(n^{5/3})` |

## 3. When to use

| Signal | Use |
|---|---|
| distinct values / mode / counts on **paths**, offline | Mo on trees |
| the same on **subtrees** | classic Mo on the preorder (07.07) |
| path values with point changes between queries | Mo on trees with time |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the path answer merges from pieces (sum, max) | Mo is far slower | HLD + segment tree (08.05) or lifting (08.01) |
| queries must be answered online | cannot sort | persistent trees along root paths (07.08) |
| only subtree queries | toggling is unnecessary | Euler tour (04.04) + Mo or offline sweeps |

## 5. Pitfalls

- Using `in[u] ≤ in[v]` without swapping first: the range becomes inverted.
- Forgetting the LCA in the "not an ancestor" case, or adding it twice in the ancestor case.
- The array has `2n` positions: size the block and the count arrays for `2n`, not `n`.
- `inside[x]` must be toggled, not set: the same vertex passes the pointer twice.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`mo_on_trees.hpp`](../../../cpp/include/advanced_trees/mo_on_trees.hpp) | [`mo_on_trees_test.cpp`](../../../cpp/tests/advanced_trees/mo_on_trees_test.cpp) |
| C# | [`MoOnTrees.cs`](../../../csharp/src/Algorithms/AdvancedTrees/MoOnTrees.cs) | [`MoOnTreesTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/MoOnTreesTests.cs) |
| Java | [`MoOnTrees.java`](../../../java/src/main/java/algorithms/advancedtrees/MoOnTrees.java) | [`MoOnTreesTest.java`](../../../java/src/test/java/algorithms/advancedtrees/MoOnTreesTest.java) |

Implemented: `entry_exit_order` (iterative, `in` / `out` / `flat`) and `path_distinct` (distinct colours on each path
with Mo, toggles and binary-lifting LCA). Tests check the order on a small tree and every answer against the
explicit path on random trees.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 852I · Dating](https://codeforces.com/problemset/problem/852/I) | 2300 | pairs boy/girl with equal value on a path |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1479D · Odd Mineral Resource](https://codeforces.com/problemset/problem/1479/D) | 2900 | [07.05](../../07-range-queries/05-sqrt-decomposition/README.md) | odd counts on a path, sqrt blocks over values |
| [Codeforces 1767F · Two Subtrees](https://codeforces.com/problemset/problem/1767/F) | 3100 | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md), [07.05](../../07-range-queries/05-sqrt-decomposition/README.md) | two subtree ranges, mode with sqrt blocks |

## 8. Exercises

1. For the tree in the diagram, which range and extra vertex does the query `(3, 5)` use?
2. Why do the vertices that appear twice in the range never lie on the path?
3. Why is the block size about `2n / √q` rather than `n / √q`?
4. How would you support "change the colour of vertex `x`" between queries?

<details>
<summary>Answers</summary>

1. `in(3) = 4 ≤ in(5) = 8`, `lca = 0 ≠ 3`, so the range is `[out(3), in(5)] = [5, 8]` = `3, 1, 4, 5` and the LCA `0`
   is added: path `3, 1, 0, 4, 5`.
2. Appearing twice means the DFS entered and left that vertex between the two endpoints, so its whole subtree was
   finished there and contains neither endpoint's remaining part of the path.
3. The flattened array has `2n` positions; Mo's balance `n'/√q` uses its length.
4. Mo with a time dimension: when an update falls inside the window and the vertex is currently inside, remove the old
   colour and add the new one; block `≈ (2n)^{2/3}`.

</details>

## References

- [Codeforces · Mo's Algorithm on Trees [Tutorial]](https://codeforces.com/blog/entry/43230)
- [cp-algorithms · Sqrt Decomposition (Mo's algorithm)](https://cp-algorithms.com/data_structures/sqrt_decomposition.html)
- [USACO Guide · Square Root Decomposition](https://usaco.guide/plat/sqrt)
