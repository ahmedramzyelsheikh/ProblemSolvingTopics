# 11.02 · Dinic's algorithm

> Dinic's algorithm augments many shortest paths at once. Each **phase** runs one BFS to label vertices by distance
> from the source (the **level graph**), then pushes a **blocking flow** — flow along level-increasing edges until no
> such path is left — with a DFS that never retries a dead edge. There are at most `V` phases, each `O(VE)`, and far
> fewer on the networks that contests use: `O(E √V)` on unit-capacity graphs such as bipartite matching.

---

## 1. The idea

**Level graph.** `level(v)` = BFS distance from `s` in the residual network. Keep only edges `u → v` with
`level(v) = level(u) + 1`: every `s–t` path in this graph is a shortest augmenting path.

**Blocking flow.** Push flow along level-graph paths until every path has a saturated edge. The DFS keeps a pointer
`next[v]` to the first edge of `v` that may still work; an edge that leads nowhere or is saturated is skipped forever
in this phase. That is what makes a phase `O(VE)` instead of `O(E²)`.

**Why few phases.** After a blocking flow, every shortest path in the old level graph is blocked, so the `s–t`
distance strictly increases — at most `V − 1` phases.

![phases](images/phases.svg)

Compare with 11.01: Edmonds–Karp needs three BFS runs for three paths; Dinic pushes the first two paths in a single
phase because they have the same length.

| Network | Bound |
|---|---|
| general | `O(V² E)` |
| unit capacities | `O(E · min(√E, V^(2/3)))` |
| unit network (each vertex has in- or out-degree 1, e.g. bipartite matching) | `O(E √V)` |
| with capacity scaling | `O(V E log C)` |

```mermaid
flowchart TD
    A["BFS from s: levels in the residual network"] --> B{"t reachable?"}
    B -- no --> F["done: max flow; level ≥ 0 = source side of a min cut"]
    B -- yes --> C["next[v] = 0 for every v"]
    C --> D["DFS from s along level(v) = level(u) + 1, advance next[u] past dead edges"]
    D --> E{"pushed > 0?"}
    E -- yes --> D
    E -- no --> A
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| one phase (BFS + blocking flow) | `O(V E)` | `O(V + E)` |
| max flow | `O(V² E)`; `O(E √V)` on unit networks | `O(V + E)` |
| `k` edge-disjoint paths | max flow with unit capacities + decomposition | |

## 3. When to use

| Signal | Use |
|---|---|
| any max-flow problem with `V ≤ 5000`, `E ≤ 10⁵` | Dinic is the default |
| bipartite matching as a flow, `10⁵` edges | Dinic, `O(E √V)` |
| "maximum number of edge-disjoint (vertex-disjoint) routes" | unit capacities (+ vertex splitting) |
| flow limited to `k` units | stop when the total reaches `k` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| very dense graphs with huge capacities in the worst case | `O(V² E)` | push–relabel (highest label), `O(V² √E)` |
| costs on edges | Dinic ignores costs | min-cost max-flow (11.04) |
| only bipartite matching with small code | a flow network is extra setup | Kuhn / Hopcroft–Karp (11.05) |
| repeated max flows with small capacity changes | rerunning from scratch | push the difference into the existing flow |

## 5. Pitfalls

- Forgetting to reset `next[]` at the start of every phase — later phases then skip usable edges.
- Advancing `next[u]` after a **successful** push: the edge may still have capacity; only dead edges are skipped.
- Recursion depth equals the path length (`≤ V`); for `V ≈ 10⁵` long chains, an iterative DFS or a larger stack.
- Building the level graph from capacities instead of **residual** capacities.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dinic.hpp`](../../../cpp/include/flows/dinic.hpp) | [`dinic_test.cpp`](../../../cpp/tests/flows/dinic_test.cpp) |
| C# | [`Dinic.cs`](../../../csharp/src/Algorithms/Flows/Dinic.cs) | [`DinicTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/DinicTests.cs) |
| Java | [`Dinic.java`](../../../java/src/main/java/algorithms/flows/Dinic.java) | [`DinicTest.java`](../../../java/src/test/java/algorithms/flows/DinicTest.java) |

Implemented: `Dinic` (`max_flow` with an optional limit, `levels` of the last BFS), `dinic` and
`edge_disjoint_paths`. Tests compare with Edmonds–Karp on random networks with capacities up to `10⁹`, check
conservation and that the final reachable set is a cut of the same value, and verify disjoint paths edge by edge.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1711 · Distinct Routes](https://cses.fi/problemset/task/1711) | Graph Algorithms | edge-disjoint paths, print them |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1423B · Valuable Paper](https://codeforces.com/problemset/problem/1423/B) | 1900 | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the day, unit-capacity flow as a matching |
| [Codeforces 498C · Array and Operations](https://codeforces.com/problemset/problem/498/C) | 2100 | [03.03](../../03-math/03-factorization-and-divisors/README.md) | one flow per prime, odd ↔ even indices |
| [Codeforces 510E · Fox And Dinner](https://codeforces.com/problemset/problem/510/E) | 2300 | [03.02](../../03-math/02-primes-and-sieves/README.md), [05.08](../../05-graph-traversal/08-bipartite-graphs/README.md) | odd/even bipartite, every vertex degree 2, read the cycles |

## 8. Exercises

1. Follow the diagram: why are `s→a→c→t` and `s→b→d→t` pushed in the same phase but `s→b→d→c→t` is not?
2. Why does the `s–t` distance increase after every phase?
3. Why is it wrong to advance `next[u]` after a successful push?
4. How do you find the maximum number of **vertex**-disjoint paths?

<details>
<summary>Answers</summary>

1. Both have length 3 = `level(t)` in phase 1. The longer path uses `d → c`, which goes from level 2 to level 2 —
   not a level-graph edge; it becomes one in phase 2 after the levels change.
2. A blocking flow saturates an edge on every path of the level graph, and new residual edges go from level `i + 1`
   back to `i`; any remaining `s–t` path must use a non-level edge and is therefore longer.
3. The edge may still have residual capacity left after pushing a smaller amount; skipping it loses flow in this phase.
4. Split every vertex other than `s, t` into `v_in → v_out` with capacity 1, give all original edges capacity 1 (or
   infinity), and run max flow.

</details>

## References

- [cp-algorithms · Maximum flow - Dinic's algorithm](https://cp-algorithms.com/graph/dinic.html)
- [USACO Guide · Maximum Flow](https://usaco.guide/adv/max-flow)
- Dinitz, Y. · Dinitz' Algorithm: The Original Version and Even's Version (2006)
