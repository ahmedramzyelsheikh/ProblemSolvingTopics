# 06.02 · Bellman–Ford and negative cycles

> Bellman–Ford handles **negative edge weights**. A shortest path uses at most `n − 1` edges, so relaxing every edge
> `n − 1` times finds all distances in `O(n · m)`. If an edge can still be relaxed after that, a **negative cycle** is
> reachable: the distances it feeds into are `−∞`, and following parent pointers prints the cycle.

---

## 1. The idea

```
dist[s] = 0
repeat n − 1 times:
    for every edge (u, v, w): if dist[u] + w < dist[v]: dist[v] = dist[u] + w, parent[v] = u
```

After round `k`, every vertex whose shortest path uses `≤ k` edges has its final distance. Stop early when a round
changes nothing.

![rounds](images/rounds.svg)

**Negative cycles.** If round `n` still relaxes an edge `u → v`, then `v` is on or after a negative cycle reachable from
`s`. Mark every such `v` and spread `−∞` along all outgoing edges (a BFS): those are exactly the vertices whose distance
is unbounded below.

![negative](images/negative-cycle.svg)

**Printing a negative cycle anywhere.** Start with `dist = 0` for **every** vertex (a virtual source), run `n` rounds,
and take a vertex `x` relaxed in round `n`. Walk `parent` `n` times — now `x` is surely on the cycle — then follow
parents until `x` repeats.

| Variant | Change |
|---|---|
| paths with at most `k` edges | `k` rounds, each relaxing from a **copy** of the previous distances |
| longest path with positive-cycle detection | negate the weights |
| difference constraints `x_v − x_u ≤ w` | edge `u → v` with weight `w`; infeasible iff a negative cycle |
| SPFA (queue-based) | often faster on random data, same `O(n m)` worst case (and hackable) |

```mermaid
flowchart TD
    A["dist[s] = 0"] --> B["n − 1 rounds: relax every edge"]
    B --> C["round n: edges that still relax"]
    C --> D{"any?"}
    D -- no --> E["all distances final"]
    D -- yes --> F["spread −∞ from their targets"]
    F --> G["negative cycle via parents (walk n steps first)"]
```

## 2. Complexity

| Task | Time |
|---|---|
| single source, negative weights | `O(n · m)` |
| detect / print any negative cycle | `O(n · m)` |
| at most `k` edges | `O(k · m)` |

## 3. When to use

| Signal | Use |
|---|---|
| negative weights, single source | Bellman–Ford |
| "can you make infinite profit / score" | negative (or negated positive) cycle reachable on the way to the target |
| "cheapest with at most `k` stops" | `k + 1` rounds on a copy |
| systems of `x_j − x_i ≤ c` | difference constraints |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| non-negative weights | `O(n m)` is slow | Dijkstra (06.01) |
| all pairs with negative weights, sparse | `n` Bellman–Fords is `O(n² m)` | Johnson (06.04) |
| all pairs, `n ≤ 400` | — | Floyd–Warshall (06.03) |
| negative cycle anywhere, need the SCC structure | — | SCC (next batch) |

## 5. Pitfalls

- Relaxing from an unreachable vertex (`∞ + w`) — skip `dist[u] = ∞`.
- "At most `k` edges": relaxing in place lets a path use more than `k` edges in one round; use a copy.
- A negative cycle that is **not reachable** from `s` (or cannot reach the target) does not matter for that answer.
- Overflow: with `−∞` marking, never add to the sentinel.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bellman_ford.hpp`](../../../cpp/include/graph_algorithms/bellman_ford.hpp) | [`bellman_ford_test.cpp`](../../../cpp/tests/graph_algorithms/bellman_ford_test.cpp) |
| C# | [`BellmanFord.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/BellmanFord.cs) | [`BellmanFordTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/BellmanFordTests.cs) |
| Java | [`BellmanFord.java`](../../../java/src/main/java/algorithms/graphalgorithms/BellmanFord.java) | [`BellmanFordTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/BellmanFordTest.java) |

Implemented: `bellman_ford` (distances with `kNegativeInfinity` for vertices behind a reachable negative cycle, parents,
a flag) and `find_negative_cycle` (anywhere in the graph). Tests compute which vertices lie on negative cycles by
brute-force walks and compare on 400 random graphs with negative weights; every returned cycle is checked edge by edge.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 787 · Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | Medium | `k + 1` rounds on a copy |
| [CSES 1197 · Cycle Finding](https://cses.fi/problemset/task/1197) | Graph Algorithms | print any negative cycle |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1673 · High Score](https://cses.fi/problemset/task/1673) | Graph Algorithms | [05.03](../../05-graph-traversal/03-depth-first-search-and-components/README.md) | negate, detect cycles that can still reach `n` |

## 8. Exercises

1. Why are `n − 1` rounds enough without negative cycles?
2. Run "at most 1 edge" from `s` on `s → a` (1), `a → b` (1) with in-place relaxation in that edge order. What goes wrong?
3. How do you turn "maximise the score, or print −1 if it can be infinite" into Bellman–Ford?
4. Constraints `x₂ − x₁ ≤ 3`, `x₃ − x₂ ≤ −2`, `x₁ − x₃ ≤ −2`. Feasible?

<details>
<summary>Answers</summary>

1. A shortest path without a negative cycle can be taken simple, so it has at most `n − 1` edges; round `k` fixes all
   paths with `k` edges.
2. In one in-place round `b` gets 2 through `a`, a 2-edge path. Use a copy of the previous round's distances.
3. Negate the weights and minimise; if a vertex on a negative cycle is reachable from 1 and can reach `n`, print −1.
4. The cycle `1 → 2 → 3 → 1` has weight `3 − 2 − 2 = −1 < 0`, so it is infeasible.

</details>

## References

- [cp-algorithms · Bellman–Ford algorithm](https://cp-algorithms.com/graph/bellman_ford.html)
- [cp-algorithms · Finding a negative cycle in the graph](https://cp-algorithms.com/graph/finding-negative-cycle-in-graph.html)
- CLRS, section 22.1 (The Bellman-Ford algorithm)
