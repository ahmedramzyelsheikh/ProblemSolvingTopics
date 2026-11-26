# 06.01 · Dijkstra's algorithm

> With non-negative edge weights, the unvisited vertex with the smallest tentative distance already has its final
> distance — nothing that goes through other unvisited vertices can be shorter. Dijkstra's algorithm repeatedly fixes
> that vertex and relaxes its edges. With a binary heap it runs in `O((n + m) log n)`; with a plain array scan it runs
> in `O(n²)`, which is better for dense graphs.

---

## 1. The idea

```
dist[s] = 0, all others ∞; heap = {(0, s)}
while heap not empty:
    (d, u) = pop minimum
    if d != dist[u]: continue            ← stale entry (lazy deletion)
    for (v, w) in adj[u]:
        if d + w < dist[v]: dist[v] = d + w, parent[v] = u, push (dist[v], v)
```

![tree](images/shortest-path-tree.svg)

**Why it is correct.** When `u` is popped with distance `d`, every other unfinished vertex has tentative distance `≥ d`.
Any path to `u` that leaves the finished set must pass through such a vertex and then add non-negative weights, so it
cannot beat `d`. This argument **breaks with a negative edge**.

![heap](images/heap-trace.svg)

| Version | Use when |
|---|---|
| binary heap + lazy deletion (implemented) | sparse graphs, `m` up to a few million |
| `O(n²)` array scan (implemented as `dijkstra_dense`) | dense graphs, `m ≈ n²`, `n ≤ ~5000` |
| `set`-based with decrease-key | same complexity as the heap, more constant |
| over states `(vertex, extra)` | discounts used, fuel left, parity, `k` free edges |

**Variants of the same greedy.** Replace `+` and `min` by another monotone combination: maximum probability (multiply,
`max`), bottleneck / minimax paths (`max` of edges, then `min`), earliest arrival with waiting.

```mermaid
flowchart TD
    A["dist[s] = 0, heap = {(0, s)}"] --> B{"heap empty?"}
    B -- no --> C["pop (d, u)"]
    C --> D{"d == dist[u]?"}
    D -- no --> B
    D -- yes --> E["for each edge u → v, w ≥ 0"]
    E --> F["if d + w < dist[v]: update, parent, push"]
    F --> B
    B -- yes --> G["dist[] final; parents form the shortest-path tree"]
```

## 2. Complexity

| Version | Time | Memory |
|---|---|---|
| binary heap, lazy deletion | `O((n + m) log m)` | `O(n + m)` |
| dense array scan | `O(n²)` | `O(n²)` input |
| on a state graph with `k` states per vertex | `O(k (n + m) log)` | `O(k n)` |

## 3. When to use

| Signal | Use |
|---|---|
| positive weights, shortest route / time / cost from one source | Dijkstra |
| "with at most one discount", "using `k` coupons" | Dijkstra over (vertex, coupons used) |
| maximum probability / reliability path | Dijkstra with multiplication and `max` |
| minimise the largest edge on a path | minimax Dijkstra (or MST, 06.05) |
| complete graph on points | dense `O(n²)` version |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| any negative edge | the greedy proof fails | Bellman–Ford (06.02), or potentials (06.04) |
| all weights equal | heap is overhead | BFS (05.02) |
| weights 0 and 1 | heap is overhead | 0-1 BFS (05.05) |
| all pairs, `n ≤ 400` | `n` Dijkstras are fine but more code | Floyd–Warshall (06.03) |
| longest path | not monotone | DAG DP (Phase 9) |

## 5. Pitfalls

- Missing the stale-entry check makes the algorithm `O(m²)` on adversarial inputs.
- `int` distances overflow with weights up to `10⁹` — use 64-bit.
- Using `∞ = INT_MAX` and then `∞ + w` overflows; skip unreachable vertices or use a sentinel check.
- In Java, `PriorityQueue<long[]>` with a comparator that subtracts longs can overflow — use `Long.compare`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dijkstra.hpp`](../../../cpp/include/graph_algorithms/dijkstra.hpp) | [`dijkstra_test.cpp`](../../../cpp/tests/graph_algorithms/dijkstra_test.cpp) |
| C# | [`Dijkstra.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/Dijkstra.cs) | [`DijkstraTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/DijkstraTests.cs) |
| Java | [`Dijkstra.java`](../../../java/src/main/java/algorithms/graphalgorithms/Dijkstra.java) | [`DijkstraTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/DijkstraTest.java) |

Implemented: `dijkstra` (heap, lazy deletion, parents), `dijkstra_dense` (`O(n²)`), `path_to`; shared `WeightedEdge`,
`weighted_graph`, `kUnreachable` in `weighted.hpp`. Tests compare with `n` rounds of relaxation on 300 random directed
and undirected multigraphs and check the weight of every reconstructed path.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 743 · Network Delay Time](https://leetcode.com/problems/network-delay-time/) | Medium | max of all distances |
| [CSES 1671 · Shortest Routes I](https://cses.fi/problemset/task/1671) | Graph Algorithms | heap Dijkstra, `10⁵` vertices |
| [Library Checker shortest_path · Shortest Path](https://judge.yosupo.jp/problem/shortest_path) | graph | distance and the path |
| [LeetCode 1514 · Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/) | Medium | multiply and maximise |
| [LeetCode 778 · Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/) | Hard | minimax path |
| [CSES 1195 · Flight Discount](https://cses.fi/problemset/task/1195) | Graph Algorithms | state = (city, discount used) |
| [LeetCode 1976 · Number of Ways to Arrive at Destination](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/) | Medium | count shortest paths while relaxing |
| [LeetCode 882 · Reachable Nodes In Subdivided Graph](https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/) | Hard | distances then count partial edges |
| [Codeforces 20C · Dijkstra?](https://codeforces.com/problemset/problem/20/C) | 1900 | print the path |
| [Codeforces 1076D · Edge Deletion](https://codeforces.com/problemset/problem/1076/D) | 1800 | keep `k` edges of the shortest-path tree |
| [Codeforces 545E · Paths and Trees](https://codeforces.com/problemset/problem/545/E) | 2000 | lightest shortest-path tree |
| [CSES 1196 · Flight Routes](https://cses.fi/problemset/task/1196) | Graph Algorithms | `k` shortest walks: pop each vertex up to `k` times |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2577 · Minimum Time to Visit a Cell In a Grid](https://leetcode.com/problems/minimum-time-to-visit-a-cell-in-a-grid/) | Hard | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | grid Dijkstra with waiting parity |
| [LeetCode 2812 · Find the Safest Path in a Grid](https://leetcode.com/problems/find-the-safest-path-in-a-grid/) | Medium | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | multi-source BFS for safety, then maximin Dijkstra |

## 8. Exercises

1. Show a graph with one negative edge where Dijkstra returns a wrong distance.
2. Why does the heap version stay correct with duplicate (stale) heap entries?
3. When is the `O(n²)` version faster than the heap version?
4. How do you count the number of shortest paths from `s` to every vertex?

<details>
<summary>Answers</summary>

1. Edges `s → a` (1), `s → b` (2), `b → a` (−2). Dijkstra finalises `a` with 1 before relaxing `b`; the true distance is 0.
2. A stale entry has `d > dist[u]` and is skipped; the valid entry for `u` (pushed when `dist[u]` last improved) is
   popped first because it is smaller.
3. When `m ≈ n²`: `O(n²)` beats `O(n² log n)`.
4. Keep `ways[v]`; when `d + w < dist[v]` set `ways[v] = ways[u]`, when `d + w == dist[v]` add `ways[u]` — processed in
   the order vertices are finalised.

</details>

## References

- [cp-algorithms · Dijkstra's algorithm](https://cp-algorithms.com/graph/dijkstra.html)
- [cp-algorithms · Dijkstra on sparse graphs](https://cp-algorithms.com/graph/dijkstra_sparse.html)
- [USACO Guide · Shortest Paths with Non-Negative Edge Weights](https://usaco.guide/gold/shortest-paths)
