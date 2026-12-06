# 13.05 · Minimax and alpha-beta pruning

> When a game ends with a **score** rather than just a winner — or when the two players have different moves — each
> position has a value: what the first player gets if both play optimally. **Minimax** computes it: the maximiser takes
> the best child, the minimiser the worst. **Alpha-beta pruning** skips subtrees that cannot change that value, often
> cutting the search from `bᵈ` to roughly `b^(d/2)` nodes without changing the answer. In contests, minimax mostly
> appears as a DP over positions — typically intervals.

---

## 1. The idea

**Minimax.** Leaves have values (from the maximiser's point of view). A MAX node takes the maximum of its children, a
MIN node the minimum. For zero-sum games where both players maximise their own score, a single function suffices:
`value(p) = max over moves (gain − value(next))` — the **negamax** form, the one used in interval DPs.

**Alpha-beta.** Carry a window `[α, β]`: `α` is what MAX is already guaranteed elsewhere, `β` what MIN is already
guaranteed. At a MAX node, once a child pushes `α ≥ β`, MIN will never let play reach this node — stop. Symmetrically at
MIN nodes. The returned value at the root is exactly the minimax value.

![alpha-beta](images/alpha-beta.svg)

| Technique | Effect |
|---|---|
| move ordering (best moves first) | more cut-offs; perfect ordering ≈ `b^(d/2)` leaves |
| memoisation / transposition table | positions reached by different move orders are solved once |
| depth limit + heuristic evaluation | for games too large to search to the end |
| interval DP over "take from an end" games | the minimax over all play sequences in `O(n²)` |

```mermaid
flowchart TD
    A["node, window [α, β]"] --> B{"leaf?"}
    B -- yes --> C["return its value"]
    B -- no --> D["for each child: v = search(child, α, β)"]
    D --> E["MAX: α = max(α, v)   MIN: β = min(β, v)"]
    E --> F{"α ≥ β?"}
    F -- yes --> G["cut: skip the remaining children"]
    F -- no --> D
```

## 2. Complexity

| Search | Nodes visited (branching `b`, depth `d`) |
|---|---|
| minimax | `bᵈ` |
| alpha-beta, worst ordering | `bᵈ` |
| alpha-beta, best ordering | about `b^⌈d/2⌉ + b^⌊d/2⌋` |
| memoised minimax over positions | number of distinct positions × moves |

## 3. When to use

| Signal | Use |
|---|---|
| "both play optimally to maximise their own score" | minimax / negamax DP |
| take from the ends of an array, split piles, pick numbers | interval or prefix DP with negamax |
| small game trees with exact values (tic-tac-toe, small boards) | full search with alpha-beta |
| partizan games (different moves for each player) | minimax, not Grundy numbers |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| independent sub-games, impartial, win/lose | the tree is exponential | Sprague–Grundy (13.03) |
| the state space is small but the tree huge (repeated positions) | alpha-beta revisits positions | memoise (DP over states) |
| positions can repeat forever | plain recursion does not terminate | retrograde analysis (13.01) |
| chance nodes (dice) | minimax ignores probabilities | expectiminimax / expected value DP (09.12) |

## 5. Pitfalls

- Mixing points of view: in negamax every value is "for the player to move"; in minimax every value is for MAX.
- Using alpha-beta with memoisation naively: a value cut by the window is only a **bound**, not the exact value.
- Forgetting that the game may end before the board is full (a win), or that leaves must be checked first.
- Greedy "take the larger end" is wrong: `[1, 5, 233, 7]` needs the 1 first.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`minimax.hpp`](../../../cpp/include/game_theory/minimax.hpp) | [`minimax_test.cpp`](../../../cpp/tests/game_theory/minimax_test.cpp) |
| C# | [`Minimax.cs`](../../../csharp/src/Algorithms/GameTheory/Minimax.cs) | [`MinimaxTests.cs`](../../../csharp/tests/Algorithms.Tests/GameTheory/MinimaxTests.cs) |
| Java | [`Minimax.java`](../../../java/src/main/java/algorithms/gametheory/Minimax.java) | [`MinimaxTest.java`](../../../java/src/test/java/algorithms/gametheory/MinimaxTest.java) |

Implemented: `minimax` and `alpha_beta` on explicit game trees (with node counts), `tic_tac_toe_value` (alpha-beta)
and `end_game_difference` (the take-from-either-end game as an `O(n²)` negamax DP). Tests check that alpha-beta returns
the minimax value on 300 random trees while visiting no more nodes (and fewer in total), compare tic-tac-toe with plain
minimax on random positions, and the end game with exhaustive recursion.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 486 · Predict the Winner](https://leetcode.com/problems/predict-the-winner/) | Medium | negamax over the two ends |
| [LeetCode 877 · Stone Game](https://leetcode.com/problems/stone-game/) | Medium | the same — and why the first player always wins |
| [LeetCode 1140 · Stone Game II](https://leetcode.com/problems/stone-game-ii/) | Medium | state (index, M), suffix sums |
| [LeetCode 1406 · Stone Game III](https://leetcode.com/problems/stone-game-iii/) | Hard | take 1–3 from the front, negamax |
| [LeetCode 375 · Guess Number Higher or Lower II](https://leetcode.com/problems/guess-number-higher-or-lower-ii/) | Medium | you minimise, the adversary maximises |
| [Codeforces 3C · Tic-tac-toe](https://codeforces.com/problemset/problem/3/C) | 1800 | evaluate a position: legal? won? whose turn? |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1563 · Stone Game V](https://leetcode.com/problems/stone-game-v/) | Hard | [09.06](../../09-dynamic-programming/06-interval-dp/README.md), [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | the opponent throws away the larger half |
| [Codeforces 1728D · Letter Picking](https://codeforces.com/problemset/problem/1728/D) | 1800 | [09.06](../../09-dynamic-programming/06-interval-dp/README.md) | interval minimax with string comparisons |

## 8. Exercises

1. Compute the minimax value of the diagram's tree without pruning. Which leaves does alpha-beta never look at?
2. For `[1, 5, 2]`, what is the best first move and the final score difference?
3. Why can alpha-beta not change the value at the root?
4. Why does storing alpha-beta results in a memo table require storing whether a value is exact or a bound?

<details>
<summary>Answers</summary>

1. `D = 5`, `E = 9`, `B = 5`, `F = 2`, `G = 0`, `C = 0`, root `5`. Alpha-beta skips leaf `9` (under `E`) and the whole
   subtree `G` with leaves `0, −1`.
2. Every first move loses: taking 1 gives `1 − 3 = −2`, taking 2 gives `2 − 4 = −2`; the difference is `−2`.
3. A cut happens only when the current node's value is already outside `[α, β]`: the player above has a better
   alternative, so this node's exact value cannot become the minimax choice.
4. After a cut the returned value is only a bound (`≥` at MAX, `≤` at MIN) for that window; reusing it as exact under a
   different window can give wrong answers.

</details>

## References

- [Wikipedia · Minimax](https://en.wikipedia.org/wiki/Minimax)
- [Wikipedia · Alpha–beta pruning](https://en.wikipedia.org/wiki/Alpha%E2%80%93beta_pruning)
- Knuth, D. E. and Moore, R. W. · An analysis of alpha-beta pruning (1975)
