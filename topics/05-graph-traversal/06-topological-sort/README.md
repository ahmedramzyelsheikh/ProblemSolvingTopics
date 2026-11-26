# 05.06 · Topological sort

> A topological order lists the vertices of a directed graph so that every edge goes from left to right — tasks before
> the tasks that depend on them. It exists exactly when the graph has **no directed cycle** (a DAG). Two linear-time
> methods: **Kahn's algorithm** repeatedly removes a vertex with no remaining incoming edges, and **DFS** outputs vertices
> in reverse order of finishing.

---

## 1. The idea

**Kahn (BFS-like).** Compute in-degrees. Put every in-degree-0 vertex in a queue. Pop `u`, append it to the order and
decrease the in-degree of each successor; any that drop to 0 join the queue. If the order ends with fewer than `n`
vertices, the remaining ones are on or behind a cycle.

![kahn](images/kahn-trace.svg)

**DFS.** Run DFS; when a vertex finishes, append it to a list. Reversing the list gives a topological order, because
for every edge `u → v` in a DAG, `v` finishes before `u`. Meeting a vertex that is still on the stack means a cycle.

**Smallest order.** Replace Kahn's queue by a min-heap (02.06) to get the lexicographically smallest topological order.
(For "smallest label as early as possible" in the reversed sense, run a max-heap on the reversed graph and reverse.)

```mermaid
flowchart TD
    A["directed graph"] --> B["in-degrees"]
    B --> C["queue of in-degree 0 vertices"]
    C --> D{"queue empty?"}
    D -- no --> E["pop u, append to order"]
    E --> F["for u → v: in-degree[v] −= 1; push v at 0"]
    F --> D
    D -- yes --> G{"order has n vertices?"}
    G -- yes --> H["topological order"]
    G -- no --> I["a directed cycle exists"]
```

## 2. Complexity

| Method | Time |
|---|---|
| Kahn with a queue | `O(n + m)` |
| DFS finishing order | `O(n + m)` |
| lexicographically smallest (heap) | `O(m + n log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| prerequisites, build order, course schedules | topological sort |
| "is the dependency graph acyclic?" | Kahn: did all vertices come out? |
| "smallest / lexicographic order respecting constraints" | Kahn with a heap |
| an order of letters from a sorted dictionary | edges from the first difference of adjacent words |
| process a DAG in dependency order (then DP) | topological order first (DP: Phase 9) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the graph has cycles and you need an order of the cycles | no topological order | condense SCCs first (Phase 6) |
| undirected graph | edges have no direction | — (connectivity: 05.03) |
| constraints are inequalities with weights (`x_v ≥ x_u + w`) | plain order is not enough | longest path in the DAG (Phase 9) or difference constraints (Phase 6) |

## 5. Pitfalls

- Using the DFS **preorder** — it is not a topological order; use reverse postorder.
- Not checking that the order has `n` vertices (silent cycles).
- Duplicate edges are fine for Kahn (each copy increments the in-degree once and is removed once).
- Expecting a unique order; there are usually many.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`topological_sort.hpp`](../../../cpp/include/graphs/topological_sort.hpp) | [`topological_sort_test.cpp`](../../../cpp/tests/graphs/topological_sort_test.cpp) |
| C# | [`TopologicalSort.cs`](../../../csharp/src/Algorithms/Graphs/TopologicalSort.cs) | [`TopologicalSortTests.cs`](../../../csharp/tests/Algorithms.Tests/Graphs/TopologicalSortTests.cs) |
| Java | [`TopologicalSort.java`](../../../java/src/main/java/algorithms/graphs/TopologicalSort.java) | [`TopologicalSortTest.java`](../../../java/src/test/java/algorithms/graphs/TopologicalSortTest.java) |

Implemented: `kahn_topological_order`, `dfs_topological_order` (iterative, three states), `smallest_topological_order`
(min-heap); all return nothing on a cycle. Tests compare cycle detection with Floyd–Warshall reachability and the
smallest order with brute force over all permutations of up to 8 vertices.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 207 · Course Schedule](https://leetcode.com/problems/course-schedule/) | Medium | does an order exist? |
| [LeetCode 210 · Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) | Medium | return one order |
| [CSES 1679 · Course Schedule](https://cses.fi/problemset/task/1679) | Graph Algorithms | order or `IMPOSSIBLE` |
| [LeetCode 2115 · Find All Possible Recipes from Given Supplies](https://leetcode.com/problems/find-all-possible-recipes-from-given-supplies/) | Medium | Kahn over strings |
| [LeetCode 802 · Find Eventual Safe States](https://leetcode.com/problems/find-eventual-safe-states/) | Medium | Kahn on the reversed graph |
| [LeetCode 1462 · Course Schedule IV](https://leetcode.com/problems/course-schedule-iv/) | Medium | propagate ancestor sets in topological order |
| [LeetCode 2392 · Build a Matrix With Conditions](https://leetcode.com/problems/build-a-matrix-with-conditions/) | Hard | two independent orders |
| [Codeforces 510C · Fox And Names](https://codeforces.com/problemset/problem/510/C) | 1600 | alphabet from adjacent names |
| [LeetCode 1203 · Sort Items by Groups Respecting Dependencies](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/) | Hard | order groups, then items inside groups |
| [Codeforces 1385E · Directing Edges](https://codeforces.com/problemset/problem/1385/E) | 2000 | orient undirected edges along a topological order |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1757 · Course Schedule II](https://cses.fi/problemset/task/1757) | Advanced Graph Problems | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | max-heap on the reversed graph, then reverse |
| [Codeforces 825E · Minimal Labels](https://codeforces.com/problemset/problem/825/E) | 2300 | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | the same reversed-heap trick for labels |

## 8. Exercises

1. Give all topological orders of the graph with edges `0 → 2, 1 → 2, 2 → 3`.
2. Why is the DFS **preorder** not always a topological order?
3. How does Kahn's algorithm report a cycle, and can it say which vertices are on it?
4. Why does a min-heap Kahn give the lexicographically smallest order?

<details>
<summary>Answers</summary>

1. `0 1 2 3` and `1 0 2 3`.
2. With edges `0 → 2` and `1 → 2`, a DFS from 0 outputs `0, 2` before it ever starts at `1`, so `2` comes before its
   predecessor `1` in preorder; reverse postorder puts `2` after both.
3. The output has fewer than `n` vertices; the leftovers are on a cycle **or downstream** of one, so to print an actual
   cycle use the DFS of 05.07.
4. At every step the first position can only hold an in-degree-0 vertex; choosing the smallest one never blocks a
   smaller choice later (an exchange argument, 01.09).

</details>

## References

- [cp-algorithms · Topological sorting](https://cp-algorithms.com/graph/topological-sort.html)
- [USACO Guide · Topological Sort](https://usaco.guide/gold/toposort)
