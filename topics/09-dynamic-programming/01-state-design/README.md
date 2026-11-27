# 09.01 · DP state design

> Dynamic programming is recursion with memory: describe the answer by a **state** small enough to enumerate, write
> how a state follows from smaller states (the **transition**), and evaluate every state once. The whole skill is
> choosing the state — what you must remember about the past to decide the future, and nothing more.

---

## 1. The idea

Four questions design every DP:

| Question | Coins example (`coins`, target sum) |
|---|---|
| **State**: what describes a sub-problem? | `s` = the sum still to build |
| **Value**: what do we store per state? | fewest coins / number of ways |
| **Transition**: how does a state use smaller ones? | last coin `c`: look at `s − c` |
| **Base and order**: where does it start, in which order are states ready? | `s = 0`; increasing `s` |

![states](images/coin-states.svg)

**Same state, different questions.** "Minimum coins" combines with `min`, "ordered ways" with `+`. "Unordered
combinations" needs a different state — `(coins used so far, s)` — which becomes the loop order *coins outer, sum
inner* on one array.

**Top-down vs bottom-up.**

```
top-down (memoised recursion)             bottom-up (table)
solve(s):                                 best[0] = 0
    if s == 0: return 0                   for s in 1..target:
    if memo[s] known: return memo[s]          for c in coins: if c ≤ s:
    memo[s] = min(solve(s − c) + 1)               best[s] = min(best[s], best[s − c] + 1)
```

Top-down only visits reachable states and is easy to write; bottom-up avoids recursion depth and lets you drop old
rows to save memory.

**Checking a state.** It is right when (1) the future does not depend on *how* you reached it, and (2) the number of
states × transitions fits the time limit.

```mermaid
flowchart TD
    A["problem asks for an optimum or a count over choices"] --> B["what must I remember to continue?"]
    B --> C["state + value"]
    C --> D["transition from smaller states"]
    D --> E{"states × transitions small enough?"}
    E -- no --> B
    E -- yes --> F["base cases + evaluation order"]
    F --> G["top-down memo or bottom-up table"]
```

## 2. Complexity

| Quantity | Typical meaning |
|---|---|
| time | `#states × cost per transition` |
| memory | `#states`, or one or two layers when only the previous layer is used |
| coins example | `O(target · #coins)` time, `O(target)` memory |

## 3. When to use

| Signal | Use |
|---|---|
| "number of ways", "minimum / maximum over all choices" | DP |
| the brute force recursion repeats the same sub-call | memoise it |
| choices are made left to right and only a little history matters | DP over the position + that history |
| a greedy choice has a counterexample | DP over the choices |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a provably correct greedy exists | DP is slower | greedy (01.09) |
| the state must remember a set of up to 20 items | — | bitmask DP (phase 9, part 2) |
| states form a graph with cycles | no evaluation order | shortest paths (06.01) |
| the number of states is astronomically large | — | meet in the middle (01.12), math |

## 5. Pitfalls

- A state that hides needed history ("sum so far" without "which coins are allowed next" for combinations).
- Wrong loop order: combinations vs permutations come from swapping two loops.
- Forgetting the modulus on every addition, or using `int` for counts.
- "Impossible" states: use `∞` / `−1` sentinels and never add to them.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dp_basics.hpp`](../../../cpp/include/dynamic_programming/dp_basics.hpp) | [`dp_basics_test.cpp`](../../../cpp/tests/dynamic_programming/dp_basics_test.cpp) |
| C# | [`DpBasics.cs`](../../../csharp/src/Algorithms/DynamicProgramming/DpBasics.cs) | [`DpBasicsTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/DpBasicsTests.cs) |
| Java | [`DpBasics.java`](../../../java/src/main/java/algorithms/dp/DpBasics.java) | [`DpBasicsTest.java`](../../../java/src/test/java/algorithms/dp/DpBasicsTest.java) |

Implemented: `count_dice_sums`, `min_coins`, `count_ordered_coin_sums`, `count_coin_combinations` and
`min_digit_removals`. Tests compare the coin functions with an exhaustive search that lists every ordered sequence
and every multiset, and digit removals with a direct table.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 70 · Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) | Easy | the first state |
| [LeetCode 198 · House Robber](https://leetcode.com/problems/house-robber/) | Medium | take or skip |
| [CSES 1633 · Dice Combinations](https://cses.fi/problemset/task/1633) | Dynamic Programming | ordered ways |
| [CSES 1634 · Minimizing Coins](https://cses.fi/problemset/task/1634) | Dynamic Programming | minimum with `∞` |
| [CSES 1635 · Coin Combinations I](https://cses.fi/problemset/task/1635) | Dynamic Programming | sum outer |
| [CSES 1636 · Coin Combinations II](https://cses.fi/problemset/task/1636) | Dynamic Programming | coins outer |
| [CSES 1637 · Removing Digits](https://cses.fi/problemset/task/1637) | Dynamic Programming | transitions from the digits |
| [Codeforces 189A · Cut Ribbon](https://codeforces.com/problemset/problem/189/A) | 1300 | maximum pieces, unreachable states |
| [Codeforces 455A · Boredom](https://codeforces.com/problemset/problem/455/A) | 1500 | state = value, take or skip |
| [CSES 2413 · Counting Towers](https://cses.fi/problemset/task/2413) | Dynamic Programming | state = shape of the top row |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 474D · Flowers](https://codeforces.com/problemset/problem/474/D) | 1700 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | ways, then prefix sums for ranges |
| [LeetCode 1235 · Maximum Profit in Job Scheduling](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md), [01.02](../../01-core-techniques/02-binary-search/README.md) | sort by end, binary search the previous job |

## 8. Exercises

1. For coins `{2, 3, 5}` and `s = 9`, why do "ordered ways" and "combinations" differ (8 vs 3)?
2. Write the state and transition for "number of binary strings of length `n` without two adjacent ones".
3. A top-down solution for `n = 10⁶` crashes. Why, and what do you change?
4. When does storing only the last row of a 2D table work?

<details>
<summary>Answers</summary>

1. Ordered ways count sequences: `2+2+5`, `2+5+2`, `5+2+2`, `3+3+3`, `2+2+2+3` and its three other orders = 8.
   Combinations count multisets: `{2,2,5}`, `{3,3,3}`, `{2,2,2,3}` = 3.
2. State `(i, last bit)`: `a[i][0] = a[i−1][0] + a[i−1][1]`, `a[i][1] = a[i−1][0]`; answer `a[n][0] + a[n][1]`
   (Fibonacci numbers).
3. Recursion depth `10⁶` overflows the stack. Evaluate bottom-up in increasing order (or use an explicit stack).
4. When every transition reads only the previous row (and, scanning in the right direction, the current row).

</details>

## References

- [cp-algorithms · Introduction to Dynamic Programming](https://cp-algorithms.com/dynamic_programming/intro-to-dp.html)
- [USACO Guide · Introduction to DP](https://usaco.guide/gold/intro-dp)
- [CSES · Dynamic Programming section](https://cses.fi/problemset/task/1633)
