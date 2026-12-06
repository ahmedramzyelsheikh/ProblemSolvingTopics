# 11.03 · Minimum cut

> An `s–t` cut splits the vertices into a side `S` with the source and a side `T` with the sink; its capacity is the
> total capacity of edges from `S` to `T`. The **max-flow min-cut theorem** says the cheapest cut costs exactly the
> maximum flow, and after a max flow the vertices still reachable from `s` in the residual network form such a cut.
> Many "choose a subset" problems — project selection, closures, two-way partitions with penalties — are minimum cuts
> in disguise.

---

## 1. The idea

**Recovering the cut.** Run max flow (11.02). Let `S` = vertices reachable from `s` using edges with residual
capacity. Every edge `S → T` is saturated and every edge `T → S` is empty, so the cut capacity equals the flow; no cut
can be smaller because every unit of flow crosses every cut.

**Modelling with cuts.** Think of `S` as "chosen / label 0" and `T` as "not chosen / label 1". An edge `u → v` with
capacity `c` charges `c` exactly when `u ∈ S` and `v ∈ T`:

| Requirement | Edge |
|---|---|
| pay `c` if `v` is **not** chosen | `s → v` with capacity `c` |
| pay `c` if `v` **is** chosen | `v → t` with capacity `c` |
| choosing `a` forces choosing `b` | `a → b` with capacity `∞` |
| pay `c` if `a` and `b` get different labels | `a → b` and `b → a` with capacity `c` |

**Project selection (maximum-weight closure).** Items have weights (profits `> 0`, costs `< 0`) and dependencies
"`a` requires `b`". Connect `s → v` with the profit, `v → t` with the cost, `a → b` with `∞`. The best total is
`Σ profits − min cut`, and the chosen items are the source side.

![project selection](images/project-selection.svg)

**Vertex cuts.** To delete vertices instead of edges, split every vertex into `v_in → v_out` with capacity 1 (or its
deletion cost); the original edges get `∞`.

```mermaid
flowchart TD
    A["model: S = chosen, T = not chosen"] --> B["edges charge their capacity when they go S → T"]
    B --> C["max flow s → t (Dinic)"]
    C --> D["S = reachable from s in the residual network"]
    D --> E["cut edges = saturated edges S → T"]
    E --> F["answer = cut value (or Σ profits − cut for closures)"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| minimum cut | one max flow + `O(V + E)` |
| maximum-weight closure of `n` items, `m` dependencies | max flow on `n + 2` vertices, `n + m` edges |
| global minimum cut (no fixed `s, t`) | Stoer–Wagner `O(V³)` or `V − 1` max flows |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum cost to disconnect A from B" (edges or vertices) | min cut, vertex splitting |
| "choose items; some require others; maximise profit" | maximum-weight closure |
| each element goes to one of two sides, with per-element and per-pair costs | two-label cut (graph cut) |
| "which edges must be removed?" — print them | saturated edges from the reachable set |
| maximum independent set in a bipartite graph | `V −` max matching, via the cut (König, 11.05) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| more than two labels with arbitrary pair costs | NP-hard in general | special structure, DP, or approximations |
| pair costs that reward **different** labels in a non-bipartite way | not representable (non-submodular) | rethink the model; flip labels on one side of a bipartite graph |
| global min cut of an undirected graph | `V − 1` flows are slow | Stoer–Wagner, Karger |
| bridges / articulation points (cut of size 1) | flow is overkill | DFS low-links (06.08) |

## 5. Pitfalls

- Taking the cut from the **sink** side search or from unsaturated edges — use reachability in the residual network.
- An "infinite" capacity that is not larger than every finite cut: use the sum of all finite weights plus one.
- Counting both directions of an undirected edge as two cut edges.
- In project selection, forgetting to subtract the min cut from the **sum of positive weights**, not from the total.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`min_cut.hpp`](../../../cpp/include/flows/min_cut.hpp) | [`min_cut_test.cpp`](../../../cpp/tests/flows/min_cut_test.cpp) |
| C# | [`MinCut.cs`](../../../csharp/src/Algorithms/Flows/MinCut.cs) | [`MinCutTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/MinCutTests.cs) |
| Java | [`MinCut.java`](../../../java/src/main/java/algorithms/flows/MinCut.java) | [`MinCutTest.java`](../../../java/src/test/java/algorithms/flows/MinCutTest.java) |

Implemented: `min_cut` (value, source side, cut edges) and `max_weight_closure` (best value and chosen set). Tests
compare the cut with a brute force over all vertex subsets and check that the cut edges are saturated and add up to the
value; closures are compared with every closed subset of up to 9 items.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1695 · Police Chase](https://cses.fi/problemset/task/1695) | Graph Algorithms | print the edges of a minimum cut |
| [Codeforces 1082G · Petya and Graph](https://codeforces.com/problemset/problem/1082/G) | 2400 | closure: edges give profit, vertices cost |
| [Codeforces 311E · Biologist](https://codeforces.com/problemset/problem/311/E) | 2300 | two labels with rewards for groups of friends |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 808F · Card Game](https://codeforces.com/problemset/problem/808/F) | 2400 | [01.02](../../01-core-techniques/02-binary-search/README.md), [03.02](../../03-math/02-primes-and-sieves/README.md) | binary search the level, max-weight independent set by parity |

## 8. Exercises

1. In the diagram, why is `C` chosen even though `Y` costs more than `C` earns?
2. What is the minimum cut after the Edmonds–Karp run of 11.01?
3. How do you charge `c` when `a` is chosen but `b` is not?
4. Why must the dependency edges have infinite capacity?

<details>
<summary>Answers</summary>

1. `Y` is needed by `B` anyway; once `Y` is paid for, `C` adds `+3` for free.
2. `S = {s, a, b, d}`: edges `a → c` (12), `d → c` (7), `d → t` (4), total 23.
3. An edge `a → b` with capacity `c`: it crosses the cut exactly when `a ∈ S` (chosen) and `b ∈ T` (not chosen). With
   capacity `∞` the same edge becomes the hard rule "`a` requires `b`".
4. A finite edge `a → b` could be cut, i.e. the closure would choose `a` without `b` and pay a finite penalty instead of
   being forbidden.

</details>

## References

- [cp-algorithms · Maximum flow - Ford-Fulkerson and Edmonds-Karp (the min cut)](https://cp-algorithms.com/graph/edmonds_karp.html)
- [USACO Guide · Minimum Cut](https://usaco.guide/adv/min-cut)
- Kleinberg, J. and Tardos, É. · Algorithm Design, 7.11 Project Selection
