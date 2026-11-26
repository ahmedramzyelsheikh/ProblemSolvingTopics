# 06.06 · Strongly connected components

> In a directed graph, `u` and `v` are strongly connected when each can reach the other. The strongly connected
> components (SCCs) partition the vertices, and contracting each SCC to one vertex always leaves a **DAG** — the
> condensation. Tarjan's algorithm finds all SCCs in one DFS with low-links; Kosaraju's uses two DFS passes. Both run
> in `O(n + m)` and are the gateway to 2-SAT and to "DP on a graph with cycles".

---

## 1. The idea

![scc](images/scc-condensation.svg)

**Kosaraju (two passes).**

1. DFS the graph and record vertices in order of **finishing**.
2. On the **reversed** graph, take vertices in decreasing finishing order; each search from an unassigned vertex
   collects exactly one SCC.

The vertex that finishes last lies in a source component of the condensation; in the reversed graph that component is a
sink, so the search cannot leak out of it.

**Tarjan (one pass).** Keep a stack of visited vertices that are not yet assigned to an SCC. `low[u]` is the smallest
DFS index reachable from `u`'s subtree through tree edges plus one edge to a vertex **still on the stack**. When
`low[u] == index[u]`, `u` is the root of an SCC: pop the stack down to `u`.

Tarjan emits SCCs in **reverse topological order** (sinks first). The implementation renumbers them so that every
condensation edge goes from a smaller id to a larger one; Kosaraju naturally finds them in topological order.

```mermaid
flowchart TD
    A["directed graph"] --> B{"method"}
    B -- Tarjan --> C["one DFS: index, low, stack"]
    C --> D["low[u] == index[u] → pop an SCC"]
    B -- Kosaraju --> E["DFS: finishing order"]
    E --> F["reverse graph, decreasing finish: each search = one SCC"]
    D --> G["condensation DAG (ids in topological order)"]
    F --> G
    G --> H["DP / counting / 2-SAT on the DAG"]
```

## 2. Complexity

| Algorithm | Time | Memory |
|---|---|---|
| Tarjan | `O(n + m)` | `O(n)` extra |
| Kosaraju | `O(n + m)` | the reversed graph `O(n + m)` |
| condensation DAG | `O(n + m)` (deduplicated edges `O(m log m)`) | `O(n + m)` |

## 3. When to use

| Signal | Use |
|---|---|
| "can every city reach every other city?" | one SCC? |
| "groups where everyone reaches everyone" | SCCs |
| cycles everywhere but you need a DAG for DP | condensation, then DP (Phase 9) |
| boolean constraints of two literals | 2-SAT (06.07) |
| "minimum edges to add to make it strongly connected" | `max(sources, sinks)` of the condensation |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| undirected graph | SCC = connected component | DFS / DSU (05.03, 04.05) |
| "edges whose removal disconnects" (undirected) | different notion | bridges (06.08) |
| only "is there a cycle" | full SCC is more than needed | three-colour DFS (05.07) |

## 5. Pitfalls

- Recursive Tarjan on `2 · 10⁵` vertices overflows the stack — the implementation is iterative.
- Updating `low[u]` from a visited vertex that is **no longer on the stack** (already in a finished SCC) is wrong.
- Forgetting that Tarjan's order is reversed topological order.
- Duplicate condensation edges: deduplicate if the DAG is used for counting.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`strongly_connected_components.hpp`](../../../cpp/include/graph_algorithms/strongly_connected_components.hpp) | [`strongly_connected_components_test.cpp`](../../../cpp/tests/graph_algorithms/strongly_connected_components_test.cpp) |
| C# | [`StronglyConnectedComponents.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/StronglyConnectedComponents.cs) | [`StronglyConnectedComponentsTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/StronglyConnectedComponentsTests.cs) |
| Java | [`StronglyConnectedComponents.java`](../../../java/src/main/java/algorithms/graphalgorithms/StronglyConnectedComponents.java) | [`StronglyConnectedComponentsTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/StronglyConnectedComponentsTest.java) |

Implemented: iterative `tarjan_scc` and `kosaraju_scc`, both returning component ids in topological order and the
deduplicated condensation DAG. Tests compare with mutual reachability (transitive closure) on 300 random graphs and
check that every edge goes forward in the order.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1682 · Flight Routes Check](https://cses.fi/problemset/task/1682) | Graph Algorithms | one SCC? otherwise print a missing pair |
| [CSES 1683 · Planets and Kingdoms](https://cses.fi/problemset/task/1683) | Graph Algorithms | label the SCCs |
| [Library Checker scc · Strongly Connected Components](https://judge.yosupo.jp/problem/scc) | graph | SCCs in topological order |
| [Codeforces 427C · Checkposts](https://codeforces.com/problemset/problem/427/C) | 1700 | cheapest vertex per SCC, count ties |
| [Codeforces 999E · Reachability from the Capital](https://codeforces.com/problemset/problem/999/E) | 2000 | sources of the condensation |
| [Codeforces 949C · Data Center Maintenance](https://codeforces.com/problemset/problem/949/C) | 1900 | smallest sink SCC |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1213F · Unstable String Sort](https://codeforces.com/problemset/problem/1213/F) | 2100 | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | SCCs of the order constraints, letters along the topological order |

## 8. Exercises

1. Find the SCCs of `0→1, 1→2, 2→0, 2→3, 3→4`.
2. A condensation has 3 source components and 5 sink components. How many edges make the graph strongly connected?
3. Why must Tarjan ignore edges to vertices that are already in a finished SCC?
4. Which component does Kosaraju's second pass find first, and why?

<details>
<summary>Answers</summary>

1. `{0, 1, 2}`, `{3}`, `{4}`.
2. `max(3, 5) = 5` (and 0 if the graph is already one SCC).
3. Such a vertex cannot reach back to `u` (otherwise it would be in `u`'s SCC), so it must not lower `low[u]`.
4. A component that is a **source** of the condensation: it contains the vertex that finished last, and in the reversed
   graph no edge leaves it.

</details>

## References

- [cp-algorithms · Strongly connected components and condensation graph](https://cp-algorithms.com/graph/strongly-connected-components.html)
- [USACO Guide · Strongly Connected Components](https://usaco.guide/adv/SCC)
