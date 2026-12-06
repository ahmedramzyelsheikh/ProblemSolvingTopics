# 11.04 · Min-cost max-flow

> Give every edge a cost per unit of flow. Among all maximum flows (or all flows of a required size), find the
> cheapest. **Successive shortest paths** always augments along the cheapest residual path; with vertex **potentials**
> every search after the first is a Dijkstra on non-negative reduced costs. Assignment, transportation, "`k` disjoint
> paths of minimum total length" and many scheduling problems are min-cost flows.

---

## 1. The idea

In the residual network the reverse edge of `u → v` (cost `c`) has cost `−c`: undoing a unit refunds its cost.

**Successive shortest paths.** Start from zero flow. Repeatedly find the cheapest `s → t` path in the residual network
and push its bottleneck. A flow is a minimum-cost flow of its value exactly when its residual network has **no
negative-cost cycle**; augmenting along a shortest path keeps that true, so every intermediate flow is optimal for its
value — stopping early at `k` units gives the cheapest flow of value `k`.

![shortest paths](images/shortest-paths.svg)

**Potentials.** Residual costs can be negative, so plain Dijkstra is not allowed. Keep a potential `h(v)` and use the
**reduced cost** `c(u, v) + h(u) − h(v)`, which is `≥ 0` on every residual edge when `h` is the previous shortest
distance (the same trick as Johnson, 06.04). The first potentials come from one Bellman–Ford (negative edge costs are
fine; negative cycles are not). After each Dijkstra, `h(v) += dist(v)`, and the real path cost is `h(t) − h(s)`.

| Model | Network |
|---|---|
| assignment of `n` workers to `n` jobs | `s → worker (1, 0)`, `worker → job (1, cost)`, `job → t (1, 0)` |
| transportation (supplies, demands) | `s → supplier (supply, 0)`, `supplier → customer (∞, cost)`, `customer → t (demand, 0)` |
| `k` edge-disjoint paths of minimum total length | unit capacities, edge length as cost, stop at flow `k` |
| maximise profit instead of cost | negate the profits |
| "use at most once per day" with time | a time-expanded network |

```mermaid
flowchart TD
    A["Bellman–Ford from s: potentials h"] --> B["Dijkstra with reduced costs c + h(u) − h(v)"]
    B --> C{"t reachable?"}
    C -- no --> F["done: max flow at minimum cost"]
    C -- yes --> D["h(v) += dist(v); path cost = h(t) − h(s)"]
    D --> E["push the bottleneck (or what is left of the limit)"]
    E --> B
```

## 2. Complexity

| Version | Time |
|---|---|
| successive shortest paths with Bellman–Ford / SPFA each round | `O(F · V · E)` |
| with Dijkstra and potentials | `O(V E + F · E log V)` (`F` = flow value, or the number of augmentations) |
| capacity scaling / cost scaling | polynomial, rarely needed in contests |

## 3. When to use

| Signal | Use |
|---|---|
| a flow problem where routes have prices | min-cost max-flow |
| "assign / match / transport at minimum (maximum) total cost" | min-cost flow, or Hungarian for square assignment (11.06) |
| "exactly `k` units / `k` paths, cheapest" | stop when the flow reaches `k` |
| a convex cost per unit (cost grows with the amount) | parallel edges with increasing costs |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| dense `n × n` assignment | `O(n³ log n)` with flows | Hungarian `O(n³)` (11.06) |
| negative cycles in the input | successive shortest paths assumes none | cycle canceling, or saturate negative edges first (11.07) |
| flow value in the millions with few distinct path costs | one augmentation per unit is slow | capacity scaling, or push whole bottlenecks (already done here) |
| no costs | extra work | Dinic (11.02) |

## 5. Pitfalls

- Running Dijkstra on raw costs when reverse edges have negative costs.
- Forgetting the initial Bellman–Ford when the input has negative edge costs.
- Computing the path cost from reduced distances without adding back `h(t) − h(s)`.
- Overflow: `flow × cost` can exceed 32 bits easily.
- Maximising profit by negating costs and then forgetting to negate the answer back.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`min_cost_flow.hpp`](../../../cpp/include/flows/min_cost_flow.hpp) | [`min_cost_flow_test.cpp`](../../../cpp/tests/flows/min_cost_flow_test.cpp) |
| C# | [`MinCostFlow.cs`](../../../csharp/src/Algorithms/Flows/MinCostFlow.cs) | [`MinCostFlowTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/MinCostFlowTests.cs) |
| Java | [`MinCostFlow.java`](../../../java/src/main/java/algorithms/flows/MinCostFlow.java) | [`MinCostFlowTest.java`](../../../java/src/test/java/algorithms/flows/MinCostFlowTest.java) |

Implemented: `MinCostFlow` (`add_edge`, `solve` with an optional flow limit, `flow` per edge) and
`assignment_by_flow`. Tests check on random networks with negative edge costs that the flow is maximum (against
Dinic), that the reported cost matches the edges, and that the residual network has no negative cycle — the optimality
certificate; assignments are compared with every permutation.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2121 · Parcel Delivery](https://cses.fi/problemset/task/2121) | Advanced Techniques | send exactly `k` units at minimum cost |
| [CSES 2130 · Distinct Routes II](https://cses.fi/problemset/task/2130) | Advanced Techniques | `k` edge-disjoint paths of minimum total length |
| [LeetCode 2172 · Maximum AND Sum of Array](https://leetcode.com/problems/maximum-and-sum-of-array/) | Hard | numbers → slots with capacity 2, maximise |
| [Codeforces 237E · Build String](https://codeforces.com/problemset/problem/237/E) | 2000 | strings → letters, cost per string |
| [Codeforces 863F · Almost Permutation](https://codeforces.com/problemset/problem/863/F) | 2200 | convex cost `cnt²` as parallel edges |
| [Codeforces 277E · Binary Tree on Plane](https://codeforces.com/problemset/problem/277/E) | 2400 | each parent takes at most 2 children, real costs |
| [Codeforces 1913E · Matrix Problem](https://codeforces.com/problemset/problem/1913/E) | 2400 | row and column sums, cost of flipping a cell |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1061E · Politics](https://codeforces.com/problemset/problem/1061/E) | 2600 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | subtree constraints of two trees as capacities |

## 8. Exercises

1. Follow the diagram: why is the third path more expensive than the first two, and why does that never go the other
   way?
2. Model "each of `n` tasks needs one of `m` machines, machine `j` can run `c_j` tasks, task `i` on machine `j` costs
   `w_ij`".
3. Why are reduced costs non-negative on every residual edge after updating the potentials?
4. How do you find the cheapest flow of value exactly `k`, and how do you detect that it does not exist?

<details>
<summary>Answers</summary>

1. The cheap paths (cost 3) are used first; once they are saturated only the cost-4 path remains. Shortest path
   distances in the residual network never decrease between rounds, so path costs come out sorted.
2. `s → task (1, 0)`, `task → machine (1, w_ij)`, `machine j → t (c_j, 0)`, run min-cost flow and require flow `n`.
3. With `h = dist`, `dist(v) ≤ dist(u) + c(u, v)` for every residual edge, so `c + h(u) − h(v) ≥ 0`; edges on the
   shortest path have reduced cost 0, so their new reverse edges also have reduced cost 0.
4. Run `solve(s, t, k)`; if the returned flow is smaller than `k`, no flow of value `k` exists.

</details>

## References

- [cp-algorithms · Minimum-cost flow - Successive shortest path algorithm](https://cp-algorithms.com/graph/min_cost_flow.html)
- [USACO Guide · Minimum Cost Flow](https://usaco.guide/adv/min-cost-flow)
- Ahuja, R. K., Magnanti, T. L. and Orlin, J. B. · Network Flows, chapter 9
