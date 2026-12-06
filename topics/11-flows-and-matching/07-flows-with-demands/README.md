# 11.07 · Flows with demands

> Sometimes an edge must carry **at least** `low` units as well as at most `high`. Lower bounds turn "is there any
> valid flow?" into a real question. The classic reduction pays every lower bound up front, notes how unbalanced that
> leaves each vertex, and lets an ordinary max flow from a new source `S'` to a new sink `T'` repair the imbalance.
> From there: feasible circulations, feasible `s–t` flows, and the maximum and minimum flow under the bounds.

---

## 1. The idea

**Reduction.** For every edge `u → v` with bounds `[low, high]`:

1. Put `low` units on it immediately: `v` receives `low`, `u` sends `low`.
2. In the new network the edge only has the **optional** part: capacity `high − low`.

Now vertex `v` has an excess `e(v)` = (lower bounds in) − (lower bounds out). Add `S' → v` with capacity `e(v)` when
`e(v) > 0` and `v → T'` with capacity `−e(v)` when `e(v) < 0`. A circulation within the bounds exists **exactly when
the max flow from `S'` to `T'` saturates every `S'` edge**; the flow on an original edge is then `low` + its flow in
the new network.

![reduction](images/reduction.svg)

| Problem | Construction |
|---|---|
| feasible circulation | the reduction as is |
| feasible `s–t` flow (any value) | add `t → s` with capacity `∞`, then check a circulation |
| maximum `s–t` flow | feasible flow of value `f₀` (on `t → s`); remove `t → s`; add the max flow `s → t` in the residual network |
| minimum `s–t` flow | the same, but subtract the max flow `t → s` in the residual network |
| min-cost flow with lower bounds | the reduction with costs, then min-cost flow from `S'` to `T'` (11.04) |

```mermaid
flowchart TD
    A["edges with [low, high]"] --> B["capacity high − low; excess(v) += low in − low out"]
    B --> C["S' → v (excess > 0), v → T' (excess < 0)"]
    C --> D{"s–t problem?"}
    D -- yes --> E["add t → s with capacity ∞"]
    D -- no --> F
    E --> F["max flow S' → T'"]
    F --> G{"all S' edges saturated?"}
    G -- no --> H["infeasible"]
    G -- yes --> I["feasible; for max / min, push s → t or t → s in the residual"]
```

## 2. Complexity

Two or three max-flow runs on `V + 2` vertices and `E + V + 1` edges — the cost of the max-flow algorithm used
(Dinic, 11.02).

## 3. When to use

| Signal | Use |
|---|---|
| "every edge must be used at least once / between `l` and `r` times" | lower bounds |
| "each road must carry at least `k` units, minimise the total" | minimum flow with demands |
| supplies and demands at vertices that must balance | `S'`/`T'` edges directly (a `b`-flow) |
| "cover every edge of a DAG with the fewest paths" (paths may share vertices) | minimum flow with `low = 1` on every edge |
| colour/orient things so that counts at vertices stay in ranges | flows with demands at vertices |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| no lower bounds | the reduction is unnecessary | plain max flow (11.02) |
| costs with lower bounds | feasibility alone ignores cost | the reduction + min-cost flow (11.04) |
| bounds on vertices instead of edges | vertices have no capacity | split `v` into `v_in → v_out` with the bounds |

## 5. Pitfalls

- Adding the `t → s` edge for a pure circulation problem (it changes the question).
- Checking feasibility by the total flow value instead of saturation of the `S'` edges (the same thing only when you
  compare with the sum of positive excesses).
- Forgetting to add `low` back when reporting the flow on an edge.
- Minimum flow overshooting below zero: when the problem wants a flow from `s` to `t`, stop the `t → s` push at the
  current value (the implementation passes it as a limit).
- An "infinite" `t → s` capacity smaller than the real flow.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`flow_with_demands.hpp`](../../../cpp/include/flows/flow_with_demands.hpp) | [`flow_with_demands_test.cpp`](../../../cpp/tests/flows/flow_with_demands_test.cpp) |
| C# | [`FlowWithDemands.cs`](../../../csharp/src/Algorithms/Flows/FlowWithDemands.cs) | [`FlowWithDemandsTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/FlowWithDemandsTests.cs) |
| Java | [`FlowWithDemands.java`](../../../java/src/main/java/algorithms/flows/FlowWithDemands.java) | [`FlowWithDemandsTest.java`](../../../java/src/test/java/algorithms/flows/FlowWithDemandsTest.java) |

Implemented: `FlowWithDemands` (`add_edge(u, v, low, high)`, `feasible_circulation`, `max_flow`, `min_flow`, and the
flow on every edge). Tests enumerate every integer assignment of flows on up to 5 edges and compare feasibility and the
maximum and minimum values, then check bounds and conservation of the returned flows.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 704D · Captain America](https://codeforces.com/problemset/problem/704/D) | 3100 | rows and columns as vertices with count ranges, maximum flow with demands |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker min_cost_b_flow · Minimum Cost b-flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | graph | [11.04](../04-min-cost-max-flow/README.md) | supplies, demands and lower bounds with costs |
| [Codeforces 1288F · Red-Blue Graph](https://codeforces.com/problemset/problem/1288/F) | 2900 | [11.04](../04-min-cost-max-flow/README.md) | vertex colours as degree bounds, cheapest feasible flow |

## 8. Exercises

1. Check the diagram's circulation: does every vertex balance, and is every edge inside its bounds?
2. Change `b → c` to `[3, 3]`. Is the circulation still feasible?
3. How do you find the fewest paths in a DAG that together use every edge (paths may share vertices and edges)?
4. Why is a minimum flow found by pushing **from `t` to `s`**?

<details>
<summary>Answers</summary>

1. `a`: in 2 (from `c`), out 2; `b`: in 2, out 2 + 0; `c`: in 2, out 2. All flows lie in their ranges.
2. Yes. With `b → c = 3`, vertex `c` forces `c → a = 3`; at `b`, `a → b = 3 + (b → a)`, so `a → b = 3` and
   `b → a = 0` (or `a → b = 4, b → a = 1`, …) balance every vertex within the bounds.
3. Lower bound 1 and upper bound `∞` on every edge, a source to every vertex and every vertex to a sink with `[0, ∞]`;
   the minimum `s–t` flow is the number of paths.
4. Pushing `t → s` in the residual network cancels as much of the current `s → t` flow as the lower bounds allow.

</details>

## References

- [cp-algorithms · Flows with demands](https://cp-algorithms.com/graph/flow_with_demands.html)
- [USACO Guide · Flow with Lower Bounds](https://usaco.guide/adv/flow-lb)
