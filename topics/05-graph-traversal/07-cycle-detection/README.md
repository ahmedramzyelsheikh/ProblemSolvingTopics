# 05.07 · Cycle detection

> "Does the graph contain a cycle?" and "print one" are DFS questions. In a **directed** graph a cycle appears exactly
> when DFS meets a vertex that is still on its stack (a back edge); three colours — white, grey, black — keep track. In
> an **undirected** graph any edge to an already visited vertex, other than the edge you arrived through, closes a cycle.
> In both cases the parent pointers spell the cycle out.

---

## 1. The idea

**Directed: three colours.** White = not visited, grey = on the current DFS path, black = finished. Exploring
`u → v`:

- `v` white: tree edge, continue;
- `v` grey: **back edge** — the path `v → … → u` plus `u → v` is a cycle;
- `v` black: no cycle through this edge (`v`'s subtree is fully explored and had none reaching `u`).

![colours](images/three-colours.svg)

Two colours are not enough in a directed graph: a black vertex reached again (a cross or forward edge) is **not** a
cycle.

**Undirected: skip the parent edge.** Every non-tree edge in an undirected DFS joins a vertex to an ancestor, so any
visited neighbour reached through a different edge closes a cycle. Skip the **edge id** you arrived by, not the parent
vertex, so that two parallel edges `u–v` are correctly reported as a cycle of length 2; a self-loop is a cycle of
length 1.

**Shortcut for undirected graphs:** a graph has a cycle iff `m > n − c` (more edges than a spanning forest).

```mermaid
flowchart TD
    A["edge u → v during DFS"] --> B{"directed?"}
    B -- yes --> C{"colour of v"}
    C -- white --> D["tree edge: recurse"]
    C -- grey --> E["cycle: v … u, then u → v"]
    C -- black --> F["no cycle via this edge"]
    B -- no --> G{"v visited and edge ≠ parent edge?"}
    G -- yes --> H["cycle: v … u, then u – v"]
    G -- no --> D
```

## 2. Complexity

| Task | Time |
|---|---|
| detect and extract one cycle | `O(n + m)` |
| undirected yes/no by counting | `O(n + m)` (components) or DSU (04.05) |

## 3. When to use

| Signal | Use |
|---|---|
| "is there a circular dependency / deadlock" | directed cycle detection |
| "print a round trip" | extract the cycle from parent pointers |
| "does adding this edge create a cycle" (undirected, online) | DSU (04.05) |
| grids with "same letter" cycles | undirected detection on the grid (05.04) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| need **all** cycles | exponentially many | Johnson's algorithm; usually the problem wants something else |
| shortest cycle | DFS finds *a* cycle | BFS from every vertex (`O(n · m)`) for girth |
| cycles in a functional graph (`out-degree = 1`) | DFS works, but there is a simpler walk | functional-graph techniques (Phase 6) |
| directed "which vertices are on some cycle" | one DFS finds one cycle | SCC (Phase 6) |

## 5. Pitfalls

- Using visited/unvisited only (two colours) for directed graphs reports false cycles on cross edges.
- In undirected graphs, skipping the parent **vertex** hides cycles made of parallel edges.
- Forgetting self-loops.
- Recursion depth — use the iterative versions.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`cycle_detection.hpp`](../../../cpp/include/graphs/cycle_detection.hpp) | [`cycle_detection_test.cpp`](../../../cpp/tests/graphs/cycle_detection_test.cpp) |
| C# | [`CycleDetection.cs`](../../../csharp/src/Algorithms/Graphs/CycleDetection.cs) | [`CycleDetectionTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/CycleDetectionTests.cs) |
| Java | [`CycleDetection.java`](../../../java/src/main/java/algorithms/graphs/CycleDetection.java) | [`CycleDetectionTest.java`](../../../java/src/test/java/algorithms/graphs/CycleDetectionTest.java) |

Implemented: `find_directed_cycle` (three colours, returns the cycle in edge order) and `find_undirected_cycle`
(edge ids, self-loops and parallel edges). Tests compare existence with reachability (directed) and with
`m > n − components` (undirected) on 300 random graphs each, and check that every returned cycle uses real edges with
no repeated vertex.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1669 · Round Trip](https://cses.fi/problemset/task/1669) | Graph Algorithms | print an undirected cycle |
| [CSES 1678 · Round Trip II](https://cses.fi/problemset/task/1678) | Graph Algorithms | print a directed cycle |
| [Codeforces 659E · New Reform](https://codeforces.com/problemset/problem/659/E) | 1600 | components without a cycle each cost 1 |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 510B · Fox And Two Dots](https://codeforces.com/problemset/problem/510/B) | 1500 | [05.04](../04-grid-graphs/README.md) | cycle of equal letters in a grid |
| [LeetCode 1559 · Detect Cycles in 2D Grid](https://leetcode.com/problems/detect-cycles-in-2d-grid/) | Medium | [05.04](../04-grid-graphs/README.md) | the same, skip the cell you came from |

## 8. Exercises

1. Edges `0 → 1, 0 → 2, 1 → 2`: does a two-colour (visited / not visited) check report a cycle? Is there one?
2. Why must the undirected check skip the arriving **edge** rather than the parent vertex?
3. An undirected graph has 7 vertices, 3 components and 5 edges. Does it have a cycle?
4. How do you print the cycle once a back edge `u → v` is found?

<details>
<summary>Answers</summary>

1. From 0 the DFS finishes 1 and 2, then sees `0 → 2` to a visited vertex: a two-colour check wrongly reports a cycle.
   There is none — 2 is black, not grey.
2. With two parallel edges `u–v`, skipping the parent vertex ignores the second edge, which really forms a cycle of
   length 2.
3. A spanning forest has `7 − 3 = 4` edges; 5 > 4, so yes.
4. Walk `parent` pointers from `u` up to `v`, reverse the list, and close it with the edge `u → v`.

</details>

## References

- [cp-algorithms · Checking a graph for acyclicity and finding a cycle](https://cp-algorithms.com/graph/finding-cycle.html)
- [Wikipedia · Cycle (graph theory)](https://en.wikipedia.org/wiki/Cycle_(graph_theory))
