# 06.11 · Functional graphs

> A functional graph has exactly one outgoing edge per vertex: `v → f(v)`. Teleporters, "each person points to a
> favourite", permutations and iterated functions all look like this. Every component is a single **cycle** with
> in-trees ("tails") hanging into it — the ρ shape. Once the cycles, tail lengths and entry points are known, questions
> like "after how many steps does `a` reach `b`?" are answered in `O(1)`.

---

## 1. The idea

![rho](images/rho-shape.svg)

1. **Find the cycles.** Walk from each unvisited vertex, colouring the walk "in progress". Hitting an in-progress
   vertex closes a new cycle; hitting a finished one does not. Every vertex is walked once: `O(n)`.
2. **Tails.** Reverse the non-cycle edges; they form a forest of in-trees rooted at cycle vertices. One traversal gives
   each vertex its distance to the cycle, its entry vertex and Euler-tour times (04.04).
3. **Queries.** For `steps(a, b)`:
   - different cycles → never;
   - `b` on the cycle → `dist(a) + ((pos(b) − pos(entry(a))) mod len)`;
   - `b` on a tail → `b` must be an ancestor of `a` in the in-forest (`tin/tout` check), answer `dist(a) − dist(b)`.

| Question | Tool |
|---|---|
| length of the cycle each vertex ends in | cycle detection above |
| steps to reach `b` from `a` | the `steps` query |
| `k`-th successor for `k` up to `10¹⁸` | binary lifting (Phase 8), or tail walk + cycle modulo |
| cycle detection with `O(1)` memory | Floyd's tortoise and hare (02.04) |
| permutations | every vertex is on a cycle (no tails) |

```mermaid
flowchart TD
    A["f: V → V"] --> B["walk from unvisited vertices, colour in-progress"]
    B --> C["meet in-progress → new cycle: positions, length"]
    C --> D["reverse tail edges: in-forest rooted at cycle vertices"]
    D --> E["DFS: distance to cycle, entry, tin/tout"]
    E --> F["O(1) queries: cycle length, steps(a, b)"]
```

## 2. Complexity

| Task | Time | Memory |
|---|---|---|
| decomposition | `O(n)` | `O(n)` |
| `steps(a, b)` | `O(1)` | — |
| `k`-th successor by binary lifting (Phase 8) | `O(n log k)` build, `O(log k)` query | `O(n log k)` |

## 3. When to use

| Signal | Use |
|---|---|
| "each node has exactly one next node / teleporter / favourite" | functional graph |
| "how many steps until we enter a loop", "cycle length from each start" | decomposition |
| "minimum number of moves from `a` to `b`" in a teleport graph | `steps` query |
| "invite people who sit next to their favourite" | cycles of length 2 plus their longest tails |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| out-degree can be 0 or more than 1 | not functional | general graph algorithms (Phase 5, SCC) |
| `k`-th successor with huge `k` on a tail | needs ancestor jumps | binary lifting (Phase 8) |
| the function changes over time | static decomposition breaks | link-cut trees (Phase 8) |

## 5. Pitfalls

- Recursion on a single long tail (`2 · 10⁵`) — walk iteratively.
- Treating a vertex reached in a **previous** walk as a new cycle.
- 0-based versus 1-based successors in the input.
- A self-loop `f(v) = v` is a cycle of length 1.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`functional_graph.hpp`](../../../cpp/include/graph_algorithms/functional_graph.hpp) | [`functional_graph_test.cpp`](../../../cpp/tests/graph_algorithms/functional_graph_test.cpp) |
| C# | [`FunctionalGraph.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/FunctionalGraph.cs) | [`FunctionalGraphTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/FunctionalGraphTests.cs) |
| Java | [`FunctionalGraph.java`](../../../java/src/main/java/algorithms/graphalgorithms/FunctionalGraph.java) | [`FunctionalGraphTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/FunctionalGraphTest.java) |

Implemented: `FunctionalGraph` (cycle id and length, on-cycle flag, distance to the cycle, entry vertex, `steps(a, b)`).
Tests walk every vertex of 300 random functions for `2n` steps and compare the first arrival time at every target.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 1020B · Badge](https://codeforces.com/problemset/problem/1020/B) | 1000 | first repeated vertex from each start |
| [LeetCode 2360 · Longest Cycle in a Graph](https://leetcode.com/problems/longest-cycle-in-a-graph/) | Hard | longest cycle (`−1` edges allowed) |
| [CSES 1751 · Planets Cycles](https://cses.fi/problemset/task/1751) | Graph Algorithms | tail length + cycle length for every planet |
| [CSES 1160 · Planets Queries II](https://cses.fi/problemset/task/1160) | Graph Algorithms | the `steps(a, b)` query |
| [LeetCode 2127 · Maximum Employees to Be Invited to a Meeting](https://leetcode.com/problems/maximum-employees-to-be-invited-to-a-meeting/) | Hard | longest cycle vs pairs with their longest tails |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1335F · Robots on a Grid](https://codeforces.com/problemset/problem/1335/F) | 2200 | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | grid cells as a functional graph, group by cycle position |

## 8. Exercises

1. `f = [1, 2, 0, 2, 3]`: list the cycles and the tail lengths.
2. Why does every component of a functional graph contain exactly one cycle?
3. With `f` from exercise 1, how many steps from 4 to 0? From 0 to 4?
4. How many functional graphs on `n` labelled vertices are permutations?

<details>
<summary>Answers</summary>

1. Cycle `0 → 1 → 2 → 0`; tails: `3` has length 1, `4` has length 2.
2. A component with `k` vertices has exactly `k` edges, one more than a tree, so it has exactly one cycle; the walk from
   any vertex must eventually repeat, so it ends on that cycle.
3. `4 → 3 → 2 → 0` = 3 steps; from 0 you never reach 4 (it is on a tail behind 0).
4. `n!` — exactly those where every vertex has in-degree 1, i.e. no tails.

</details>

## References

- [USACO Guide · Introduction to Functional Graphs](https://usaco.guide/silver/func-graphs)
- [Wikipedia · Pseudoforest (functional graphs)](https://en.wikipedia.org/wiki/Pseudoforest)
