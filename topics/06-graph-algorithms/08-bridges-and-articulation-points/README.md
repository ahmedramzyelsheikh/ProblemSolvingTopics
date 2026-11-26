# 06.08 · Bridges and articulation points

> In an undirected graph a **bridge** is an edge whose removal disconnects its component, and an **articulation point**
> (cut vertex) is a vertex whose removal does. One DFS finds all of them with the **low-link** value: `low[v]` is the
> smallest entry time reachable from `v`'s DFS subtree using tree edges and at most one back edge.

---

## 1. The idea

Run DFS, record `tin[v]`, and compute

```
low[v] = min( tin[v],  tin[w] for every back edge v–w,  low[c] for every DFS child c )
```

| Object | Condition (for a tree edge `p – v`) |
|---|---|
| bridge `p – v` | `low[v] > tin[p]` — nothing in `v`'s subtree climbs to `p` or above |
| articulation point `p` (not the root) | `low[v] ≥ tin[p]` for some child `v` |
| root is an articulation point | it has at least two DFS children |

![lowlink](images/lowlink.svg)

**Parallel edges.** Skip only the **edge id** you arrived through, not every edge to the parent; then a doubled edge
`u = v` correctly counts as a back edge and is not a bridge.

```mermaid
flowchart TD
    A["DFS with tin[] and low[]"] --> B["edge to an unvisited v: recurse, then low[u] = min(low[u], low[v])"]
    A --> C["edge to a visited w (not the arrival edge): low[u] = min(low[u], tin[w])"]
    B --> D{"low[v] > tin[u]?"}
    D -- yes --> E["u – v is a bridge"]
    B --> F{"low[v] ≥ tin[u] and u not root?"}
    F -- yes --> G["u is an articulation point"]
    A --> H["root with ≥ 2 children → articulation point"]
```

## 2. Complexity

| Task | Time |
|---|---|
| all bridges and articulation points | `O(n + m)` |
| online (edges added over time) | `O(α)` amortised per edge with the 2-edge-connected DSU technique (advanced) |

## 3. When to use

| Signal | Use |
|---|---|
| "critical connections", "roads whose closure separates cities" | bridges |
| "cities whose removal separates others" | articulation points |
| "can we orient roads so every city reaches every other?" | possible iff there is no bridge (Robbins) |
| group vertices that stay connected after any single edge failure | 2-edge-connected components (06.09) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| directed graphs | low-link bridges are an undirected notion | SCC (06.06), dominators |
| removing `k ≥ 2` edges / vertices | not single failures | min cut / max flow (Phase 11) |
| many removal queries on a static graph | one at a time is slow | bridge tree / block-cut tree (06.09) |

## 5. Pitfalls

- Skipping the parent **vertex** instead of the arrival **edge**: parallel edges become false bridges.
- Applying the articulation rule to the root.
- Using `low[w]` instead of `tin[w]` for back edges (works for bridges, breaks articulation points).
- Recursion depth on paths of `10⁵` vertices; the implementation is iterative.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bridges.hpp`](../../../cpp/include/graph_algorithms/bridges.hpp) | [`bridges_test.cpp`](../../../cpp/tests/graph_algorithms/bridges_test.cpp) |
| C# | [`Bridges.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/Bridges.cs) | [`BridgesTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/BridgesTests.cs) |
| Java | [`Bridges.java`](../../../java/src/main/java/algorithms/graphalgorithms/Bridges.java) | [`BridgesTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/BridgesTest.java) |

Implemented: iterative `bridges_and_articulation_points` over an edge list (multigraphs and self-loops allowed),
returning bridge edge ids and cut vertices. Tests delete every edge and every vertex of 300 random multigraphs and
compare the number of components.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1192 · Critical Connections in a Network](https://leetcode.com/problems/critical-connections-in-a-network/) | Hard | all bridges |
| [CSES 2076 · Necessary Roads](https://cses.fi/problemset/task/2076) | Advanced Techniques | all bridges, `10⁵` vertices |
| [CSES 2077 · Necessary Cities](https://cses.fi/problemset/task/2077) | Advanced Techniques | all articulation points |
| [Codeforces 1986F · Non-academic Problem](https://codeforces.com/problemset/problem/1986/F) | 1900 | best bridge to delete by subtree sizes |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1568 · Minimum Number of Days to Disconnect Island](https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/) | Hard | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | grid as a graph: 0, 1 (articulation point) or 2 days |

## 8. Exercises

1. In a tree with `n` vertices, how many bridges are there? Which vertices are articulation points?
2. A cycle of length 5 with one extra pendant vertex attached to vertex 0: list bridges and cut vertices.
3. Why is the root special for articulation points?
4. Two vertices joined by three parallel edges: any bridge?

<details>
<summary>Answers</summary>

1. All `n − 1` edges are bridges; every vertex of degree ≥ 2 is an articulation point.
2. Bridge: the pendant edge; cut vertex: vertex 0.
3. Every child subtree satisfies `low ≥ tin[root]` trivially, so the rule would always fire; the root separates the
   graph only if it has at least two DFS children.
4. No — the second and third copies act as back edges.

</details>

## References

- [cp-algorithms · Finding bridges in a graph in O(N + M)](https://cp-algorithms.com/graph/bridge-searching.html)
- [cp-algorithms · Finding articulation points in a graph in O(N + M)](https://cp-algorithms.com/graph/cutpoints.html)
