# 11.06 · Hungarian algorithm

> The assignment problem: `n` workers, `m ≥ n` jobs, `cost[i][j]` for worker `i` on job `j`; give every worker a
> different job with minimum total cost. The Hungarian algorithm keeps **potentials** `u[i]` and `v[j]` with
> `cost[i][j] ≥ u[i] + v[j]`, adds workers one at a time, and grows the matching only along **tight** edges
> (`cost = u + v`). It runs in `O(n² m)` — `O(n³)` for square matrices — and its potentials prove optimality.

---

## 1. The idea

**Duality.** For any potentials with `u[i] + v[j] ≤ cost[i][j]` on every edge, every perfect assignment costs at least
`Σ u + Σ v` (sum the inequality over the assigned pairs). If an assignment uses only tight edges, it costs exactly
`Σ u + Σ v` — so it is optimal.

**Adding row `i`.** Search for an augmenting path from row `i` to a free column using only tight edges, like Kuhn
(11.05). When the search gets stuck, let `δ` be the smallest **reduced cost** `cost[i'][j] − u[i'] − v[j]` from a
visited row to an unvisited column; raise `u` on visited rows by `δ` and lower `v` on visited columns by `δ`. Edges
inside the visited part stay tight, at least one new edge becomes tight, and no reduced cost goes negative. Keeping the
minimum reduced cost of each column (`best[j]`) makes every raise `O(m)`, so one row costs `O(n m)`.

![potentials](images/potentials.svg)

| Variant | How |
|---|---|
| maximise total weight | run on `−weight` |
| `n > m` (more workers than jobs) | transpose |
| forbidden pairs | cost `= +∞` (a large number), check the answer |
| `n` workers, jobs with capacities | repeat a job's column capacity times, or use min-cost flow (11.04) |

```mermaid
flowchart TD
    A["u = v = 0, no row assigned"] --> B["add row i: search along tight edges"]
    B --> C{"free column reached?"}
    C -- no --> D["δ = min reduced cost to an unvisited column"]
    D --> E["u += δ on visited rows, v −= δ on visited columns"]
    E --> B
    C -- yes --> F["flip the alternating path"]
    F --> G{"rows left?"}
    G -- yes --> B
    G -- no --> H["cost = Σ u + Σ v"]
```

## 2. Complexity

| Algorithm | Time | Memory |
|---|---|---|
| Hungarian with potentials (this topic) | `O(n² m)` | `O(n + m)` besides the matrix |
| min-cost flow on the assignment network | `O(n³ log n)` | `O(n²)` |
| bitmask DP over columns | `O(n · 2ⁿ)` | `O(2ⁿ)`, only for `n ≤ 20` |

## 3. When to use

| Signal | Use |
|---|---|
| a square (or `n ≤ m`) cost matrix, one-to-one assignment | Hungarian |
| `n` up to `500` (`O(n³)` ≈ `10⁸`) | Hungarian |
| maximum weight perfect matching in a **bipartite** graph | Hungarian on negated weights |
| you need a certificate of optimality | the potentials |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| sparse bipartite graph, weights only on few edges | the matrix is mostly `+∞` | min-cost flow (11.04) |
| jobs take several workers, or extra constraints | not one-to-one | min-cost flow with capacities |
| `n ≤ 15` and quick code wanted | potentials are fiddly | bitmask DP (09.08) |
| weighted matching in a general graph | Hungarian needs bipartite | weighted blossom (beyond this repo) |

## 5. Pitfalls

- Using `INT_MAX` as "forbidden" and then adding potentials to it — overflow. Use a value larger than any real answer
  but far from the type limit.
- Forgetting that the algorithm needs `n ≤ m`; transpose when there are more rows than columns.
- Mixing 0-based and 1-based indices: the classic implementation reserves column 0 as the starting point.
- Maximising by negating the costs and forgetting to negate the result.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`hungarian.hpp`](../../../cpp/include/flows/hungarian.hpp) | [`hungarian_test.cpp`](../../../cpp/tests/flows/hungarian_test.cpp) |
| C# | [`Hungarian.cs`](../../../csharp/src/Algorithms/Flows/Hungarian.cs) | [`HungarianTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/HungarianTests.cs) |
| Java | [`Hungarian.java`](../../../java/src/main/java/algorithms/flows/Hungarian.java) | [`HungarianTest.java`](../../../java/src/test/java/algorithms/flows/HungarianTest.java) |

Implemented: `hungarian` (cost and assignment for `n ≤ m`) and `max_weight_assignment`. Tests compare with trying
every assignment on rectangular matrices with negative costs, and with min-cost flow (11.04) on `40 × 40` matrices.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2129 · Task Assignment](https://cses.fi/problemset/task/2129) | Advanced Techniques | minimum cost, print the pairs |
| [Library Checker assignment · Assignment Problem](https://judge.yosupo.jp/problem/assignment) | graph | `n = 500` with potentials as a certificate |
| [LeetCode 1947 · Maximum Compatibility Score Sum](https://leetcode.com/problems/maximum-compatibility-score-sum/) | Medium | maximise, small `n` |
| [LeetCode 2850 · Minimum Moves to Spread Stones Over Grid](https://leetcode.com/problems/minimum-moves-to-spread-stones-over-grid/) | Medium | extra stones ↔ empty cells, Manhattan costs |
| [Codeforces 1437C · Chef Monocarp](https://codeforces.com/problemset/problem/1437/C) | 1800 | dishes ↔ minutes, cost `|t − T|` |
| [Codeforces 491C · Deciphering](https://codeforces.com/problemset/problem/491/C) | 2300 | letter ↔ letter, maximise agreements |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1107F · Vasya and Endless Credits](https://codeforces.com/problemset/problem/1107/F) | 2600 | [01.01](../../01-core-techniques/01-sorting/README.md) | offer ↔ month-before-the-end, maximise |

## 8. Exercises

1. Check the diagram's final potentials: are all reduced costs `cost − u − v` non-negative, and zero on the assignment?
2. Why does `Σ u + Σ v` never exceed the cost of any assignment?
3. How do you solve the problem when there are more workers than jobs and every job must be done?
4. Why does the `best[j]` array make one row `O(nm)` instead of `O(n²m)`?

<details>
<summary>Answers</summary>

1. `u = 4 6 4 4`, `v = 0 −2 −3 0`: for example `cost[0][1] − u[0] − v[1] = 2 − 4 + 2 = 0` and
   `cost[0][0] − 4 − 0 = 5 ≥ 0`; the four assigned cells all give 0, and `Σ u + Σ v = 18 − 5 = 13` = the cost.
2. Summing `u[i] + v[j] ≤ cost[i][j]` over the pairs of any assignment covers every row and every used column once
   (unused columns have `v ≤ 0` here), so the sum of potentials is at most the cost.
3. Transpose: jobs become rows (`n ≤ m` again), and each job picks a distinct worker.
4. `best[j]` keeps the minimum reduced cost into column `j` over all visited rows and is updated in `O(m)` when a row is
   visited; finding `δ` is then `O(m)` instead of scanning every visited row again.

</details>

## References

- [cp-algorithms · Hungarian algorithm for solving the assignment problem](https://cp-algorithms.com/graph/hungarian-algorithm.html)
- [Wikipedia · Hungarian algorithm](https://en.wikipedia.org/wiki/Hungarian_algorithm)
- Kuhn, H. W. · The Hungarian method for the assignment problem (1955)
