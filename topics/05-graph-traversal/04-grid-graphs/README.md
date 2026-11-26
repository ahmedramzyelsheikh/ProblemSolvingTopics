# 05.04 · Grid graphs

> A grid of cells — open floor and walls — is the most common implicit graph in contests. Each open cell is a vertex,
> and its up/down/left/right neighbours are its edges. Nothing is built explicitly: two direction arrays and a bounds
> check generate the neighbours, and BFS or DFS do the rest (flood fill, shortest paths, nearest-source distances).

---

## 1. The idea

```
dr = {-1, 1, 0, 0}   dc = {0, 0, -1, 1}        (8 directions: add the four diagonals)
for d in 0..3: nr = r + dr[d], nc = c + dc[d]; if 0 ≤ nr < R and 0 ≤ nc < C and grid[nr][nc] != '#': ...
```

| Task | Technique |
|---|---|
| count rooms / islands, fill a region | flood fill = DFS or BFS from every unvisited open cell |
| shortest number of moves | BFS from the start (or from the target, to then walk back) |
| distance to the nearest fire / exit / zero | **multi-source** BFS from all of them |
| print the path as `U D L R` | BFS from the target; from the start, always step to a neighbour with distance − 1 |
| reach a cell before the monsters do | two multi-source BFS runs and compare times |

![grid](images/grid-bfs.svg)

A cell `(r, c)` maps to the vertex id `r · C + c` when a flat array is more convenient (DSU on grids, compressed
storage).

```mermaid
flowchart TD
    A["grid of R × C cells"] --> B["queue / stack of cells, distance array R × C"]
    B --> C["pop (r, c)"]
    C --> D["for 4 directions: inside? not a wall? not seen?"]
    D --> E["set distance, push"]
    E --> C
    C --> F["distances / regions / path letters"]
```

## 2. Complexity

| Task | Time | Memory |
|---|---|---|
| BFS / flood fill | `O(R · C)` | `O(R · C)` |
| BFS over states (cell, keys mask) | `O(R · C · 2ᵏ)` | same |

## 3. When to use

| Signal | Use |
|---|---|
| a map with `#` and `.` and "minimum moves" | grid BFS |
| "number of islands / rooms / regions" | flood fill |
| "rotting", "spreading", "distance to nearest" | multi-source grid BFS |
| "can the player escape before the monsters" | multi-source BFS for monsters, then BFS for the player |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| moving costs differ by cell | BFS ignores costs | 0-1 BFS (05.05) or Dijkstra (Phase 6) |
| breaking a wall costs 1, walking costs 0 | two weights | 0-1 BFS (05.05) |
| recursive flood fill on a `1000 × 1000` grid | `10⁶` recursion depth | iterative stack or queue (as here) |
| enormous grids (`10⁹` cells) with few obstacles | too many cells | coordinate compression (01.07) of the interesting rows/columns |

## 5. Pitfalls

- Swapping rows and columns (`grid[x][y]` vs `grid[r][c]`).
- Bounds checks after indexing instead of before.
- Forgetting to mark the start cell visited.
- Multi-source BFS: push all sources **before** the loop, all with distance 0.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`grid.hpp`](../../../cpp/include/graphs/grid.hpp) | [`grid_test.cpp`](../../../cpp/tests/graphs/grid_test.cpp) |
| C# | [`GridSearch.cs`](../../../csharp/src/Algorithms/Graphs/GridSearch.cs) | [`GridSearchTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/GridSearchTests.cs) |
| Java | [`GridSearch.java`](../../../java/src/main/java/algorithms/graphs/GridSearch.java) | [`GridSearchTest.java`](../../../java/src/test/java/algorithms/graphs/GridSearchTest.java) |

Implemented: `grid_distances` (multi-source, walls), `shortest_moves` (a `UDLR` string or `-`), `count_regions`
(iterative flood fill). Tests convert 200 random grids into explicit graphs and compare with graph BFS and connected
components, replaying every returned move string.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 733 · Flood Fill](https://leetcode.com/problems/flood-fill/) | Easy | one region |
| [LeetCode 200 · Number of Islands](https://leetcode.com/problems/number-of-islands/) | Medium | count regions |
| [CSES 1192 · Counting Rooms](https://cses.fi/problemset/task/1192) | Graph Algorithms | count regions, `1000 × 1000` |
| [LeetCode 695 · Max Area of Island](https://leetcode.com/problems/max-area-of-island/) | Medium | region sizes |
| [LeetCode 994 · Rotting Oranges](https://leetcode.com/problems/rotting-oranges/) | Medium | multi-source BFS, time = max distance |
| [LeetCode 542 · 01 Matrix](https://leetcode.com/problems/01-matrix/) | Medium | distance to the nearest zero |
| [LeetCode 1091 · Shortest Path in Binary Matrix](https://leetcode.com/problems/shortest-path-in-binary-matrix/) | Medium | 8 directions |
| [CSES 1193 · Labyrinth](https://cses.fi/problemset/task/1193) | Graph Algorithms | shortest path as `UDLR` |
| [LeetCode 130 · Surrounded Regions](https://leetcode.com/problems/surrounded-regions/) | Medium | flood fill from the border |
| [LeetCode 417 · Pacific Atlantic Water Flow](https://leetcode.com/problems/pacific-atlantic-water-flow/) | Medium | reverse flow from both oceans |
| [CSES 1194 · Monsters](https://cses.fi/problemset/task/1194) | Graph Algorithms | monsters' multi-source BFS vs the player |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1631 · Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the effort, BFS with allowed steps |
| [Codeforces 1365D · Solve The Maze](https://codeforces.com/problemset/problem/1365/D) | 1700 | [01.09](../../01-core-techniques/09-greedy/README.md) | wall in every bad person, then BFS from the exit |
| [LeetCode 864 · Shortest Path to Get All Keys](https://leetcode.com/problems/shortest-path-to-get-all-keys/) | Hard | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | state = (cell, keys mask) |

## 8. Exercises

1. How many BFS pushes happen at most on an `R × C` grid?
2. Why does "BFS from the target, then greedily step to distance − 1" always produce a shortest path?
3. You need the shortest path when diagonal moves are allowed. What changes?
4. How do you find, for every cell, the distance to the nearest of `k` exits?

<details>
<summary>Answers</summary>

1. `R · C` — each open cell is pushed once.
2. Every cell with distance `d > 0` has a neighbour with distance `d − 1` (its BFS parent), so the walk decreases the
   distance by exactly one per move and ends at the target after `d` moves.
3. Use 8 direction pairs; the rest is unchanged.
4. One multi-source BFS with all `k` exits at distance 0.

</details>

## References

- [USACO Guide · Flood Fill](https://usaco.guide/silver/flood-fill)
- [cp-algorithms · Breadth-first search](https://cp-algorithms.com/graph/breadth-first-search.html)
