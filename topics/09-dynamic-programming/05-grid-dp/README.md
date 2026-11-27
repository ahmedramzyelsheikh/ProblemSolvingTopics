# 09.05 · Grid DP

> When moves only go right and down (or any direction that never returns), the cells of a grid form a DAG and can be
> filled row by row: `ways[r][c] = ways[r−1][c] + ways[r][c−1]`, `best[r][c] = cost + min(up, left)`. Richer states
> add what the walk must remember — a second walker, a direction, a count of used moves — and the same row-by-row
> order still works.

---

## 1. The idea

![paths](images/paths.svg)

```
for r in rows: for c in cols:
    if blocked: ways = 0; continue
    ways[r][c] = (r > 0 ? ways[r−1][c] : 0) + (c > 0 ? ways[r][c−1] : 0)      start cell = 1
```

**One row of memory.** Scanning left to right, `ways[c]` still holds the row above and `ways[c − 1]` already holds
the current row: `ways[c] += ways[c − 1]`.

**Typical cell recurrences.**

| Question | Recurrence |
|---|---|
| number of paths | `up + left` |
| cheapest path | `cost + min(up, left)` |
| largest all-ones square ending here | `1 + min(up, left, diagonal)` |
| minimum starting health (backwards) | `max(1, min(down, right) − cell)` from the goal |
| two walkers at once (cherry pickup) | state `(step, r1, r2)`, columns follow from the step |

```mermaid
flowchart TD
    A["grid, monotone moves"] --> B["cell (r, c) depends on earlier cells"]
    B --> C["fill row by row"]
    C --> D{"needs extra memory of the walk?"}
    D -- no --> E["one value per cell, one row kept"]
    D -- yes --> F["add the extra dimension: walker 2, direction, k"]
    A --> G{"moves in all directions?"}
    G -- yes --> H["not a DAG: BFS / Dijkstra (05.04, 06.01)"]
```

## 2. Complexity

| Variant | Time | Memory |
|---|---|---|
| paths / cheapest / squares | `O(nm)` | `O(m)` |
| two walkers | `O((n + m) · n²)` | `O(n²)` |
| `k` extra steps of state | `O(nmk)` | `O(mk)` |

## 3. When to use

| Signal | Use |
|---|---|
| "only right or down", "from the top-left to the bottom-right" | grid DP |
| largest square / rectangle of ones | square recurrence (rectangle: histograms + stack) |
| two paths that collect values once | two walkers moving together |
| health / fuel that must stay positive | DP from the goal backwards |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| moves in four directions | cycles, no fill order | BFS (05.04) or Dijkstra (06.01) |
| counts with huge grids but few obstacles | `nm` cells too many | combinatorics over obstacles (03.12) |
| widest / bottleneck path with any moves | — | DSU or Dijkstra variants |

## 5. Pitfalls

- Blocked start or end cell: the answer is 0, not 1.
- First row / column: only one neighbour exists.
- Backwards problems (health) filled forwards give wrong answers.
- Overflow on path counts: reduce modulo or use 64-bit when the statement allows.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`grid_dp.hpp`](../../../cpp/include/dynamic_programming/grid_dp.hpp) | [`grid_dp_test.cpp`](../../../cpp/tests/dynamic_programming/grid_dp_test.cpp) |
| C# | [`GridDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/GridDp.cs) | [`GridDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/GridDpTests.cs) |
| Java | [`GridDp.java`](../../../java/src/main/java/algorithms/dp/GridDp.java) | [`GridDpTest.java`](../../../java/src/test/java/algorithms/dp/GridDpTest.java) |

Implemented: `count_grid_paths` (traps, one row), `min_path_sum` and `largest_square`. Tests enumerate every
right/down path of small random grids and every square.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 62 · Unique Paths](https://leetcode.com/problems/unique-paths/) | Medium | up + left |
| [CSES 1638 · Grid Paths I](https://cses.fi/problemset/task/1638) | Dynamic Programming | traps, modulo |
| [LeetCode 64 · Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) | Medium | cheapest path |
| [LeetCode 221 · Maximal Square](https://leetcode.com/problems/maximal-square/) | Medium | min of three neighbours |
| [LeetCode 174 · Dungeon Game](https://leetcode.com/problems/dungeon-game/) | Hard | fill from the goal |
| [Codeforces 429B · Working out](https://codeforces.com/problemset/problem/429/B) | 1600 | four corner tables |
| [LeetCode 741 · Cherry Pickup](https://leetcode.com/problems/cherry-pickup/) | Hard | two walkers |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 85 · Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/) | Hard | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | heights per row + monotonic stack |

## 8. Exercises

1. Fill the path counts for the grid in the diagram yourself and confirm the answer 3.
2. Why is one array enough for counting paths?
3. Why must the dungeon problem be solved from the bottom-right corner?
4. Two walkers start at the top-left together. Why is `(step, r1, r2)` a complete state?

<details>
<summary>Answers</summary>

1. Rows `1 1 1 1`, `1 * 1 2`, `1 1 2 *`, `* 1 3 3`.
2. Cell `(r, c)` needs only `(r − 1, c)` — still in the array — and `(r, c − 1)` — already overwritten with the
   current row, exactly what we want.
3. The needed health at a cell depends on what happens *after* it; going backwards, the future is already known.
4. After `step` moves, `c = step − r` for each walker; their positions are fully determined, and two walkers on the
   same cell can be detected to count a value once.

</details>

## References

- [USACO Guide · Paths on Grids](https://usaco.guide/gold/paths-grids)
- [CSES · Grid Paths I](https://cses.fi/problemset/task/1638)
- [cp-algorithms · Introduction to Dynamic Programming](https://cp-algorithms.com/dynamic_programming/intro-to-dp.html)
