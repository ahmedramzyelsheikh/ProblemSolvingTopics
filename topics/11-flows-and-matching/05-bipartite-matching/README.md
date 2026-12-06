# 11.05 · Bipartite matching

> A matching pairs up vertices along edges, each vertex at most once. In a bipartite graph (left and right sides,
> edges only across), a maximum matching is a unit-capacity max flow, but it is shorter and faster to search for
> **augmenting paths** directly: Kuhn's algorithm in `O(VE)` with ten lines of code, Hopcroft–Karp in `O(E√V)`.
> König's theorem then gives the minimum vertex cover and the maximum independent set for free.

---

## 1. The idea

**Augmenting path.** A path that starts at a free left vertex, ends at a free right vertex, and alternates between
edges not in the matching and edges in it. Flipping every edge on it grows the matching by one. **Berge's theorem:** a
matching is maximum exactly when no augmenting path exists.

**Kuhn.** For each left vertex `u`, DFS: try every neighbour `v`; if `v` is free, or its partner can be re-matched
somewhere else (recursively), give `v` to `u`. Mark left vertices visited per search.

![kuhn](images/kuhn.svg)

**Hopcroft–Karp.** BFS from all free left vertices at once to find the length of the shortest augmenting paths, then
DFS along the layers to augment along a maximal set of vertex-disjoint shortest paths. Only `O(√V)` such phases are
needed. (It is Dinic, 11.02, specialised to this network.)

**König's theorem.** In a bipartite graph, maximum matching = minimum vertex cover. To build the cover, let `Z` be
everything reachable from free left vertices by alternating paths; the cover is `(Left \ Z) ∪ (Right ∩ Z)`. The
complement of a minimum vertex cover is a **maximum independent set**, of size `V − matching`.

| Quantity | Equals |
|---|---|
| maximum matching | minimum vertex cover (König) |
| maximum independent set | `V − maximum matching` |
| minimum edge cover (no isolated vertices) | `V − maximum matching` |
| minimum path cover of a DAG (vertex-disjoint) | `V − matching` in the split graph `out_u → in_v` |
| perfect matching on one side exists | Hall's condition: every set `S` has `≥ |S|` neighbours |

```mermaid
flowchart TD
    A["matching = ∅"] --> B["for each left u: DFS for an augmenting path"]
    B --> C{"neighbour v free, or partner(v) re-matched?"}
    C -- yes --> D["match u – v, flip the path"]
    C -- no --> E["u stays free"]
    D --> B
    E --> B
    B --> F["maximum matching → König: cover = (L \ Z) ∪ (R ∩ Z)"]
```

## 2. Complexity

| Algorithm | Time | Notes |
|---|---|---|
| Kuhn | `O(V · E)` | very fast in practice; randomise the order on adversarial tests |
| Hopcroft–Karp | `O(E √V)` | `10⁵` vertices and `2 · 10⁵` edges |
| Dinic on the matching network | `O(E √V)` | when the model has extra layers |
| König cover / independent set | `O(V + E)` after the matching | |

## 3. When to use

| Signal | Use |
|---|---|
| "pair as many A with B as possible" | maximum bipartite matching |
| grids: dominoes, non-attacking pieces, chessboard colouring | cells split by parity → bipartite |
| "minimum number of vertices touching every edge" in a bipartite graph | König |
| "largest set with no conflicting pairs", conflicts bipartite | `V − matching` |
| "cover a DAG with the fewest paths" | split-graph matching |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the graph is not bipartite (odd cycles) | augmenting-path search breaks on blossoms | Edmonds' blossom (11.08) |
| edges have weights | cardinality ignores them | Hungarian (11.06), min-cost flow (11.04) |
| vertices take several partners | single matching | flow with capacities (11.02) |
| independent set in a general graph | NP-hard | bitmask / meet-in-the-middle for small `n` (01.12) |

## 5. Pitfalls

- Resetting `visited` only once for all of Kuhn instead of once per left vertex (or using a stamp as here).
- Building edges in both directions — the search walks left → right only; the matching gives the way back.
- Reading the vertex cover from the wrong sides of `Z`.
- Forgetting that `V − matching` counts **all** vertices on both sides.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bipartite_matching.hpp`](../../../cpp/include/flows/bipartite_matching.hpp) | [`bipartite_matching_test.cpp`](../../../cpp/tests/flows/bipartite_matching_test.cpp) |
| C# | [`BipartiteMatching.cs`](../../../csharp/src/Algorithms/Flows/BipartiteMatching.cs) | [`BipartiteMatchingTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/BipartiteMatchingTests.cs) |
| Java | [`BipartiteMatching.java`](../../../java/src/main/java/algorithms/flows/BipartiteMatching.java) | [`BipartiteMatchingTest.java`](../../../java/src/test/java/algorithms/flows/BipartiteMatchingTest.java) |

Implemented: `kuhn_matching`, `hopcroft_karp` and `minimum_vertex_cover` (König). Tests compare both algorithms with a
bitmask DP over the right side, check that every matched pair is an edge and that the cover touches every edge with as
many vertices as the matching has edges; on graphs with 300 vertices per side the two algorithms are compared.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1696 · School Dance](https://cses.fi/problemset/task/1696) | Graph Algorithms | maximum matching, print the pairs |
| [Library Checker bipartitematching · Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching) | graph | Hopcroft–Karp at `2 · 10⁵` edges |
| [Codeforces 1139E · Maximize Mex](https://codeforces.com/problemset/problem/1139/E) | 2400 | values ↔ clubs, add students in reverse, grow the matching |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 2026E · Best Subsequence](https://codeforces.com/problemset/problem/2026/E) | 2500 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | numbers ↔ bits, maximum independent set by König |
| [Codeforces 1783F · Double Sort II](https://codeforces.com/problemset/problem/1783/F) | 2500 | [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | cycles of both permutations, keep the most fixed elements |

## 8. Exercises

1. In the diagram, what happens if Bob is processed before Ann?
2. Which inequality between the maximum matching and the minimum vertex cover holds in every graph, and when is it
   an equality?
3. A DAG has 6 vertices and its split graph has a maximum matching of 4. How many paths cover it?
4. Why do grid problems with dominoes reduce to bipartite matching?

<details>
<summary>Answers</summary>

1. Bob takes `x`; Ann then tries `x` (Bob cannot move — he has no other neighbour) and takes `y`. Same size 4.
2. Every matched edge needs its own cover vertex, so **matching ≤ vertex cover** in every graph; König says they are
   equal in bipartite graphs (a triangle has matching 1 and cover 2).
3. `6 − 4 = 2` paths.
4. Colour the grid like a chessboard: every domino covers one black and one white cell, so placing dominoes is
   matching black cells to adjacent white cells.

</details>

## References

- [cp-algorithms · Kuhn's Algorithm for Maximum Bipartite Matching](https://cp-algorithms.com/graph/kuhn_maximum_bipartite_matching.html)
- [Wikipedia · Hopcroft–Karp algorithm](https://en.wikipedia.org/wiki/Hopcroft%E2%80%93Karp_algorithm)
- [Wikipedia · Kőnig's theorem (graph theory)](https://en.wikipedia.org/wiki/K%C5%91nig%27s_theorem_(graph_theory))
