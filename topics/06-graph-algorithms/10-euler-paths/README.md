# 06.10 · Euler paths and circuits

> An Euler path uses **every edge exactly once**; an Euler circuit also returns to its start. Whether one exists is a
> pure degree question (plus connectivity of the edges), and **Hierholzer's algorithm** builds one in `O(n + m)`: walk
> unused edges until stuck, then back up, splicing every detour into the answer.

---

## 1. The idea

**Existence** (all edges in one connected piece):

| Graph | Euler circuit | Euler path |
|---|---|---|
| undirected | every degree even | exactly 0 or 2 odd-degree vertices (start at an odd one) |
| directed | `in = out` everywhere | at most one vertex with `out − in = 1` (the start) and one with `in − out = 1` (the end) |

**Hierholzer.** Keep a stack starting with the start vertex. Look at the top `u`: if it has an unused edge `u → v`,
mark the edge used and push `v`; otherwise pop `u` and append it to the answer. The answer comes out reversed. Every time
the walk gets stuck early, the remaining edges form cycles hanging off vertices already on the stack, and they are
spliced in automatically.

![hierholzer](images/hierholzer.svg)

If the final answer has fewer than `m + 1` vertices, the edges were not connected and no Euler path exists.

| Classic reduction | Graph |
|---|---|
| **de Bruijn sequence** (every length-`k` string appears once) | vertices = `(k − 1)`-strings, edges = `k`-strings; Euler circuit |
| reconstruct an itinerary / string from tickets / pairs / overlaps | Euler path on the given edges |
| draw a figure without lifting the pen | Euler path on its segments |
| "minimum number of paths covering all edges" | `max(1, odd / 2)` per component (undirected) |

```mermaid
flowchart TD
    A["degrees + connectivity of edges"] --> B{"degree condition holds?"}
    B -- no --> C["no Euler path"]
    B -- yes --> D["start: odd vertex / out − in = 1 / any vertex with edges"]
    D --> E["stack walk: push along unused edges"]
    E --> F["stuck: pop to the answer"]
    F --> G{"answer length = m + 1?"}
    G -- yes --> H["reverse → Euler path"]
    G -- no --> C
```

## 2. Complexity

| Task | Time |
|---|---|
| check + build the path | `O(n + m)` with a per-vertex edge pointer |
| lexicographically smallest itinerary | `O(m log m)` (sort adjacency lists first) |

## 3. When to use

| Signal | Use |
|---|---|
| "use every road / ticket / domino exactly once" | Euler path |
| "every edge once and return" | Euler circuit |
| "shortest string containing all `k`-length strings" | de Bruijn + Euler circuit |
| "reconstruct the word from all its overlapping pairs" | Euler path on pairs |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| visit every **vertex** exactly once | Hamiltonian path, NP-hard | bitmask DP for `n ≤ 20` (Phase 9) |
| every edge **at least** once at minimum cost | Chinese postman | pair odd vertices (matching / shortest paths) |

## 5. Pitfalls

- Forgetting the connectivity check (degrees can be fine with two separate cycles).
- Undirected edges stored twice: mark the **edge id** used, not the adjacency entry.
- Re-scanning used edges from the start of each list makes it `O(m²)`; keep a pointer per vertex.
- Isolated vertices do not matter; only vertices that have edges must be connected.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`euler_path.hpp`](../../../cpp/include/graph_algorithms/euler_path.hpp) | [`euler_path_test.cpp`](../../../cpp/tests/graph_algorithms/euler_path_test.cpp) |
| C# | [`EulerPath.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/EulerPath.cs) | [`EulerPathTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/EulerPathTests.cs) |
| Java | [`EulerPath.java`](../../../java/src/main/java/algorithms/graphalgorithms/EulerPath.java) | [`EulerPathTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/EulerPathTest.java) |

Implemented: `euler_path(n, edges, directed, start)` — iterative Hierholzer, optional required start (a circuit from a
given vertex), returns the vertex sequence or nothing. Tests compare existence with brute-force search over all edge
orders on 400 random small multigraphs, directed and undirected, and check that each returned path uses every edge
exactly once.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1691 · Mail Delivery](https://cses.fi/problemset/task/1691) | Graph Algorithms | undirected circuit from vertex 1 |
| [CSES 1693 · Teleporters Path](https://cses.fi/problemset/task/1693) | Graph Algorithms | directed path from 1 to `n` |
| [CSES 1692 · De Bruijn Sequence](https://cses.fi/problemset/task/1692) | Graph Algorithms | Euler circuit on `(k − 1)`-bit strings |
| [LeetCode 753 · Cracking the Safe](https://leetcode.com/problems/cracking-the-safe/) | Hard | de Bruijn in base `k` |
| [LeetCode 2097 · Valid Arrangement of Pairs](https://leetcode.com/problems/valid-arrangement-of-pairs/) | Hard | directed Euler path over hashed values |
| [Codeforces 508D · Tanya and Password](https://codeforces.com/problemset/problem/508/D) | 2500 | vertices = 2-letter strings |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 332 · Reconstruct Itinerary](https://leetcode.com/problems/reconstruct-itinerary/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | sorted adjacency gives the smallest itinerary |
| [Codeforces 1361C · Johnny and Megan's Necklace](https://codeforces.com/problemset/problem/1361/C) | 2500 | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the beauty, check an Euler circuit |

## 8. Exercises

1. Does the undirected graph with edges `0–1, 1–2, 2–0, 2–3` have an Euler path? Where must it start?
2. Why does Hierholzer pop a vertex to the answer only when it has no unused edges?
3. How many edges does the de Bruijn graph for binary strings of length `k` have, and how long is the sequence?
4. A directed graph has `out − in = 2` at one vertex. Euler path?

<details>
<summary>Answers</summary>

1. Degrees `2, 2, 3, 1`: two odd vertices (2 and 3), so yes, starting at 2 or 3 — e.g. `3 → 2 → 0 → 1 → 2`.
2. Because then that vertex can never be left again: everything after it in the final path has already been placed, so
   it is correct to fix it at that position (the answer is built from the end).
3. `2ᵏ` edges (one per `k`-string) on `2^(k−1)` vertices; the sequence has length `2ᵏ + k − 1`.
4. No — a directed Euler path allows `out − in` of at most 1 at one vertex.

</details>

## References

- [cp-algorithms · Finding the Eulerian path in O(M)](https://cp-algorithms.com/graph/euler_path.html)
- [Wikipedia · De Bruijn sequence](https://en.wikipedia.org/wiki/De_Bruijn_sequence)
