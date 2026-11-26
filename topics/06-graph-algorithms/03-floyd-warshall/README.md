# 06.03 · Floyd–Warshall

> Floyd–Warshall computes the shortest distance between **every pair** of vertices in `O(n³)` with three nested loops.
> It works with negative edges, detects negative cycles (a negative diagonal entry), reconstructs paths with a `next`
> matrix, and with booleans instead of numbers it computes the transitive closure. For `n ≤ ~400` it is usually the
> simplest correct choice.

---

## 1. The idea

Let `d_k[i][j]` be the shortest `i → j` distance using only intermediate vertices from `{0, …, k}`. Either the best path
avoids `k`, or it goes `i → k → j`:

```
for k: for i: for j:  d[i][j] = min(d[i][j], d[i][k] + d[k][j])
```

The `k` loop **must** be outermost; the update can be done in place.

![by k](images/matrix-by-k.svg)

| Extra | How |
|---|---|
| path reconstruction | `next[i][j]` = first step; on improvement `next[i][j] = next[i][k]` |
| negative cycle through `k` | `d[k][k] < 0` after the loops |
| pairs affected by a negative cycle | `d[i][j] = −∞` if some `k` has `d[k][k] < 0`, `i → k` and `k → j` reachable |
| transitive closure | booleans: `reach[i][j] |= reach[i][k] && reach[k][j]` (bitsets: `O(n³ / 64)`) |
| adding vertices one by one | each new `k` is one outer iteration (Codeforces 295B in reverse) |
| minimax / maximin paths | replace `+, min` by `max, min` |

```mermaid
flowchart TD
    A["d = adjacency matrix (0 on the diagonal, ∞ elsewhere)"] --> B["for k = 0 .. n − 1"]
    B --> C["for every pair (i, j): try i → k → j"]
    C --> B
    B --> D{"d[k][k] < 0 for some k?"}
    D -- no --> E["all-pairs distances, next[][] for paths"]
    D -- yes --> F["mark pairs through such k as −∞"]
```

## 2. Complexity

| Task | Time | Memory |
|---|---|---|
| all pairs | `O(n³)` | `O(n²)` |
| transitive closure with bitsets | `O(n³ / 64)` | `O(n² / 64)` |

`n = 500` → `1.25 · 10⁸` simple operations: fine in C++, tight in Java/C#.

## 3. When to use

| Signal | Use |
|---|---|
| `n ≤ 400–500` and many distance queries | Floyd–Warshall |
| "for every pair", "the city with the fewest neighbours within distance d" | Floyd–Warshall |
| reachability between all pairs, small `n` | transitive closure |
| vertices are added (or removed in reverse) one by one | outer loop on the order of addition |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n = 10⁴` | `10¹²` operations | `n` Dijkstras (06.01) or Johnson (06.04) on sparse graphs |
| one source only | `O(n³)` is wasteful | Dijkstra / Bellman–Ford |
| reachability on a big directed graph | `O(n³)` | SCC + DAG (next batch) |

## 5. Pitfalls

- Putting the `k` loop inside — the algorithm becomes wrong.
- `∞ + ∞` overflow: skip when either part is `∞` (as the implementation does) or use `∞ = 10¹⁸` with care.
- Parallel edges: keep the minimum weight when building the matrix; self-loops with negative weight are negative cycles.
- With negative cycles, intermediate values can decrease exponentially; with very negative weights they can overflow.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`floyd_warshall.hpp`](../../../cpp/include/graph_algorithms/floyd_warshall.hpp) | [`floyd_warshall_test.cpp`](../../../cpp/tests/graph_algorithms/floyd_warshall_test.cpp) |
| C# | [`FloydWarshall.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/FloydWarshall.cs) | [`FloydWarshallTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/FloydWarshallTests.cs) |
| Java | [`FloydWarshall.java`](../../../java/src/main/java/algorithms/graphalgorithms/FloydWarshall.java) | [`FloydWarshallTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/FloydWarshallTest.java) |

Implemented: `floyd_warshall` (distances with `−∞` for pairs through negative cycles, `next` matrix), `all_pairs_path`,
`transitive_closure`. Tests compare every row with Bellman–Ford from that source on 300 random graphs with negative
weights and check every reconstructed path.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1672 · Shortest Routes II](https://cses.fi/problemset/task/1672) | Graph Algorithms | `n = 500`, `10⁵` queries |
| [LeetCode 1334 · Find the City With the Smallest Number of Neighbors at a Threshold Distance](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/) | Medium | count per row |
| [LeetCode 2976 · Minimum Cost to Convert String I](https://leetcode.com/problems/minimum-cost-to-convert-string-i/) | Medium | Floyd on 26 letters |
| [Codeforces 1204C · Anna, Svyatoslav and Maps](https://codeforces.com/problemset/problem/1204/C) | 1700 | keep only vertices that are not shortcut |
| [Codeforces 295B · Greg and Graph](https://codeforces.com/problemset/problem/295/B) | 1700 | add vertices in reverse deletion order |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2959 · Number of Possible Sets of Closing Branches](https://leetcode.com/problems/number-of-possible-sets-of-closing-branches/) | Hard | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | Floyd on every subset of kept vertices |
| [Codeforces 1196F · K-th Path](https://codeforces.com/problemset/problem/1196/F) | 2200 | [01.01](../../01-core-techniques/01-sorting/README.md), [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | only the `k` lightest edges matter: compress their endpoints, Floyd |

## 8. Exercises

1. Why must `k` be the outer loop?
2. How do you detect that the pair `(i, j)` has no shortest path because of a negative cycle?
3. How many operations for `n = 500`? For `n = 2000`?
4. How do you answer "is `j` reachable from `i`" for all pairs, `n = 2000`?

<details>
<summary>Answers</summary>

1. The invariant is "paths using only intermediate vertices `0..k`". With `k` inside, `d[i][k]` may not yet include
   paths through earlier vertices when it is used.
2. After the loops, if some `k` with `d[k][k] < 0` has `i → k` and `k → j` reachable, the distance is `−∞`.
3. `1.25 · 10⁸` (fine) and `8 · 10⁹` (too slow).
4. Transitive closure with bitsets: `2000³ / 64 ≈ 1.25 · 10⁸` word operations.

</details>

## References

- [cp-algorithms · Floyd–Warshall algorithm](https://cp-algorithms.com/graph/all-pair-shortest-path-floyd-warshall.html)
- [USACO Guide · Shortest Paths (Floyd–Warshall section)](https://usaco.guide/gold/shortest-paths)
