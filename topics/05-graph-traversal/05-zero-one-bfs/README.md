# 05.05 · 0-1 BFS

> When every edge costs either 0 or 1, a double-ended queue replaces Dijkstra's priority queue: relax a 0-edge and put
> the vertex at the **front**, relax a 1-edge and put it at the **back**. The deque then always holds vertices in
> non-decreasing distance order with at most two distinct values, which is all Dijkstra needs — in `O(n + m)`.

---

## 1. The idea

```
dist[source] = 0; deque = [source]
while deque not empty:
    u = pop_front()
    if u already finalised: continue
    for (v, w) in adj[u]:
        if dist[u] + w < dist[v]:
            dist[v] = dist[u] + w
            w == 0 ? push_front(v) : push_back(v)
```

![deque](images/deque-trace.svg)

**Why it works.** It is Dijkstra with a special priority queue. Popping from the front always yields a vertex with the
minimum tentative distance `d`: the deque holds a block of `d`s followed by a block of `d + 1`s; a 0-edge adds a `d` in
front, a 1-edge adds a `d + 1` at the back. A vertex can be pushed more than once (once per improvement, at most twice
in practice), so skip it when it is popped again.

| Modelling trick | Weight |
|---|---|
| walk on floor, **break a wall** | 0 for free moves, 1 per broken wall |
| follow the arrow in a cell, **change the arrow** | 0 / 1 |
| reverse an edge to make a path exist | original direction 0, reversed 1 |
| switch lanes / modes | 0 to continue, 1 to switch |

```mermaid
flowchart TD
    A["edges cost 0 or 1"] --> B["deque with the source"]
    B --> C["pop front u (skip if final)"]
    C --> D["relax each edge (u, v, w)"]
    D --> E{"w"}
    E -- "0" --> F["push v to the FRONT"]
    E -- "1" --> G["push v to the BACK"]
    F --> C
    G --> C
```

## 2. Complexity

| Method | Time |
|---|---|
| 0-1 BFS | `O(n + m)` |
| Dijkstra on the same graph | `O((n + m) log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum number of walls to break / cells to change / edges to reverse" | 0-1 BFS |
| free moves mixed with moves that cost one unit | 0-1 BFS |
| weights in `{0, 1}` after modelling | 0-1 BFS |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| weights `0 … k` for small `k` | not 0/1 | Dial's algorithm with `k + 1` buckets, or Dijkstra (Phase 6) |
| arbitrary positive weights | — | Dijkstra (Phase 6) |
| all weights equal | the deque is unnecessary | plain BFS (05.02) |
| negative weights | — | Bellman–Ford (Phase 6) |

## 5. Pitfalls

- Marking vertices visited when **pushed** (as in BFS) is wrong here: a later 0-edge can still improve them.
- Not skipping already-final vertices when popped twice.
- Comparing with `≤` instead of `<` while relaxing causes needless pushes.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`zero_one_bfs.hpp`](../../../cpp/include/graphs/zero_one_bfs.hpp) | [`zero_one_bfs_test.cpp`](../../../cpp/tests/graphs/zero_one_bfs_test.cpp) |
| C# | [`ZeroOneBfs.cs`](../../../csharp/src/Algorithms/Graphs/ZeroOneBfs.cs) | [`ZeroOneBfsTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/ZeroOneBfsTests.cs) |
| Java | [`ZeroOneBfs.java`](../../../java/src/main/java/algorithms/graphs/ZeroOneBfs.java) | [`ZeroOneBfsTest.java`](../../../java/src/test/java/algorithms/graphs/ZeroOneBfsTest.java) |

Implemented: `zero_one_bfs` (rejects weights other than 0 and 1). Tests compare with `n` rounds of edge relaxation on
300 random directed graphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1824 · Minimum Sideway Jumps](https://leetcode.com/problems/minimum-sideway-jumps/) | Medium | moving forward 0, switching lanes 1 |
| [Codeforces 1340C · Nastya and Unexpected Guest](https://codeforces.com/problemset/problem/1340/C) | 2400 | state (island, time in the green light), 0-1 edges |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2290 · Minimum Obstacle Removal to Reach Corner](https://leetcode.com/problems/minimum-obstacle-removal-to-reach-corner/) | Hard | [05.04](../04-grid-graphs/README.md) | grid, entering an obstacle costs 1 |
| [LeetCode 1368 · Minimum Cost to Make at Least One Valid Path in a Grid](https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/) | Hard | [05.04](../04-grid-graphs/README.md) | follow the arrow 0, change it 1 |
| [Codeforces 173B · Chamber of Secrets](https://codeforces.com/problemset/problem/173/B) | 1800 | [05.04](../04-grid-graphs/README.md) | rows and columns as vertices, magic columns cost 1 |
| [Codeforces 1063B · Labyrinth](https://codeforces.com/problemset/problem/1063/B) | 1800 | [05.04](../04-grid-graphs/README.md) | left moves cost 1, others 0 (right count follows) |
| [Codeforces 590C · Three States](https://codeforces.com/problemset/problem/590/C) | 2200 | [05.04](../04-grid-graphs/README.md) | 0-1 BFS from each state, combine at the best cell |

## 8. Exercises

1. Why does a vertex possibly enter the deque twice, and why is that harmless?
2. Model "reverse as few edges as possible so that a path 1 → n exists" as a 0-1 graph.
3. Weights are in `{0, 1, 2}`. How can you still use a deque-based method?

<details>
<summary>Answers</summary>

1. It may first be pushed at the back with `d + 1` and later improved to `d` through a 0-edge and pushed at the front.
   The second copy is popped later and skipped because the vertex is already final.
2. For every original edge `u → v` add `u → v` with weight 0 and `v → u` with weight 1; the 0-1 distance from 1 to `n`
   is the answer.
3. Subdivide each weight-2 edge into two weight-1 edges through a new vertex, or use Dial's algorithm with 3 buckets.

</details>

## References

- [cp-algorithms · 0-1 BFS](https://cp-algorithms.com/graph/01_bfs.html)
- [USACO Guide · Shortest Paths with Unweighted Edges (0/1 BFS section)](https://usaco.guide/gold/bfs)
