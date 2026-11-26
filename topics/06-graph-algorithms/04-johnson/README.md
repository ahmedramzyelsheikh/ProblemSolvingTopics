# 06.04 · Johnson's algorithm and potentials

> Dijkstra is fast but refuses negative edges; Bellman–Ford accepts them but is slow. Johnson's algorithm gets both:
> one Bellman–Ford computes a **potential** `h(v)` for every vertex, the reweighting `w'(u, v) = w(u, v) + h(u) − h(v)`
> makes every edge non-negative without changing which paths are shortest, and then `n` Dijkstras give all pairs in
> `O(n m log n)` — much faster than Floyd–Warshall on sparse graphs.

---

## 1. The idea

1. Add a new vertex `q` with a 0-weight edge to every vertex. Run Bellman–Ford from `q`: `h(v) = dist(q, v)`. If a
   negative cycle appears, stop — shortest paths are not defined.
2. Reweight: `w'(u, v) = w(u, v) + h(u) − h(v)`. Since `h(v) ≤ h(u) + w(u, v)` (triangle inequality of shortest
   distances), every `w' ≥ 0`.
3. For every source `s`, run Dijkstra with `w'`; the real distance is `d'(s, t) − h(s) + h(t)`.

**Why shortest paths stay shortest.** Along any path `s → … → t` the potentials telescope:
`w'(path) = w(path) + h(s) − h(t)`. Every `s → t` path shifts by the same constant, so their order is unchanged.

![reweighting](images/reweighting.svg)

The same **potential trick** reappears in min-cost flow (Phase 11), where each Dijkstra round reuses the previous
distances as potentials.

```mermaid
flowchart TD
    A["graph with negative edges, no negative cycle"] --> B["add q → every v with weight 0"]
    B --> C["Bellman–Ford from q: h(v)"]
    C --> D{"negative cycle?"}
    D -- yes --> E["report it"]
    D -- no --> F["w' = w + h(u) − h(v) ≥ 0"]
    F --> G["Dijkstra from every s with w'"]
    G --> H["d(s, t) = d'(s, t) − h(s) + h(t)"]
```

## 2. Complexity

| Algorithm | All-pairs time |
|---|---|
| Johnson | `O(n m) + n · O(m log n)` |
| Floyd–Warshall | `O(n³)` |
| `n` × Bellman–Ford | `O(n² m)` |

Johnson wins when the graph is sparse: `n = 2000`, `m = 10⁴` → about `2000 · 10⁴ · 11 ≈ 2 · 10⁸` versus `8 · 10⁹`.

## 3. When to use

| Signal | Use |
|---|---|
| all pairs, negative edges, sparse graph, `n` too large for `n³` | Johnson |
| repeated Dijkstra on a graph that has negative edges but a known feasible potential | reweight once |
| min-cost flow with successive shortest paths | potentials (Phase 11) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| dense graph or `n ≤ 400` | more code for no gain | Floyd–Warshall (06.03) |
| no negative edges | the Bellman–Ford step is useless | `n` Dijkstras directly |
| single source | — | Bellman–Ford (06.02) |
| negative cycles present | shortest paths undefined | report the cycle (06.02) |

## 5. Pitfalls

- Forgetting to undo the reweighting (`− h(s) + h(t)`).
- Adding back potentials to an unreachable `∞` distance.
- Potentials from a source that does not reach every vertex: the virtual vertex `q` fixes that.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`johnson.hpp`](../../../cpp/include/graph_algorithms/johnson.hpp) | [`johnson_test.cpp`](../../../cpp/tests/graph_algorithms/johnson_test.cpp) |
| C# | [`Johnson.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/Johnson.cs) | [`JohnsonTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/JohnsonTests.cs) |
| Java | [`Johnson.java`](../../../java/src/main/java/algorithms/graphalgorithms/Johnson.java) | [`JohnsonTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/JohnsonTest.java) |

Implemented: `johnson_potentials` and `johnson` (reusing `bellman_ford` and `dijkstra`). Tests check that every
reweighted edge is non-negative and compare the full matrix with Floyd–Warshall on 400 random graphs with negative
edges (graphs with negative cycles must be rejected).

## 7. Practice problems

Johnson rarely appears by name; practise it on all-pairs problems and compare it with Floyd–Warshall.

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1334 · Find the City With the Smallest Number of Neighbors at a Threshold Distance](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/) | Medium | all pairs by repeated Dijkstra |
| [CSES 1672 · Shortest Routes II](https://cses.fi/problemset/task/1672) | Graph Algorithms | compare Johnson and Floyd–Warshall timings |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1196F · K-th Path](https://codeforces.com/problemset/problem/1196/F) | 2200 | [01.01](../../01-core-techniques/01-sorting/README.md) | Dijkstra from the endpoints of the `k` lightest edges |

## 8. Exercises

1. Prove that `w'(u, v) ≥ 0`.
2. A path `s → a → t` has weight 5 and `h(s) = −2`, `h(t) = −7`. What is its reweighted weight?
3. Why not simply add a large constant to every edge to make it non-negative?

<details>
<summary>Answers</summary>

1. `h` are shortest distances from `q`, so `h(v) ≤ h(u) + w(u, v)`, i.e. `w(u, v) + h(u) − h(v) ≥ 0`.
2. `5 + h(s) − h(t) = 5 − 2 + 7 = 10`.
3. A constant `C` adds `C` per **edge**, so paths with more edges are penalised more and the shortest path can change;
   potentials add the same amount to every `s → t` path.

</details>

## References

- [Wikipedia · Johnson's algorithm](https://en.wikipedia.org/wiki/Johnson%27s_algorithm)
- CLRS, section 23.3 (Johnson's algorithm for sparse graphs)
