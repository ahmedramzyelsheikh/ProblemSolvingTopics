# 05.03 · Depth-first search and connected components

> Depth-first search goes as deep as it can along one path before backing up. It does not find shortest paths, but the
> **order** in which it enters and leaves vertices carries structure: entry/exit times are nested like brackets, every
> edge falls into one of four types, and the vertices reached from one start form a connected component. DFS is the
> backbone of cycle detection, topological sorting, bridges and strongly connected components.

---

## 1. The idea

Keep the current path on a stack. Look at the next unexplored edge of the top vertex `u`:

- if it leads to an unvisited `v`, record `tin[v]`, set `parent[v] = u`, push `v`;
- when `u` has no edges left, record `tout[u]` and pop it.

Restart from every unvisited vertex to cover the whole graph (a DFS **forest**). The iterative version with a
"next edge index" per vertex avoids recursion limits on paths of `10⁵`+ vertices.

**Parenthesis theorem.** For any two vertices the intervals `[tin, tout]` are either nested (one is a descendant of the
other in the DFS forest) or disjoint.

**Edge types** in a directed DFS, for an edge `u → v`:

| Type | Condition | Meaning |
|---|---|---|
| tree | `v` discovered through this edge | part of the DFS forest |
| back | `v` is an ancestor of `u` (still on the stack) | **a cycle** |
| forward | `v` is a descendant, already finished | shortcut |
| cross | `v` finished in an earlier, disjoint subtree | `tin[v] < tin[u]` |

In an **undirected** DFS only tree and back edges exist.

![edge types](images/dfs-edge-types.svg)

**Connected components** of an undirected graph: run a search from each unlabelled vertex and give every vertex it
reaches the same label. (A DSU, 04.05, does the same incrementally.)

```mermaid
flowchart TD
    A["for every unvisited root"] --> B["push root, tin[root] = timer"]
    B --> C{"top u has an unexplored edge?"}
    C -- "yes, to unvisited v" --> D["parent[v] = u, tin[v] = timer, push v"]
    C -- "yes, to visited v" --> C
    C -- no --> E["tout[u] = timer, pop"]
    D --> C
    E --> F{"stack empty?"}
    F -- no --> C
    F -- yes --> A
```

## 2. Complexity

| Task | Time | Memory |
|---|---|---|
| DFS over the whole graph | `O(n + m)` | `O(n)` |
| connected components | `O(n + m)` | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "how many groups / islands / provinces" | components |
| "is `t` reachable from `s`" | DFS or BFS |
| cycles, topological order, bridges, SCCs | DFS times (05.06, 05.07, Phase 6) |
| enumerate all paths in a small DAG | DFS with backtracking (01.11) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| shortest paths | DFS finds *a* path, not the shortest | BFS (05.02) |
| edges keep being added and you query connectivity | rerunning DFS is `O(n + m)` each time | DSU (04.05) |
| recursion on `10⁵`+ deep paths | stack overflow | the iterative version here |
| directed "same component" (mutual reachability) | DFS components are for undirected graphs | SCC (Phase 6) |

## 5. Pitfalls

- Recursive DFS on a path graph of `2 · 10⁵` vertices crashes with the default stack.
- In a directed graph, "visited" is not "on the stack"; cycle checks need both (05.07).
- Counting components on a directed graph — make it undirected first.
- Forgetting to restart from every vertex, which misses other components.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dfs.hpp`](../../../cpp/include/graphs/dfs.hpp) | [`dfs_test.cpp`](../../../cpp/tests/graphs/dfs_test.cpp) |
| C# | [`DepthFirstSearch.cs`](../../../csharp/src/Algorithms/Graphs/DepthFirstSearch.cs) | [`DepthFirstSearchTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/DepthFirstSearchTests.cs) |
| Java | [`DepthFirstSearch.java`](../../../java/src/main/java/algorithms/graphs/DepthFirstSearch.java) | [`DepthFirstSearchTest.java`](../../../java/src/test/java/algorithms/graphs/DepthFirstSearchTest.java) |

Implemented: iterative `depth_first_search` over all roots (parent, tin, tout, preorder, postorder) and
`connected_components`. Tests check the parenthesis property, that no edge jumps to a later disjoint interval, and
components against Floyd–Warshall reachability on 300 random graphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 797 · All Paths From Source to Target](https://leetcode.com/problems/all-paths-from-source-to-target/) | Medium | DFS on a DAG with a path stack |
| [LeetCode 1319 · Number of Operations to Make Network Connected](https://leetcode.com/problems/number-of-operations-to-make-network-connected/) | Medium | components − 1 |
| [Codeforces 893C · Rumor](https://codeforces.com/problemset/problem/893/C) | 1300 | minimum cost per component |
| [LeetCode 2316 · Count Unreachable Pairs of Nodes in an Undirected Graph](https://leetcode.com/problems/count-unreachable-pairs-of-nodes-in-an-undirected-graph/) | Medium | component sizes |
| [LeetCode 2685 · Count the Number of Complete Components](https://leetcode.com/problems/count-the-number-of-complete-components/) | Medium | edges vs vertices per component |
| [LeetCode 1466 · Reorder Routes to Make All Paths Lead to the City Zero](https://leetcode.com/problems/reorder-routes-to-make-all-paths-lead-to-the-city-zero/) | Medium | traverse undirected, count edge directions |
| [Codeforces 977E · Cyclic Components](https://codeforces.com/problemset/problem/977/E) | 1500 | components where every degree is 2 |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1559D1 · Mocha and Diana (Easy Version)](https://codeforces.com/problemset/problem/1559/D1) | 1400 | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | try every pair with two DSUs |
| [LeetCode 2709 · Greatest Common Divisor Traversal](https://leetcode.com/problems/greatest-common-divisor-traversal/) | Hard | [03.02](../../03-math/02-primes-and-sieves/README.md) | link numbers through their prime factors, one component? |

## 8. Exercises

1. Give the DFS intervals of the path `0 → 1 → 2` started at 0.
2. In an undirected DFS, why can a cross edge not exist?
3. Run DFS on the directed graph `0 → 1, 1 → 2, 2 → 0, 3 → 1`, roots in order 0, 3. Classify `3 → 1`.
4. How many edges must be added to make a graph with `c` components connected?

<details>
<summary>Answers</summary>

1. `tin/tout`: `0 = [0, 5]`, `1 = [1, 4]`, `2 = [2, 3]`.
2. If `u–v` were a cross edge with `v` finished earlier, then while `v` was open it would have explored the edge to the
   unvisited `u`, making it a tree edge.
3. `1` was finished in the earlier tree rooted at 0, so `3 → 1` is a **cross** edge.
4. `c − 1`.

</details>

## References

- [cp-algorithms · Depth first search](https://cp-algorithms.com/graph/depth-first-search.html)
- [cp-algorithms · Search for connected components](https://cp-algorithms.com/graph/search-for-connected-components.html)
- CLRS, section 20.3 (Depth-first search)
