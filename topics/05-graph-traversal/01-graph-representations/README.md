# 05.01 · Graph representations

> A graph is `n` vertices and `m` edges, directed or not. Before any algorithm you choose how to store it, and the
> choice fixes the cost of the basic question "who are the neighbours of `u`?". Adjacency lists are the default;
> the matrix, the edge list and compressed rows each win in specific situations — and many contest graphs are never
> stored at all (implicit graphs).

---

## 1. The idea

![representations](images/three-representations.svg)

| Representation | Memory | Neighbours of `u` | Edge `(u, v)`? | Best for |
|---|---|---|---|---|
| adjacency lists `vector<vector<int>>` | `O(n + m)` | `O(deg u)` | `O(deg u)` | almost everything: BFS, DFS, Dijkstra |
| adjacency matrix `n × n` | `O(n²)` | `O(n)` | `O(1)` | dense graphs, `n ≤ ~5000`, Floyd–Warshall, bitset tricks |
| edge list `(u, v[, w])` | `O(m)` | `O(m)` | `O(m)` | Kruskal and DSU, Bellman–Ford, sorting edges |
| compressed sparse rows (CSR) | `O(n + m)`, two flat arrays | `O(deg u)`, cache friendly | `O(deg u)` | huge static graphs, tight memory, Java/C# speed |

**Compressed sparse rows.** Count each vertex's degree, take prefix sums to get `start[u]`, then drop every edge into
its slot. The neighbours of `u` are `target[start[u] .. start[u+1])` — one allocation instead of `n` small vectors.

![csr](images/compressed-rows.svg)

**Undirected edges** are stored twice (`u → v` and `v → u`); a self-loop `u–u` then appears twice in `u`'s list. Keep
an **edge id** next to the neighbour when you must tell parallel edges apart (cycle detection, bridges, Euler paths).

**Implicit graphs.** Vertices are states (a grid cell, a number, a word, a lock combination) and edges are moves; you
generate neighbours on the fly instead of building lists. The number of states, not the input size, bounds the work.

```mermaid
flowchart TD
    A["input: n, m, edges"] --> B{"what will the algorithm ask?"}
    B -- "neighbours, traversal" --> C["adjacency lists (or CSR)"]
    B -- "edge exists? n small, dense" --> D["adjacency matrix"]
    B -- "edges in sorted order" --> E["edge list"]
    A --> F{"states and moves instead of edges?"}
    F -- yes --> G["implicit graph: generate neighbours on the fly"]
```

## 2. Complexity

| Build | Time |
|---|---|
| adjacency lists | `O(n + m)` |
| matrix | `O(n² + m)` |
| CSR (two passes) | `O(n + m)` |
| in-degrees / out-degrees | `O(n + m)` |

## 3. When to use

| Signal | Use |
|---|---|
| `n, m ≤ 2 · 10⁵` | adjacency lists |
| `n ≤ 500`, many "is `u` adjacent to `v`?" checks | matrix |
| degrees matter (star, judge, sources and sinks) | count degrees from the edge list |
| moves on states (grid, numbers, strings) | implicit graph |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| matrix with `n = 10⁵` | `10¹⁰` cells | adjacency lists |
| lists of lists for `10⁷` edges in Java | object overhead, GC | CSR arrays |
| adjacency lists for "edge exists?" on a dense graph | `O(deg)` per check | matrix or a hash set of pairs |
| building a full state graph that is never fully explored | wasted memory | generate neighbours lazily |

## 5. Pitfalls

- 1-based input: convert once; mixing bases is the most common bug.
- Undirected input stored only one way.
- Duplicate edges and self-loops: decide whether the problem allows them.
- Reading `m` edges when the statement gives `n − 1` (a tree) or the reverse.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`graph.hpp`](../../../cpp/include/graphs/graph.hpp) | [`graph_test.cpp`](../../../cpp/tests/graphs/graph_test.cpp) |
| C# | [`GraphBuilder.cs`](../../../csharp/src/Algorithms/Graphs/GraphBuilder.cs) | [`GraphBuilderTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/GraphBuilderTests.cs) |
| Java | [`GraphBuilder.java`](../../../java/src/main/java/algorithms/graphs/GraphBuilder.java), [`CompressedGraph.java`](../../../java/src/main/java/algorithms/graphs/CompressedGraph.java) | [`GraphBuilderTest.java`](../../../java/src/test/java/algorithms/graphs/GraphBuilderTest.java) |

Implemented: `from_edges`, `adjacency_matrix`, `in_degrees`, `CompressedGraph` (CSR). Tests check that the lists, the
matrix and CSR agree on 200 random multigraphs with loops, directed and undirected.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1791 · Find Center of Star Graph](https://leetcode.com/problems/find-center-of-star-graph/) | Easy | degrees |
| [LeetCode 997 · Find the Town Judge](https://leetcode.com/problems/find-the-town-judge/) | Easy | in-degree `n − 1`, out-degree 0 |
| [LeetCode 1557 · Minimum Number of Vertices to Reach All Nodes](https://leetcode.com/problems/minimum-number-of-vertices-to-reach-all-nodes/) | Medium | vertices with in-degree 0 |
| [LeetCode 1615 · Maximal Network Rank](https://leetcode.com/problems/maximal-network-rank/) | Medium | degrees + matrix for "adjacent?" |
| [LeetCode 1761 · Minimum Degree of a Connected Trio in a Graph](https://leetcode.com/problems/minimum-degree-of-a-connected-trio-in-a-graph/) | Hard | matrix for triangles, degrees |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2497 · Maximum Star Sum of a Graph](https://leetcode.com/problems/maximum-star-sum-of-a-graph/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | sort each neighbour list, take the best `k` |

## 8. Exercises

1. A simple undirected graph has `n = 10⁵` vertices and `m = 2 · 10⁵` edges. Compare the memory of lists and a matrix.
2. How many entries does the adjacency list of an undirected graph with `m` edges contain in total?
3. Build `start` for 4 vertices and directed edges `0→1, 0→3, 2→1, 3→0`.
4. Why store an edge id next to each neighbour in some algorithms?

<details>
<summary>Answers</summary>

1. Lists: `n + 2m = 5 · 10⁵` integers (a few MB). Matrix: `10¹⁰` cells — impossible.
2. `2m` (a self-loop contributes 2 entries to the same list).
3. Out-degrees `2, 0, 1, 1`, so `start = [0, 2, 2, 3, 4]`.
4. To skip only the edge you came through (not every edge to the parent) and to tell parallel edges apart — needed for
   undirected cycles, bridges and Euler paths.

</details>

## References

- [cp-algorithms · Breadth-first search (graph storage in the implementation)](https://cp-algorithms.com/graph/breadth-first-search.html)
- [USACO Guide · Graph Traversal](https://usaco.guide/silver/graph-traversal)
- [Wikipedia · Sparse matrix (CSR format)](https://en.wikipedia.org/wiki/Sparse_matrix)
