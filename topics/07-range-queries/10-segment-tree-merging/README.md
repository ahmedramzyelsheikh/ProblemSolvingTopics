# 07.10 · Segment tree merging

> Keep a separate dynamic segment tree (07.09) over the value range for every set — one per tree vertex, one per
> component. Merging two of them recursively visits only the nodes both trees have, and every such visit destroys a
> node for good, so **all merges together** cost `O(n log U)`. You get the union of sets *with* counts, order
> statistics and modes, not just membership.

---

## 1. The idea

Each set is a root index into one shared node pool; node `0` is the empty tree. Insert creates at most `log₂ U + 1`
nodes.

```
merge(a, b, lo, hi):
    if a == 0: return b
    if b == 0: return a
    if leaf: count[a] += count[b]; return a
    left[a]  = merge(left[a],  left[b],  lo, mid)
    right[a] = merge(right[a], right[b], mid, hi)
    pull(a); return a              (node b is no longer used)
```

![merge walk](images/merge-walk.svg)

**Why it is fast.** `n` inserts create at most `n · (log₂ U + 1)` nodes. A merge only recurses at a pair of existing
nodes and then abandons one of them, so the total recursion over the whole run is bounded by the number of created
nodes: `O(n log U)`, however unbalanced the merges are.

**Typical use: subtree questions.** Visit vertices children-first (reverse preorder), insert the vertex's own colour
into its tree, read the answer, then merge the tree into the parent's.

```mermaid
flowchart TD
    A["one value-tree per vertex / component"] --> B["insert own values: O(log U) each"]
    B --> C["process children before parents"]
    C --> D["answer the vertex's question on its tree"]
    D --> E["merge into the parent: destructive"]
    E --> F["total O(n log U) for all merges"]
```

**Split.** The reverse operation `split(root, k)` (first `k` values to one tree, the rest to another) also takes
`O(log U)` and is what "move all values `x` in `[l, r)` to `y`" problems need.

**Not destructive?** Copy a node instead of reusing `a` (persistent merge): old trees stay valid at the cost of new
nodes per merge step.

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| insert | `O(log U)` | `≤ log₂ U + 1` nodes |
| merge | amortised; all merges `O(n log U)` | frees nodes |
| count in a value range / total | `O(log U)` | — |
| mode (stored in nodes) | `O(1)` | — |
| split by count | `O(log U)` | `O(log U)` new nodes |

## 3. When to use

| Signal | Use |
|---|---|
| for every subtree: mode, number of distinct values, `k`-th value, count in a value range | merge children into parents |
| union of sets (DSU components) with order statistics inside each set | merge on union |
| "move all values in a range from set A to set B" | split + merge |
| answers per depth inside subtrees | trees indexed by depth |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only "how many distinct values" per subtree, offline | heavier than needed | Euler tour (04.04) + offline Fenwick (07.02) |
| queries need a subtree's tree after it was merged | merge is destructive | answer offline before merging, or persistent merge |
| the value range is small (`≤ 10⁵`) and sets are few | a Fenwick per set is simpler | arrays / Fenwick per set |
| the per-vertex data is a map, not a tree | — | small-to-large merging (phase 8) |

## 5. Pitfalls

- Reading a child's tree after merging it into the parent: its nodes now belong to the parent.
- Mode tie-breaks: pull must prefer the left child on equal counts if the smallest value should win.
- Pool size: `n · (log₂ U + 1)` nodes; reserve it.
- Recursion depth of DFS over a path-like tree of `10⁵` vertices: use the iterative preorder (04.01).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`segment_tree_merging.hpp`](../../../cpp/include/range_queries/segment_tree_merging.hpp) | [`segment_tree_merging_test.cpp`](../../../cpp/tests/range_queries/segment_tree_merging_test.cpp) |
| C# | [`MergeableSegmentTrees.cs`](../../../csharp/src/Algorithms/RangeQueries/MergeableSegmentTrees.cs) | [`MergeableSegmentTreesTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/MergeableSegmentTreesTests.cs) |
| Java | [`MergeableSegmentTrees.java`](../../../java/src/main/java/algorithms/rangequeries/MergeableSegmentTrees.java) | [`MergeableSegmentTreesTest.java`](../../../java/src/test/java/algorithms/rangequeries/MergeableSegmentTreesTest.java) |

Implemented: `MergeableSegmentTrees(universe)` with `make`, `insert` (with copies), destructive `merge`, `count`,
`total`, `mode` (smallest value on ties) and `subtree_modes(adjacency, colours, root)` on top of the iterative
traversal from 04.01. Tests compare subtree modes on random trees with brute-force counting.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 911G · Mass Change Queries](https://codeforces.com/problemset/problem/911/G) | 2500 | position trees per value, split + merge |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 600E · Lomsat gelral](https://codeforces.com/problemset/problem/600/E) | 2300 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | sum of all modes per subtree |
| [Codeforces 570D · Tree Requests](https://codeforces.com/problemset/problem/570/D) | 2200 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | letters at one depth, parity mask |
| [Codeforces 1009F · Dominant Indices](https://codeforces.com/problemset/problem/1009/F) | 2300 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | trees indexed by depth, mode depth |

## 8. Exercises

1. Explain why the total cost of all merges is `O(n log U)` even if one huge tree is merged into many small ones.
2. With the mode stored in nodes, what must `pull` compute?
3. A query asks about a subtree after its parent was processed. What do you change?
4. Merging `{1, 1, 5}` and `{1, 6}` over `[0, 8)`: which nodes does the recursion visit?

<details>
<summary>Answers</summary>

1. Every recursive step that does real work happens at two existing nodes and leaves one of them unused for ever.
   Nodes are only created by inserts (`n · (log U + 1)` in total), so the number of such steps is bounded by that.
2. `total = total(left) + total(right)`; mode = the child mode with the larger count (left on ties), with its value.
3. Answer all queries for a vertex at the moment it is processed (store them offline per vertex), or use a
   non-destructive merge that copies nodes.
4. `[0,8)`, `[0,4)`, `[0,2)`, the leaf `[1,2)` (count 3) and `[4,8)`; `[4,6)` and `[6,8)` exist in only one tree and
   are reused in `O(1)`.

</details>

## References

- [OI Wiki · Segment tree merging (线段树合并)](https://oi-wiki.org/ds/seg-merge/)
- [Codeforces · A powerful representation of integer sets](https://codeforces.com/blog/entry/83969)
- [cp-algorithms · Segment Tree](https://cp-algorithms.com/data_structures/segment_tree.html)
