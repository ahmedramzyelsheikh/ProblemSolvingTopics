# 05.02 · Breadth-first search

> Breadth-first search explores a graph in rings: first the source, then everything one edge away, then two edges away,
> and so on. Because vertices leave the queue in non-decreasing distance order, the first time BFS reaches a vertex is
> along a shortest path — so BFS computes **unweighted shortest paths** in `O(n + m)`. Starting from several sources at
> once gives the distance to the **nearest** source.

---

## 1. The idea

1. Mark the source with distance 0 and push it into a queue.
2. Pop `u`; for every neighbour `v` that has no distance yet, set `dist[v] = dist[u] + 1`, `parent[v] = u`, push `v`.
3. Repeat until the queue is empty. Unreached vertices keep distance `−1` (infinity).

![layers](images/bfs-layers.svg)

**Why it is correct:** the queue always holds vertices of at most two consecutive distances `d` and `d + 1`, in that
order. So a vertex at distance `d + 1` is discovered from some vertex at distance `d` before any longer route can reach
it.

![queue](images/bfs-queue.svg)

| Variant | Change |
|---|---|
| path reconstruction | follow `parent` from the target, then reverse |
| **multi-source BFS** | push all sources with distance 0 at the start; also record which source reached each vertex |
| BFS over states | a vertex is a tuple (position, keys, direction, time mod k…); mark visited per state |
| BFS on the reversed graph | distances **to** a target from everyone |
| level by level | process the queue in batches of its current size |

```mermaid
flowchart TD
    A["sources: dist = 0, push"] --> B{"queue empty?"}
    B -- no --> C["pop u"]
    C --> D["for each neighbour v without a distance"]
    D --> E["dist[v] = dist[u] + 1, parent[v] = u, push v"]
    E --> B
    B -- yes --> F["dist[] = shortest edge counts; parents give paths"]
```

## 2. Complexity

| Graph | Time | Memory |
|---|---|---|
| adjacency lists | `O(n + m)` | `O(n)` |
| matrix | `O(n²)` | `O(n)` |
| implicit graph with `S` states, `b` moves each | `O(S · b)` | `O(S)` |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum number of moves / steps / edges" with equal costs | BFS |
| "distance to the nearest X" for every vertex | multi-source BFS from all X |
| puzzles: locks, word ladders, sliding tiles | BFS over states |
| "all vertices within distance k" | BFS stopped at level `k` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| edges with different positive weights | BFS ignores weights | Dijkstra (Phase 6) |
| weights only 0 and 1 | plain BFS is wrong | 0-1 BFS (05.05) |
| negative weights | — | Bellman–Ford (Phase 6) |
| longest path | BFS gives shortest | DAG DP (Phase 9) or hard in general |
| the state space is too large to enumerate | memory blow-up | bidirectional BFS, meet in the middle (01.12), heuristics |

## 5. Pitfalls

- Marking a vertex **when popping** instead of when pushing: vertices enter the queue many times, the cost explodes.
- Forgetting that unreachable vertices keep `−1`.
- Multi-source BFS with a duplicated source: skip it (the implementation does).
- BFS over states: the visited array must cover the **whole state**, not only the position.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bfs.hpp`](../../../cpp/include/graphs/bfs.hpp) | [`bfs_test.cpp`](../../../cpp/tests/graphs/bfs_test.cpp) |
| C# | [`BreadthFirstSearch.cs`](../../../csharp/src/Algorithms/Graphs/BreadthFirstSearch.cs) | [`BreadthFirstSearchTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/BreadthFirstSearchTests.cs) |
| Java | [`BreadthFirstSearch.java`](../../../java/src/main/java/algorithms/graphs/BreadthFirstSearch.java) | [`BreadthFirstSearchTest.java`](../../../java/src/test/java/algorithms/graphs/BreadthFirstSearchTest.java) |

Implemented: `bfs`, `multi_source_bfs` (distance, parent, nearest source), `reconstruct_path`. Tests compare distances
with Floyd–Warshall on 300 random directed and undirected graphs with 1–3 sources, and check every reconstructed path
edge by edge.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 841 · Keys and Rooms](https://leetcode.com/problems/keys-and-rooms/) | Medium | reachability |
| [CSES 1667 · Message Route](https://cses.fi/problemset/task/1667) | Graph Algorithms | shortest path + reconstruction |
| [Codeforces 520B · Two Buttons](https://codeforces.com/problemset/problem/520/B) | 1400 | BFS over numbers |
| [LeetCode 752 · Open the Lock](https://leetcode.com/problems/open-the-lock/) | Medium | BFS over lock states |
| [LeetCode 433 · Minimum Genetic Mutation](https://leetcode.com/problems/minimum-genetic-mutation/) | Medium | implicit graph of strings |
| [LeetCode 127 · Word Ladder](https://leetcode.com/problems/word-ladder/) | Hard | generate neighbours by changing one letter |
| [LeetCode 1129 · Shortest Path with Alternating Colors](https://leetcode.com/problems/shortest-path-with-alternating-colors/) | Medium | state = (vertex, last colour) |
| [Codeforces 1283D · Christmas Trees](https://codeforces.com/problemset/problem/1283/D) | 1800 | multi-source BFS on the integer line |
| [LeetCode 773 · Sliding Puzzle](https://leetcode.com/problems/sliding-puzzle/) | Hard | board as a string state |
| [LeetCode 815 · Bus Routes](https://leetcode.com/problems/bus-routes/) | Hard | BFS over routes, not stops |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1037D · Valid BFS?](https://codeforces.com/problemset/problem/1037/D) | 1700 | [01.01](../../01-core-techniques/01-sorting/README.md) | sort neighbours by position, rerun BFS |
| [LeetCode 847 · Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) | Hard | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | state = (vertex, visited mask), all sources at once |

## 8. Exercises

1. Why must a vertex be marked when it is pushed, not when it is popped?
2. How do you get, for every vertex, the distance **to** a fixed target in a directed graph?
3. In a graph with `n` vertices, how many distinct distance values can the queue hold at one moment?
4. Edges cost 1 or 2. Can you still use plain BFS?

<details>
<summary>Answers</summary>

1. Otherwise a vertex can be pushed once per incoming edge, so the queue holds `O(m)` copies and distances may be set
   from the wrong copy; with marking on push each vertex enters exactly once.
2. Reverse every edge and run BFS from the target.
3. At most two consecutive values, `d` and `d + 1`.
4. Yes after subdividing every weight-2 edge with an extra vertex (`n + m` vertices); or use 0-1 BFS / Dijkstra.

</details>

## References

- [cp-algorithms · Breadth-first search](https://cp-algorithms.com/graph/breadth-first-search.html)
- [USACO Guide · Shortest Paths with Unweighted Edges](https://usaco.guide/gold/bfs)
- CLRS, section 20.2 (Breadth-first search)
