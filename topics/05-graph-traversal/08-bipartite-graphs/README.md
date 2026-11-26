# 05.08 · Bipartite graphs

> A graph is bipartite when its vertices split into two sides with every edge crossing between them — equivalently,
> when it can be coloured with two colours so that no edge joins equal colours. A graph is bipartite **iff it has no
> odd cycle**. BFS decides it in `O(n + m)`: colour the layers alternately, and if an edge joins two vertices of the
> same colour, the two BFS paths to them plus that edge form the odd cycle that proves the answer.

---

## 1. The idea

For each uncoloured vertex `s`, colour it 0 and run BFS; give every newly discovered neighbour the opposite colour.
An edge `u–v` with `colour[u] = colour[v]` is a conflict. In BFS both ends of a conflict edge are at the **same depth**,
so climbing parents from `u` and `v` in lockstep meets at their lowest common BFS ancestor `a`, and

```
a → … → u  –  v → … → a        has length 2·(depth(u) − depth(a)) + 1, which is odd
```

![two colouring](images/two-colouring.svg)

| Fact | Consequence |
|---|---|
| bipartite ⇔ no odd cycle | the odd cycle is a short certificate for "no" |
| trees and even cycles are bipartite | every tree has a 2-colouring by depth parity |
| each connected component can flip its colours independently | `2^c` colourings for `c` components |
| online version (edges arrive one by one) | parity DSU (04.06) |

```mermaid
flowchart TD
    A["for each uncoloured s: colour 0, BFS"] --> B["pop u, look at neighbour v"]
    B --> C{"v coloured?"}
    C -- no --> D["colour[v] = 1 − colour[u], parent[v] = u"]
    C -- "yes, different" --> B
    C -- "yes, same" --> E["climb parents of u and v until they meet"]
    E --> F["odd cycle → not bipartite"]
    D --> B
```

## 2. Complexity

| Task | Time |
|---|---|
| two-colouring or odd cycle | `O(n + m)` |
| counting colourings | `O(n + m)`, answer `2^c` (03.04) |

## 3. When to use

| Signal | Use |
|---|---|
| "split into two teams so that enemies are in different teams" | two-colouring |
| "every edge must join different groups / directions" | bipartite check |
| matching problems (Phase 11) | first confirm the sides |
| "is there an odd cycle?" | bipartite check |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| more than two colours | 3-colouring is NP-hard | backtracking (01.11) for tiny graphs |
| edges arrive online with queries in between | rerunning BFS each time | parity DSU (04.06) |
| edges are removed over time | — | offline rollback DSU (04.06) |

## 5. Pitfalls

- Forgetting to start BFS from every component.
- A self-loop makes the graph non-bipartite (odd cycle of length 1).
- Using DFS colouring is fine for the yes/no answer, but the "same depth" argument for extracting the cycle relies on
  BFS.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bipartite.hpp`](../../../cpp/include/graphs/bipartite.hpp) | [`bipartite_test.cpp`](../../../cpp/tests/graphs/bipartite_test.cpp) |
| C# | [`Bipartite.cs`](../../../csharp/src/Algorithms/Graphs/Bipartite.cs) | [`BipartiteTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/BipartiteTests.cs) |
| Java | [`Bipartite.java`](../../../java/src/main/java/algorithms/graphs/Bipartite.java) | [`BipartiteTest.java`](../../../java/src/test/java/algorithms/graphs/BipartiteTest.java) |

Implemented: `check_bipartite` returning the colouring or an odd cycle in edge order. Tests compare with brute force
over all `2ⁿ` colourings of 300 random graphs (`n ≤ 10`) and validate every colouring and every odd cycle.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 886 · Possible Bipartition](https://leetcode.com/problems/possible-bipartition/) | Medium | dislikes as edges |
| [CSES 1668 · Building Teams](https://cses.fi/problemset/task/1668) | Graph Algorithms | print a colouring |
| [Codeforces 862B · Mahmoud and Ehab and the bipartiteness](https://codeforces.com/problemset/problem/862/B) | 1300 | `|A| · |B| − (n − 1)` edges can be added to the tree |
| [Codeforces 687A · NP-Hard Problem](https://codeforces.com/problemset/problem/687/A) | 1500 | two disjoint vertex covers = the two sides |
| [Codeforces 1144F · Graph Without Long Directed Paths](https://codeforces.com/problemset/problem/1144/F) | 1700 | orient every edge from colour 0 to colour 1 |
| [Codeforces 1176E · Cover it!](https://codeforces.com/problemset/problem/1176/E) | 1700 | the smaller BFS parity class dominates |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1093D · Beautiful Graph](https://codeforces.com/problemset/problem/1093/D) | 1700 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | `Π (2^a + 2^b)` over components |
| [LeetCode 2493 · Divide Nodes Into the Maximum Number of Groups](https://leetcode.com/problems/divide-nodes-into-the-maximum-number-of-groups/) | Hard | [05.02](../02-breadth-first-search/README.md) | bipartite check, then the deepest BFS per component |

## 8. Exercises

1. Is a cycle of length 6 bipartite? Of length 7?
2. A graph has 3 connected components and is bipartite. How many valid 2-colourings are there?
3. Why are both ends of a conflict edge at the same BFS depth?
4. A tree with sides of sizes `a` and `b`: how many edges can be added while staying bipartite and simple?

<details>
<summary>Answers</summary>

1. Length 6: yes (alternate colours). Length 7: no — it is an odd cycle.
2. `2³ = 8`: each component can swap its two colours independently.
3. BFS depths of adjacent vertices differ by at most 1, and the colour is the depth parity; equal colours with a
   difference of at most 1 force equal depths.
4. `a · b − (a + b − 1)` (all cross pairs minus the existing tree edges).

</details>

## References

- [cp-algorithms · Check whether a graph is bipartite](https://cp-algorithms.com/graph/bipartite-check.html)
- [USACO Guide · Graph Traversal (bipartite section)](https://usaco.guide/silver/graph-traversal)
