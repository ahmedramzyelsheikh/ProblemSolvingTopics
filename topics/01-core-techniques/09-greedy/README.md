# 01.09 · Greedy and exchange arguments

> A greedy algorithm builds the answer one irrevocable choice at a time, always taking what looks best **now**. It is
> the shortest code in this phase and the easiest to get wrong: most greedy ideas are false. This topic is about
> telling the difference — proving a greedy choice with an exchange argument, and recognising the problems where only
> DP or search works.

---

## 1. The idea

A greedy algorithm is correct when two properties hold:

1. **Greedy-choice property** — some optimal solution starts with the greedy choice.
2. **Optimal substructure** — after making that choice, what remains is a smaller instance of the same problem.

The standard proof is the **exchange argument**: take any optimal solution `O` that differs from the greedy solution
`G`. Find the first place where they differ, swap the element in `O` for the one `G` chose, and show the result is still
valid and **no worse**. Repeating the swap turns `O` into `G` without losing quality, so `G` is optimal.

```mermaid
flowchart TD
    A["candidate greedy rule"] --> B["try to break it:<br/>small counterexamples by hand + brute force"]
    B -- "counterexample found" --> C["not greedy: DP, search, or a different rule"]
    B -- "survives" --> D["exchange argument:<br/>swap an optimal solution towards greedy"]
    D -- "swap never makes it worse" --> E["greedy is optimal → implement"]
    D -- "a swap can hurt" --> C
    E --> F["stress test against brute force (00.04)"]
```

## 2. Classic greedy rules and their proofs

### Activity selection — earliest end first

Choose the maximum number of non-overlapping intervals. Sort by **end** time and take every interval that starts after
the last taken one ends.

*Exchange:* let `O` be optimal and `g` the interval with the earliest end. If `O` does not contain `g`, replace the
first interval of `O` with `g`: `g` ends no later, so it cannot conflict with the rest of `O`. Same count, now starts
with `g`.

![activity selection](images/activity-selection.svg)

Sorting by **start** time or by **length** both fail: one long early interval, or one short interval that overlaps two
others, breaks them.

### Tasks and deadlines — shortest processing time first

Each task has a duration `d` and a deadline; finishing at time `f` gives `deadline − f` (possibly negative). Maximise
the total ([CSES 1630](https://cses.fi/problemset/task/1630)). The deadlines add up to a constant, so we only minimise
`Σ fᵢ`. *Exchange:* if a longer task runs right before a shorter one, swapping them lowers the finish time of the pair's
first slot and keeps the second one equal — the sum strictly decreases. So the sorted order by duration is optimal.

### Smallest sum that cannot be formed

Sort the coins. If every value in `[1, r)` can be formed and the next coin `c ≤ r`, then every value in `[1, r + c)` can
be formed. The first coin with `c > r` leaves `r` unreachable forever (all remaining coins are even bigger)
([CSES 2183](https://cses.fi/problemset/task/2183)).

### Jump game II — BFS by layers, greedily

From index `i` you can jump up to `a[i]` steps. Treat the indices reachable with `k` jumps as one layer; the next layer
ends at the farthest index reachable from the current layer. One pass, `O(n)`.

### Gas station

If the total gas is at least the total cost, a valid start exists. Scanning from 0, whenever the tank becomes negative
at station `i`, no station in `[start, i]` can be the start (each of them reaches `i` with even less gas), so restart
at `i + 1`.

### Fractional knapsack

Items can be cut. Take items by decreasing **value per weight**; *exchange:* any optimal solution that takes less of a
denser item and more of a less dense one improves by shifting weight towards the denser item. The comparison is done
with cross-multiplication (`v₁ · w₂ > v₂ · w₁`) to avoid floating-point errors.

### When greedy fails: coin change and 0/1 knapsack

![coin counterexample](images/coin-counterexample.svg)

"Largest coin first" is optimal for canonical systems such as `{1, 5, 10, 25}`, but for `{1, 3, 4}` and amount `6` it
uses `4 + 1 + 1` while `3 + 3` is better. The same goes for the **0/1** knapsack (items cannot be cut): taking the
densest item first can waste capacity. Both need dynamic programming (phase 9).

## 3. Complexity

| Problem | Greedy | Time |
|---|---|---|
| activity selection | earliest end | `O(n log n)` |
| tasks and deadlines | shortest duration first | `O(n log n)` |
| smallest unreachable sum | sorted prefix reach | `O(n log n)` |
| jump game II | layer by layer | `O(n)` |
| gas station | restart after a negative tank | `O(n)` |
| fractional knapsack | value density | `O(n log n)` |

## 4. When to use

| Signal | Typical greedy |
|---|---|
| "maximum number of non-overlapping …", "minimum number of points to hit all intervals" | sort by end |
| "order the jobs to minimise the total / average waiting time" | shortest first (exchange two neighbours) |
| "pair elements to minimise the maximum pair" | sort, pair smallest with largest |
| "is every value up to X reachable" with sorted items | prefix reach |
| the choice at each step does not change which future choices are possible | greedy is likely correct |
| an exchange of two neighbours in any solution can be compared locally | sort by the comparator that the exchange gives |

## 5. When not to (and what to do instead)

| Situation | Why greedy fails | Instead |
|---|---|---|
| coin change with arbitrary coins, 0/1 knapsack | a locally best choice blocks a globally better combination | dynamic programming (phase 9) |
| "minimum number of coins / steps" where steps interact | the future depends on the exact state, not on a summary | BFS or DP over states |
| you cannot find a counterexample **and** cannot prove it | many wrong greedy solutions pass samples | stress test against a brute force before submitting |
| a choice changes what is allowed later in complex ways (scheduling with profits) | earliest-end ignores weights | weighted interval scheduling: sort + DP + binary search |
| you need **all** optimal solutions or their count | greedy gives one | DP / backtracking |

## 6. Pitfalls

- Sorting by the wrong key: start vs end, ratio vs value, ascending vs descending.
- Ties: decide what happens on equal keys (equal end times, equal durations) and test it.
- Floating-point ratios in comparators — use cross-multiplication with 128-bit or `BigInteger` when products overflow.
- Trusting a greedy because it passes the samples. Run `00.04` stress tests: brute force over permutations or subsets
  for `n ≤ 8` catches most wrong greedy rules in seconds.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`greedy.hpp`](../../../cpp/include/core_techniques/greedy.hpp) | [`greedy_test.cpp`](../../../cpp/tests/core_techniques/greedy_test.cpp) |
| C# | [`Greedy.cs`](../../../csharp/src/Algorithms/CoreTechniques/Greedy.cs) | [`GreedyTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/GreedyTests.cs) |
| Java | [`Greedy.java`](../../../java/src/main/java/algorithms/coretechniques/Greedy.java) | [`GreedyTest.java`](../../../java/src/test/java/algorithms/coretechniques/GreedyTest.java) |

Implemented: `max_non_overlapping`, `tasks_and_deadlines`, `smallest_unreachable_sum`, `min_jumps`,
`gas_station_start`, `fractional_knapsack`, `greedy_coin_count`. Every rule is checked against exhaustive search over
subsets or permutations; the coin tests confirm greedy is optimal for `{1, 5, 10, 25}` up to 300 and wrong for `{1, 3, 4}`.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 860 · Lemonade Change](https://leetcode.com/problems/lemonade-change/) | Easy | give change with the largest bill first |
| [LeetCode 122 · Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/) | Medium | take every positive difference |
| [LeetCode 55 · Jump Game](https://leetcode.com/problems/jump-game/) | Medium | farthest reachable index |
| [LeetCode 45 · Jump Game II](https://leetcode.com/problems/jump-game-ii/) | Medium | layers of reachability |
| [LeetCode 134 · Gas Station](https://leetcode.com/problems/gas-station/) | Medium | restart after a negative tank |
| [LeetCode 763 · Partition Labels](https://leetcode.com/problems/partition-labels/) | Medium | extend the part to the last occurrence |
| [LeetCode 135 · Candy](https://leetcode.com/problems/candy/) | Hard | two passes, left and right constraints |
| [Codeforces 1399B · Gifts Fixing](https://codeforces.com/problemset/problem/1399/B) | 800 | per item, combine the two decreases |
| [CSES 1092 · Two Sets](https://cses.fi/problemset/task/1092) | Introductory Problems | take numbers from n downwards |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 160A · Twins](https://codeforces.com/problemset/problem/160/A) | 900 | [01.01](../01-sorting/README.md) | take the largest coins first |
| [Codeforces 230A · Dragons](https://codeforces.com/problemset/problem/230/A) | 1000 | [01.01](../01-sorting/README.md) | fight the weakest dragon first |
| [LeetCode 455 · Assign Cookies](https://leetcode.com/problems/assign-cookies/) | Easy | [01.01](../01-sorting/README.md), [01.04](../04-two-pointers/README.md) | smallest cookie that satisfies each child |
| [LeetCode 1029 · Two City Scheduling](https://leetcode.com/problems/two-city-scheduling/) | Medium | [01.01](../01-sorting/README.md) | sort by the cost difference (exchange argument) |
| [CSES 1629 · Movie Festival](https://cses.fi/problemset/task/1629) | Sorting and Searching | [01.01](../01-sorting/README.md) | activity selection |
| [LeetCode 435 · Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) | Medium | [01.01](../01-sorting/README.md) | remove the fewest = keep the most |
| [LeetCode 452 · Minimum Number of Arrows to Burst Balloons](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/) | Medium | [01.01](../01-sorting/README.md) | shoot at the earliest end |
| [CSES 1630 · Tasks and Deadlines](https://cses.fi/problemset/task/1630) | Sorting and Searching | [01.01](../01-sorting/README.md) | shortest processing time first |
| [CSES 2183 · Missing Coin Sum](https://cses.fi/problemset/task/2183) | Sorting and Searching | [01.01](../01-sorting/README.md) | prefix reach |
| [Codeforces 479C · Exams](https://codeforces.com/problemset/problem/479/C) | 1400 | [01.01](../01-sorting/README.md) | sort by official date, take the earlier day when possible |
| [Codeforces 1539C · Stable Groups](https://codeforces.com/problemset/problem/1539/C) | 1200 | [01.01](../01-sorting/README.md) | close the smallest gaps first |
| [CSES 1090 · Ferris Wheel](https://cses.fi/problemset/task/1090) | Sorting and Searching | [01.01](../01-sorting/README.md), [01.04](../04-two-pointers/README.md) | pair the heaviest with the lightest |
| [LeetCode 881 · Boats to Save People](https://leetcode.com/problems/boats-to-save-people/) | Medium | [01.01](../01-sorting/README.md), [01.04](../04-two-pointers/README.md) | same pairing argument |

## 9. Exercises

1. Prove that "earliest start first" fails for activity selection with a 3-interval counterexample.
2. Minimum number of points such that every interval contains at least one point.
3. Jobs with durations and **weights**; minimise `Σ weight · finish time`. Find the comparator by exchanging two
   neighbours.
4. Why does "largest coin first" work for `{1, 2, 5, 10}` but not for `{1, 3, 4}`? Give the smallest failing amount
   for `{1, 15, 25}`.

<details>
<summary>Answers</summary>

1. `[0, 10)`, `[1, 2)`, `[3, 4)`: earliest start takes `[0, 10)` (1 interval), the optimum takes the two short ones.
2. Sort by end; put a point at the end of the first interval not yet hit — the same exchange as activity selection.
3. Job `a` before `b` is better when `d_a · w_b < d_b · w_a`, i.e. sort by `d / w` ascending (Smith's rule); compare
   with cross-multiplication.
4. In `{1, 2, 5, 10}` every coin is at least twice the previous and the system is canonical; `{1, 3, 4}` fails at 6.
   For `{1, 15, 25}` the first failure is `30` (`25 + 5·1` = 6 coins vs `15 + 15` = 2).

</details>

## References

- CLRS, chapter 16 (greedy algorithms, activity selection, exchange arguments)
- [USACO Guide · Greedy Algorithms with Sorting](https://usaco.guide/silver/greedy-sorting)
- [cp-algorithms · Scheduling jobs on one machine](https://cp-algorithms.com/schedules/schedule_one_machine.html)
