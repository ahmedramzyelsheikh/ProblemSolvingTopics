# 06.05 · Minimum spanning trees

> A minimum spanning tree connects all vertices of a weighted undirected graph with `n − 1` edges of minimum total
> weight. Two facts drive every algorithm: the **cut property** (the lightest edge across any cut is safe to take) and
> the **cycle property** (the heaviest edge on any cycle is never needed). Kruskal sorts edges and uses a DSU, Prim grows
> one tree with a heap, Borůvka merges all components in rounds.

---

## 1. The idea

![mst](images/mst.svg)

| Algorithm | Idea | Time | Best for |
|---|---|---|---|
| **Kruskal** | sort edges, take each edge joining two DSU components (04.05) | `O(m log m)` | edge lists, offline problems |
| **Prim (heap)** | grow a tree; repeatedly take the lightest edge leaving it | `O(m log m)` | adjacency lists |
| **Prim (dense)** | `best[v]` array, `O(n)` scan per step | `O(n²)` | complete graphs (points in the plane) |
| **Borůvka** | each component picks its lightest outgoing edge; merge all; `≤ log n` rounds | `O(m log n)` | parallel / "implicit edges" problems |

![kruskal](images/kruskal-trace.svg)

**Cut property.** Split the vertices into `S` and `V \ S`; the lightest crossing edge belongs to some MST (swap it into
any MST that misses it — the swap cannot increase the weight). **Cycle property.** The heaviest edge of a cycle can be
dropped from any spanning tree that uses it. Kruskal is the cut property applied in sorted order; Prim applies it to
the cut "tree vs rest".

Useful consequences:

- the MST minimises the **maximum** edge too (it is a minimum bottleneck spanning tree), so the minimax path between
  two vertices runs along the MST;
- with distinct weights the MST is unique;
- negative weights are fine; a "maximum spanning tree" is the MST of negated weights;
- a disconnected graph has a minimum spanning **forest** (Kruskal and the implementations here return it).

```mermaid
flowchart TD
    A["undirected weighted graph"] --> B{"shape of the input"}
    B -- "edge list, m ≤ ~10⁶" --> C["Kruskal: sort + DSU"]
    B -- "adjacency lists" --> D["Prim with a heap"]
    B -- "complete graph, n ≤ ~5000" --> E["dense Prim O(n²)"]
    B -- "edges implied by a rule" --> F["Borůvka: find each component's cheapest edge"]
```

## 2. Complexity

| Algorithm | Time | Memory |
|---|---|---|
| Kruskal | `O(m log m + m α(n))` | `O(n + m)` |
| Prim, heap | `O(m log m)` | `O(n + m)` |
| Prim, dense | `O(n²)` | `O(n²)` input |
| Borůvka | `O(m log n)` | `O(n + m)` |

## 3. When to use

| Signal | Use |
|---|---|
| "connect all cities with minimum total cost" | MST |
| "minimise the maximum edge used to connect everything" | MST (bottleneck) |
| complete graph on points, `n ≤ 5000` | dense Prim |
| "build wells or pipes" (a cost per vertex too) | add a virtual vertex joined with the vertex costs |
| "which edges are in every / some MST" | Kruskal by weight groups |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| directed graph (arborescence) | MST algorithms need undirected edges | Chu–Liu/Edmonds |
| shortest paths from one source | an MST is not a shortest-path tree | Dijkstra (06.01) |
| Steiner tree (connect only some vertices) | NP-hard | DP over subsets for tiny terminal sets |
| `n = 10⁵` points in the plane | `n²` edges | Manhattan / Euclidean MST tricks (geometry, Phase 12) |

## 5. Pitfalls

- Sum of weights overflows `int`.
- Forgetting that the graph may be disconnected (`n − 1` edges are not always available).
- Prim on a heap: skip vertices already in the tree when popped (lazy deletion).
- Borůvka with equal weights can create a cycle in one round; break ties consistently (the implementation uses the edge
  index).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`minimum_spanning_tree.hpp`](../../../cpp/include/graph_algorithms/minimum_spanning_tree.hpp) | [`minimum_spanning_tree_test.cpp`](../../../cpp/tests/graph_algorithms/minimum_spanning_tree_test.cpp) |
| C# | [`MinimumSpanningTree.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/MinimumSpanningTree.cs) | [`MinimumSpanningTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/MinimumSpanningTreeTests.cs) |
| Java | [`MinimumSpanningTree.java`](../../../java/src/main/java/algorithms/graphalgorithms/MinimumSpanningTree.java) | [`MinimumSpanningTreeTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/MinimumSpanningTreeTest.java) |

Implemented: `kruskal` (with the DSU of 04.05), `prim` (heap), `prim_dense`, `boruvka`; each returns the forest's
weight, chosen edge ids and the number of components. Tests compare all four with brute force over every edge subset of
300 random multigraphs with negative weights and check that every returned edge set is a spanning forest.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1675 · Road Reparation](https://cses.fi/problemset/task/1675) | Graph Algorithms | Kruskal, or `IMPOSSIBLE` |
| [Library Checker minimum_spanning_tree · Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | graph | output the edge ids |
| [LeetCode 1584 · Min Cost to Connect All Points](https://leetcode.com/problems/min-cost-to-connect-all-points/) | Medium | dense Prim on Manhattan distances |
| [Codeforces 1245D · Shichikuji and Power Grid](https://codeforces.com/problemset/problem/1245/D) | 1900 | virtual power-station vertex |
| [Codeforces 1095F · Make It Connected](https://codeforces.com/problemset/problem/1095/F) | 1900 | only edges to the minimum vertex matter |
| [LeetCode 1489 · Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/) | Hard | rerun Kruskal without / forcing each edge |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1513D · GCD and MST](https://codeforces.com/problemset/problem/1513/D) | 2000 | [03.01](../../03-math/01-gcd-and-extended-euclid/README.md), [01.01](../../01-core-techniques/01-sorting/README.md) | extend each small value over the range it divides |
| [Codeforces 891C · Envy](https://codeforces.com/problemset/problem/891/C) | 2300 | [04.06](../../04-trees-dsu-tries/06-dsu-variants/README.md) | per weight class, test query edges with a rollback DSU |

## 8. Exercises

1. Prove the cut property in two sentences.
2. Why is every MST also a minimum bottleneck spanning tree?
3. Wells cost `wᵢ` per house, pipes cost `cᵢⱼ`. Turn "water every house at minimum cost" into an MST.
4. How many Borůvka rounds are needed at most?

<details>
<summary>Answers</summary>

1. Let `e` be the lightest edge across a cut and `T` an MST without it. `T + e` has a cycle that crosses the cut on
   another edge `f` with `w(f) ≥ w(e)`; `T + e − f` is a spanning tree no heavier than `T`.
2. If an MST had a heavier maximum edge than some spanning tree `T'`, removing that edge splits the MST, and `T'` has a
   lighter edge across the split — contradicting the cut property.
3. Add a vertex 0 joined to house `i` with weight `wᵢ`; the MST of the `n + 1` vertices is the answer.
4. Every round at least halves the number of components, so `⌈log₂ n⌉`.

</details>

## References

- [cp-algorithms · Minimum spanning tree — Kruskal with DSU](https://cp-algorithms.com/graph/mst_kruskal_with_dsu.html)
- [cp-algorithms · Minimum spanning tree — Prim's algorithm](https://cp-algorithms.com/graph/mst_prim.html)
- [USACO Guide · Minimum Spanning Trees](https://usaco.guide/gold/mst)
