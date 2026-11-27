# 09.08 · Bitmask DP

> When a state must remember *which* of `n ≤ 20` items are already used, store that set as the bits of an integer.
> `best[mask]` (or `best[mask][last]`) then ranges over `2ⁿ` (× `n`) states, and transitions add one item:
> `mask | 1 << i`. Travelling salesman, Hamiltonian paths, assignment, packing into bins — all exponential, but
> `2ⁿ · n²` beats `n!` by miles.

---

## 1. The idea

| Problem | State | Transition |
|---|---|---|
| TSP / Hamiltonian path | `(mask, last)`: visited set, current city | go to an unvisited `w` |
| assignment (`n` workers, `n` jobs) | `mask` of used jobs; the worker is `popcount(mask)` | give the next worker job `j ∉ mask` |
| packing (elevator rides) | `mask` → `(rides, last load)` | append person `p` to the last ride or open a new one |
| partition into `k` equal groups | `mask` → current partial sum | same as packing with sum `S/k` |

![elevator](images/elevator.svg)

```
best[1 << 0][0] = 0                                  start in city 0
for mask in increasing order:                         subsets before supersets
    for last in mask: for w not in mask:
        best[mask | 1 << w][w] = min(…, best[mask][last] + dist[last][w])
answer = min over last of best[full][last] + dist[last][0]
```

**Bit tricks used everywhere.** `mask >> i & 1` (is `i` in?), `mask | 1 << i` (add), `mask ^ 1 << i` (remove),
`popcount(mask)` (size), `for (s = mask; s; s = (s − 1) & mask)` (all non-empty submasks; all masks with all
submasks cost `3ⁿ`).

```mermaid
flowchart TD
    A["n ≤ 20 items, the state needs the set of used items"] --> B{"does the order inside the set matter?"}
    B -- "only the last one" --> C["(mask, last): O(2ⁿ n²)"]
    B -- "no" --> D["mask: O(2ⁿ n)"]
    A --> E{"transition = choose a whole subset?"}
    E -- yes --> F["iterate submasks: O(3ⁿ)"]
```

## 2. Complexity

| Shape | Time | Memory | `n` up to |
|---|---|---|---|
| `best[mask]`, add one item | `O(2ⁿ n)` | `O(2ⁿ)` | 20–23 |
| `best[mask][last]` | `O(2ⁿ n²)` | `O(2ⁿ n)` | 16–20 |
| submask enumeration | `O(3ⁿ)` | `O(2ⁿ)` | 15–17 |

## 3. When to use

| Signal | Use |
|---|---|
| `n ≤ 20` and "each item used once" | bitmask over items |
| visit all cities / all vertices | `(mask, last)` |
| match `n` people to `n` tasks | assignment DP |
| split items into groups with a capacity | `(rides, load)` packing |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n = 40` | `2⁴⁰` states | meet in the middle (01.12) |
| assignment with `n = 500` | exponential | Hungarian algorithm (phase 11) |
| only the *number* of used items matters | the mask is overkill | DP over a count |
| sums over all subsets of a mask | `3ⁿ` loops | SOS DP (09.09) |

## 5. Pitfalls

- `1 << n` overflows `int` for `n ≥ 31`; use 64-bit masks or keep `n` small.
- Iterating masks in the wrong order (supersets before their subsets).
- Memory: `2²⁰ · 20` 64-bit values is 160 MB; use 32-bit or drop the `last` dimension when possible.
- TSP: fix the start city, otherwise every cycle is counted `n` times.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bitmask_dp.hpp`](../../../cpp/include/dynamic_programming/bitmask_dp.hpp) | [`bitmask_dp_test.cpp`](../../../cpp/tests/dynamic_programming/bitmask_dp_test.cpp) |
| C# | [`BitmaskDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/BitmaskDp.cs) | [`BitmaskDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/BitmaskDpTests.cs) |
| Java | [`BitmaskDp.java`](../../../java/src/main/java/algorithms/dp/BitmaskDp.java) | [`BitmaskDpTest.java`](../../../java/src/test/java/algorithms/dp/BitmaskDpTest.java) |

Implemented: `tsp_min_cycle` (missing edges allowed), `count_hamiltonian_paths` (from 0 to `n − 1`),
`min_rides` (packing) and `min_assignment`. Tests enumerate every permutation of up to 7 items.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 526 · Beautiful Arrangement](https://leetcode.com/problems/beautiful-arrangement/) | Medium | mask of used numbers |
| [LeetCode 1879 · Minimum XOR Sum of Two Arrays](https://leetcode.com/problems/minimum-xor-sum-of-two-arrays/) | Hard | assignment DP |
| [CSES 1690 · Hamiltonian Flights](https://cses.fi/problemset/task/1690) | Graph Algorithms | `(mask, last)` counting |
| [CSES 1653 · Elevator Rides](https://cses.fi/problemset/task/1653) | Dynamic Programming | `(rides, load)` packing |
| [LeetCode 698 · Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) | Medium | packing with sum `S/k` |
| [Codeforces 580D · Kefa and Dishes](https://codeforces.com/problemset/problem/580/D) | 1800 | `(mask, last)` with pair bonuses |
| [LeetCode 943 · Find the Shortest Superstring](https://leetcode.com/problems/find-the-shortest-superstring/) | Hard | TSP on overlaps, rebuild |
| [Codeforces 8C · Looking for Order](https://codeforces.com/problemset/problem/8/C) | 2000 | always take the lowest unused item |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 847 · Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) | Hard | [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | BFS over `(node, mask)` |
| [Codeforces 453B · Little Pony and Harmony Chest](https://codeforces.com/problemset/problem/453/B) | 2000 | [03.02](../../03-math/02-primes-and-sieves/README.md) | mask of used small primes |

## 8. Exercises

1. How many states and transitions does TSP have for `n = 16`?
2. Why is the worker index `popcount(mask)` in the assignment DP, and what does it save?
3. In the elevator table, why is `(2, 3)` better than `(2, 9)` for the full mask?
4. Show that enumerating every submask of every mask costs `3ⁿ`.

<details>
<summary>Answers</summary>

1. `2¹⁶ · 16 ≈ 10⁶` states, each with up to 16 transitions: about `1.7 · 10⁷` steps.
2. Workers are processed in a fixed order, so after assigning `k` jobs the next worker is the `k`-th; the worker
   does not need its own dimension, saving a factor `n`.
3. Both use two rides, but a lighter last ride leaves more room for anyone added later; comparing pairs
   lexicographically keeps the state that dominates.
4. Each element is either outside the mask, inside the mask but outside the submask, or inside both: three choices
   per element, `3ⁿ` pairs in total.

</details>

## References

- [cp-algorithms · Submask enumeration](https://cp-algorithms.com/algebra/all-submasks.html)
- [USACO Guide · Bitmask DP](https://usaco.guide/gold/dp-bitmasks)
- [Wikipedia · Held–Karp algorithm](https://en.wikipedia.org/wiki/Held%E2%80%93Karp_algorithm)
