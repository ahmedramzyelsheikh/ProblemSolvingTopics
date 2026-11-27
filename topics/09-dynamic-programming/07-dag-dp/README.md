# 09.07 · DP on DAGs

> Every DP is a DAG in disguise: states are vertices, transitions are arcs, and "evaluate smaller states first" means
> a topological order. When the graph is given explicitly — tasks with prerequisites, one-way flights, a grid where
> values must increase — process vertices in topological order (05.06) and relax each outgoing arc once: longest and
> shortest paths, path counts and "best path with a property" in `O(V + E)`, even with negative weights.

---

## 1. The idea

```
order = topological order (Kahn's algorithm)
dist[source] = 0, others = none
for v in order:
    if dist[v] is none: continue
    for arc v → w with weight c: dist[w] = best(dist[w], dist[v] + c); parent[w] = v
```

![topological order](images/topological-order.svg)

| Question | Combine | Start |
|---|---|---|
| longest path | `max` | `−∞`, source 0 |
| shortest path (any sign) | `min` | `+∞`, source 0 |
| number of paths | `+` (mod p) | source 1 |
| longest path with the most / fewest arcs among ties | compare pairs | lexicographic |

**Implicit DAGs.** Memoised recursion (top-down) computes the same thing without building the order — e.g. "longest
increasing path in a matrix": arcs go from a cell to a larger neighbour, which can never cycle.

**DAG of shortest paths.** After Dijkstra (06.01), the arcs with `dist[u] + w = dist[v]` form a DAG; counting
shortest paths, or minimum / maximum arcs on a shortest path, is DP on it in order of `dist`.

```mermaid
flowchart TD
    A["states and transitions without cycles"] --> B{"order known (indices, values, lengths)?"}
    B -- yes --> C["loop in that order"]
    B -- no --> D["topological order (05.06) or memoised DFS"]
    C --> E["relax every arc once"]
    D --> E
    E --> F["longest / shortest / count / parent pointers"]
```

## 2. Complexity

| Step | Cost |
|---|---|
| topological order | `O(V + E)` |
| one DP pass | `O(V + E)` |
| memoised DFS | `O(V + E)` (recursion depth up to `V`) |

## 3. When to use

| Signal | Use |
|---|---|
| prerequisites / one-way roads, "longest route" | longest path in order |
| "how many routes from 1 to n" | counting in order |
| shortest paths with negative arcs but no cycles | DAG relaxation (no Bellman–Ford needed) |
| cells / items with a strict order between neighbours | implicit DAG + memo |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the graph has cycles | no order exists | shortest paths (06.01, 06.02); longest simple path is NP-hard |
| cycles only inside strongly connected parts | — | condense SCCs (06.06), then DAG DP |
| non-negative weights, cycles allowed, shortest path | — | Dijkstra (06.01) |

## 5. Pitfalls

- Relaxing from vertices that are not reachable (`−∞ + w` overflows or produces garbage).
- Recursive DFS for the order on `10⁵` vertices: stack overflow; use Kahn's algorithm.
- Forgetting to detect a cycle when the statement does not guarantee a DAG.
- Rebuilding the route from `parent` without stopping at the source.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dag_dp.hpp`](../../../cpp/include/dynamic_programming/dag_dp.hpp) | [`dag_dp_test.cpp`](../../../cpp/tests/dynamic_programming/dag_dp_test.cpp) |
| C# | [`DagDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/DagDp.cs) | [`DagDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/DagDpTests.cs) |
| Java | [`DagDp.java`](../../../java/src/main/java/algorithms/dp/DagDp.java) | [`DagDpTest.java`](../../../java/src/test/java/algorithms/dp/DagDpTest.java) |

Implemented: `dag_order` (Kahn, cycle detection), `longest_paths`, `shortest_paths`, `path_to` and `count_paths`.
Tests compare with walking every path of random DAGs with negative weights.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 403 · Frog Jump](https://leetcode.com/problems/frog-jump/) | Hard | implicit DAG of (stone, last jump) |
| [LeetCode 1340 · Jump Game V](https://leetcode.com/problems/jump-game-v/) | Hard | memoised DFS on an implicit DAG |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1680 · Longest Flight Route](https://cses.fi/problemset/task/1680) | Graph Algorithms | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | longest path + route |
| [CSES 1681 · Game Routes](https://cses.fi/problemset/task/1681) | Graph Algorithms | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | count paths |
| [LeetCode 2050 · Parallel Courses III](https://leetcode.com/problems/parallel-courses-iii/) | Hard | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | longest weighted path |
| [LeetCode 329 · Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) | Hard | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | grid as an implicit DAG |
| [LeetCode 1857 · Largest Color Value in a Directed Graph](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/) | Hard | [05.06](../../05-graph-traversal/06-topological-sort/README.md), [05.07](../../05-graph-traversal/07-cycle-detection/README.md) | 26 counts per vertex, detect cycles |
| [Codeforces 721C · Journey](https://codeforces.com/problemset/problem/721/C) | 1800 | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | state (vertex, visited count), minimum time |
| [CSES 1202 · Investigation](https://cses.fi/problemset/task/1202) | Graph Algorithms | [06.01](../../06-graph-algorithms/01-dijkstra/README.md) | DP on the shortest-path DAG |

## 8. Exercises

1. In the diagram, why is `best[3] = 6` even though `0 → 2 → 3` is shorter?
2. Why does DAG relaxation handle negative weights while Dijkstra does not?
3. How do you count paths from `s` to `t` that use exactly `k` arcs?
4. Write the DP for "number of shortest paths from 1 to `n`" after Dijkstra.

<details>
<summary>Answers</summary>

1. We compute **longest** paths: `0 → 1 → 3 = 2 + 4 = 6` beats `0 → 2 → 3 = 1 + 2 = 3`.
2. When `v` is processed, every arc into it has already been relaxed (topological order), so `dist[v]` is final
   regardless of signs. Dijkstra relies on "the smallest tentative distance is final", which negative arcs break.
3. Add the arc count to the state: `ways[v][c]`, processed in topological order with `c` increasing.
4. Sort vertices by `dist`; `cnt[1] = 1`; for every arc `u → v` with `dist[u] + w = dist[v]`, `cnt[v] += cnt[u]`.

</details>

## References

- [cp-algorithms · Topological Sorting](https://cp-algorithms.com/graph/topological-sort.html)
- [USACO Guide · Topological Sort (DP section)](https://usaco.guide/gold/toposort)
- [Wikipedia · Longest path problem (acyclic graphs)](https://en.wikipedia.org/wiki/Longest_path_problem)
