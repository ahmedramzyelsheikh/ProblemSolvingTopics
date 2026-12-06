# 11.08 · General matching

> In a graph with odd cycles, the augmenting-path search of 11.05 can walk into an odd cycle and give up on a path that
> exists. Edmonds' **blossom** algorithm notices when the search closes an odd cycle, **contracts** it to a single
> vertex, keeps searching, and expands it again when an augmenting path is found. Maximum matching in any graph runs in
> `O(V³)`.

---

## 1. The idea

Grow an alternating tree from a free root, as in Kuhn: **even** vertices are the root and every vertex reached through
a matched edge; **odd** vertices are reached through a free edge. In a bipartite graph two even vertices are never
adjacent. In a general graph they can be — that edge closes an **odd cycle** (a blossom) of `2k + 1` vertices with `k`
matched edges and one vertex, the **base**, matched outside the cycle (or the root).

**Contraction.** Any vertex of the blossom can be made "even": go around the cycle in the direction that reaches it by a
matched edge. So the whole blossom behaves like one even vertex. Shrink it to its base, continue the BFS, and when an
augmenting path passes through the contracted vertex, route it around the cycle in the right direction. Berge's
theorem holds in general graphs, so the matching is maximum when no augmenting path remains.

![blossom](images/blossom.svg)

The implementation never builds the contracted graph: it keeps `base[v]` for every vertex (the base of the outermost
blossom containing it) and `parent` links that encode the way around each blossom.

| Situation | Tool |
|---|---|
| bipartite graph | Kuhn / Hopcroft–Karp (11.05) |
| general graph, `n ≤ 500` | Edmonds' blossom `O(V³)` |
| general graph, larger | Micali–Vazirani `O(E √V)`, or randomised matching via the Tutte matrix rank (03.17) |
| weighted, general | weighted blossom (beyond this repo) |
| trees | greedy / tree DP (09.11) |

```mermaid
flowchart TD
    A["for each free root"] --> B["BFS over alternating paths, mark even / odd"]
    B --> C{"edge v – to"}
    C -- "to is free" --> D["augment along parent links, flipping the path"]
    C -- "to is even (same tree)" --> E["odd cycle: LCA = base, mark the cycle, base[·] = base, enqueue its vertices as even"]
    E --> B
    C -- "to is matched, unvisited" --> F["to is odd, its partner becomes even"]
    F --> B
```

## 2. Complexity

| Algorithm | Time | Memory |
|---|---|---|
| Edmonds with base array (this topic) | `O(V³)` (`O(V)` searches of `O(V²)`) | `O(V + E)` |
| Gabow's implementation | `O(V E)` | |
| Micali–Vazirani | `O(E √V)` | |
| Tutte matrix rank (random) | `O(V³)` with high probability, size only | `O(V²)` |

## 3. When to use

| Signal | Use |
|---|---|
| "pair up people / objects; some pairs are compatible" and the graph is not bipartite | blossom |
| perfect matching in a general graph exists? | maximum matching = `n / 2` |
| maximum number of disjoint pairs with a non-bipartite compatibility relation | blossom |
| minimum edge cover in a general graph | `V − maximum matching` (Gallai) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the graph is bipartite (check by 2-colouring, 05.08) | blossoms never appear | Hopcroft–Karp (11.05) |
| weights on edges | cardinality only | weighted blossom; bipartite: Hungarian (11.06) |
| the graph is a tree or a path | `O(V³)` is overkill | greedy from the leaves |
| `n ≤ 20` | simpler to write | bitmask DP over vertex sets |

## 5. Pitfalls

- Treating an even–even edge inside the **same** blossom (`base[v] = base[to]`) as a new blossom.
- Forgetting to enqueue the odd vertices of a contracted blossom — they become even and must be searched from.
- Recomputing `base` only for vertices on the cycle: every vertex whose base was inside the blossom moves to the new
  base.
- Running a single global search instead of one search per free root (or resetting the tree state wrongly).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`general_matching.hpp`](../../../cpp/include/flows/general_matching.hpp) | [`general_matching_test.cpp`](../../../cpp/tests/flows/general_matching_test.cpp) |
| C# | [`GeneralMatching.cs`](../../../csharp/src/Algorithms/Flows/GeneralMatching.cs) | [`GeneralMatchingTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/GeneralMatchingTests.cs) |
| Java | [`GeneralMatching.java`](../../../java/src/main/java/algorithms/flows/GeneralMatching.java) | [`GeneralMatchingTest.java`](../../../java/src/test/java/algorithms/flows/GeneralMatchingTest.java) |

Implemented: `general_matching` (Edmonds, `O(V³)`) and `matching_size`. Tests compare with a bitmask DP over vertex
sets on random graphs with up to 12 vertices, check that every pair is an edge and symmetric, and compare with
Hopcroft–Karp on bipartite graphs with 120 vertices.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker general_matching · Matching on General Graph](https://judge.yosupo.jp/problem/general_matching) | graph | maximum matching, `n = 500`, print it |

### Mix (with earlier topics)

General matching appears in contests mostly as the last step of a modelling problem on ICPC regional sets, which are
outside the four verified judges used in this repo. Practise the modelling with the bipartite problems of
[11.05](../05-bipartite-matching/README.md) and check whether the compatibility graph is bipartite first.

## 8. Exercises

1. In the diagram, which odd cycle is contracted during the search from root 4, and what is its base?
2. Show that a triangle with a pendant edge `0-1-2-0, 2-3` has a perfect matching, and find it with the algorithm.
3. Why can every vertex of a blossom be reached by an even-length alternating path from its base?
4. What is the maximum matching of a cycle with `2k + 1` vertices, and why is it never perfect?

<details>
<summary>Answers</summary>

1. From 4 the tree grows to 3 (partner 2) and 0 (partner 1); the edge 2–1 joins the even vertices 2 and 1, closing
   the whole pentagon `4 3 2 1 0`. Its base is the root 4. The search then continues from the blossom and reaches the
   free vertex 5 through 2; here the augmenting path `4 3 2 5` happens not to use the cycle, but the BFS cannot know
   that in advance.
2. `0–1` and `2–3`. Roots 0 (augments `0–1`), then 2: neighbours 1 (matched to 0, tree grows) and 3 (free) — augment
   `2–3`.
3. Going around the odd cycle in one of the two directions, the first edge from the base is unmatched and the edges
   alternate; one of the two directions always arrives through a matched edge.
4. `k` edges: a matching covers an even number of vertices, so one of the `2k + 1` vertices is always left out, and
   `k` alternate edges around the cycle achieve it.

</details>

## References

- [Wikipedia · Blossom algorithm](https://en.wikipedia.org/wiki/Blossom_algorithm)
- Edmonds, J. · Paths, trees, and flowers (1965)
