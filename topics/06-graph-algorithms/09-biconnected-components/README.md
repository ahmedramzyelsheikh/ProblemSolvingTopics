# 06.09 · Biconnected components

> Bridges and articulation points (06.08) split an undirected graph into pieces that survive any single failure. Cut
> the **bridges** and the connected pieces are the **2-edge-connected components**; contracting them gives the **bridge
> tree**. Group the **edges** that lie on a common simple cycle and you get the **biconnected components** (blocks),
> which meet only at articulation points and form the **block-cut tree**. Both turn a graph question into a tree
> question.

---

## 1. The idea

![blocks](images/blocks.svg)

| Decomposition | Survives the loss of | How | Result |
|---|---|---|---|
| 2-edge-connected components | any one **edge** | remove all bridges, take connected components | vertex partition; contract → bridge tree |
| biconnected components (blocks) | any one **vertex** | DFS with an **edge stack**; pop a block when `low[v] ≥ tin[p]` | edge partition; with cut vertices → block-cut tree |

**Edge stack for blocks.** Push every edge when it is first explored (tree or back edge). When the DFS returns from
child `v` to `p` and `low[v] ≥ tin[p]`, pop edges down to and including `p – v`: they form one block. A bridge becomes a
block with a single edge, and a self-loop is put in a block of its own.

Typical reductions:

- "minimum edges to add so no bridge remains" → `⌈leaves of the bridge tree / 2⌉`;
- "maximum number of bridges on a path" → diameter (04.03) of the bridge tree;
- "is there a simple cycle through `u` and `v`?" → are they in a common block?

```mermaid
flowchart TD
    A["undirected graph"] --> B["bridges and articulation points (06.08)"]
    B --> C["delete bridges → 2-edge-connected components"]
    C --> D["bridge tree: components as vertices, bridges as edges"]
    B --> E["edge stack during the same DFS → blocks"]
    E --> F["block-cut tree: blocks + cut vertices"]
    D --> G["tree techniques (diameter, paths, LCA)"]
    F --> G
```

## 2. Complexity

| Task | Time |
|---|---|
| 2-edge-connected components | `O(n + m)` |
| blocks with an edge stack | `O(n + m)` |
| building the bridge tree / block-cut tree | `O(n + m)` |

## 3. When to use

| Signal | Use |
|---|---|
| "after removing any single road the network stays connected" | 2-edge-connected components |
| "orient roads so that the most cities are mutually reachable" | 2-edge-connected components (orient each as an SCC) |
| "edges that lie on exactly one simple cycle" | blocks with `|edges| = |vertices|` |
| paths in a graph where only bridges / cut vertices matter | bridge tree or block-cut tree |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| directed graphs | different notion | SCC (06.06) |
| need resistance to `k` failures | 2-connectivity is `k = 1` | max flow / Menger (Phase 11) |
| only "is this edge a bridge" | full decomposition unnecessary | 06.08 |

## 5. Pitfalls

- Blocks are sets of **edges**; a cut vertex belongs to several blocks.
- Isolated vertices belong to no block (but to their own 2-edge-connected component).
- Parallel edges: skip only the arrival edge id, and mark edges used so each is pushed once.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`biconnected_components.hpp`](../../../cpp/include/graph_algorithms/biconnected_components.hpp) | [`biconnected_components_test.cpp`](../../../cpp/tests/graph_algorithms/biconnected_components_test.cpp) |
| C# | [`BiconnectedComponents.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/BiconnectedComponents.cs) | [`BiconnectedComponentsTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/BiconnectedComponentsTests.cs) |
| Java | [`BiconnectedComponents.java`](../../../java/src/main/java/algorithms/graphalgorithms/BiconnectedComponents.java) | [`BiconnectedComponentsTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/BiconnectedComponentsTest.java) |

Implemented: `two_edge_connected_components` (vertex labels) and `biconnected_components` (blocks as edge-id lists,
iterative edge stack). Tests: two vertices share a 2-edge component iff they stay connected after deleting any single
edge; two edges share a block iff no single vertex separates them — checked on 300 random multigraphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker two_edge_connected_components · Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components) | graph | list the components |
| [Library Checker biconnected_components · Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) | graph | list the blocks by vertices |
| [Codeforces 962F · Simple Cycles Edges](https://codeforces.com/problemset/problem/962/F) | 2400 | blocks with as many edges as vertices |
| [Codeforces 732F · Tourist Reform](https://codeforces.com/problemset/problem/732/F) | 2300 | largest 2-edge component, orient everything toward it |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1000E · We Need More Bosses](https://codeforces.com/problemset/problem/1000/E) | 2100 | [04.03](../../04-trees-dsu-tries/03-tree-diameter-and-centre/README.md) | diameter of the bridge tree |
| [Codeforces 652E · Pursuit For Artifacts](https://codeforces.com/problemset/problem/652/E) | 2300 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | bridge tree, then walk the tree path |

## 8. Exercises

1. Two triangles share one vertex. How many blocks and how many 2-edge-connected components?
2. Two triangles joined by one edge. Same questions.
3. The bridge tree has 7 leaves. How many edges must be added so that no bridge remains?

<details>
<summary>Answers</summary>

1. Two blocks (they meet at the shared cut vertex) and one 2-edge-connected component (there are no bridges).
2. Three blocks (the triangles and the bridge) and two 2-edge-connected components.
3. `⌈7 / 2⌉ = 4`.

</details>

## References

- [cp-algorithms · Finding bridges (and 2-edge-connected components)](https://cp-algorithms.com/graph/bridge-searching.html)
- [Wikipedia · Biconnected component (block-cut tree)](https://en.wikipedia.org/wiki/Biconnected_component)
- [USACO Guide · BCCs and 2CCs](https://usaco.guide/adv/BCC-2CC)
