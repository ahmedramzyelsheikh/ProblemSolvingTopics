# 13.01 · Winning and losing states

> In a two-player game with perfect information and no chance, every position is either **winning** (the player to
> move can force a win) or **losing** — or, if the game can go on forever, a **draw**. Two rules decide everything: a
> position is winning if **some** move leads to a losing position, and losing if **every** move leads to a winning one.
> Evaluate positions from the end of the game backwards — as a DP on an acyclic game, or by retrograde analysis when
> positions can repeat.

---

## 1. The idea

**Normal play**: the player who cannot move loses. Then

- a position with no moves is **L** (losing for the player to move);
- a position is **W** if at least one move reaches an **L** position (make that move);
- a position is **L** if every move reaches a **W** position.

When the game always ends (the positions form a DAG), these rules define every position, and a DP in reverse
topological order — or memoised recursion — computes them.

![subtraction game](images/subtraction-game.svg)

**Games with cycles.** If positions can repeat, some are neither: with best play the game loops forever (a draw).
**Retrograde analysis** works backwards from the terminal positions with a queue: when a position is found **L**, every
predecessor becomes **W**; when it is found **W**, each predecessor loses one "escape route", and a predecessor whose
escape routes reach zero becomes **L**. Whatever is never decided is a **draw**. Each edge is processed once: `O(V + E)`.

| Tool | Positions | Time |
|---|---|---|
| DP / memoised recursion | acyclic (the game always ends) | `O(V + E)` |
| retrograde analysis | any finite graph, draws allowed | `O(V + E)` |
| pattern spotting (`n mod k`) | huge `n`, small rules | compute small cases, find the period, prove it |

```mermaid
flowchart TD
    A["terminal positions: L"] --> B["queue of decided positions"]
    B --> C{"popped position is L?"}
    C -- yes --> D["every predecessor: W"]
    C -- no --> E["predecessor: one fewer undecided move"]
    E --> F{"no moves left?"}
    F -- yes --> G["predecessor: L"]
    D --> B
    G --> B
    B --> H["never decided: draw"]
```

## 2. Complexity

| Method | Time | Memory |
|---|---|---|
| subtraction game up to `n` with `k` moves | `O(n k)` | `O(n)` |
| game DAG / retrograde analysis | `O(V + E)` | `O(V + E)` |

## 3. When to use

| Signal | Use |
|---|---|
| "both play optimally, who wins?" with a small state space | win/lose DP |
| the state can repeat ("the game may last forever") | retrograde analysis, draws |
| `n` up to `10¹⁸` and simple moves | compute small `n`, find the pattern / period |
| several independent games played together | Grundy numbers (13.03), not plain W/L |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a sum of independent games | W/L of the parts does not determine the sum | Sprague–Grundy (13.03) |
| players score points instead of win/lose | W/L loses the scores | minimax / interval DP (13.05) |
| the last mover **loses** | normal-play rules invert near the end | misère analysis (13.04) |
| chance moves (dice) | no longer deterministic | expected values (09.12) |

## 5. Pitfalls

- Confusing "the position is winning" with "the player who **reached** it wins" — the label is for the player to move.
- Using DFS with memo on a cyclic game: a position on the recursion stack is neither W nor L yet; use retrograde
  analysis.
- Guessing a pattern from too few values; check a few periods with brute force.
- Forgetting that a position with no moves is **lost** under normal play.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`game_states.hpp`](../../../cpp/include/game_theory/game_states.hpp) | [`game_states_test.cpp`](../../../cpp/tests/game_theory/game_states_test.cpp) |
| C# | [`GameStates.cs`](../../../csharp/src/Algorithms/GameTheory/GameStates.cs) | [`GameStatesTests.cs`](../../../csharp/tests/Algorithms.Tests/GameTheory/GameStatesTests.cs) |
| Java | [`GameStates.java`](../../../java/src/main/java/algorithms/gametheory/GameStates.java) | [`GameStatesTest.java`](../../../java/src/test/java/algorithms/gametheory/GameStatesTest.java) |

Implemented: `subtraction_game` and `retrograde_analysis` (win / lose / draw for any game graph). Tests compare the
subtraction game with plain recursion for random move sets, and retrograde analysis with iterating the two rules to a
fixed point on 500 random graphs with cycles.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 292 · Nim Game](https://leetcode.com/problems/nim-game/) | Easy | take 1–3: `n mod 4` |
| [LeetCode 1025 · Divisor Game](https://leetcode.com/problems/divisor-game/) | Easy | DP, then the parity pattern |
| [CSES 1729 · Stick Game](https://cses.fi/problemset/task/1729) | Mathematics | subtraction game for every `n` |
| [LeetCode 1510 · Stone Game IV](https://leetcode.com/problems/stone-game-iv/) | Hard | moves are perfect squares |
| [CSES 2208 · Another Game](https://cses.fi/problemset/task/2208) | Mathematics | find the invariant: some heap odd |
| [Codeforces 1194D · 1-2-K Game](https://codeforces.com/problemset/problem/1194/D) | 1700 | the period changes when `k mod 3 = 0` |
| [LeetCode 913 · Cat and Mouse](https://leetcode.com/problems/cat-and-mouse/) | Hard | retrograde analysis with draws |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 150A · Win or Freeze](https://codeforces.com/problemset/problem/150/A) | 1400 | [03.03](../../03-math/03-factorization-and-divisors/README.md) | L positions are 1, primes, and products of two primes |
| [Codeforces 1363C · Game On Leaves](https://codeforces.com/problemset/problem/1363/C) | 1600 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | leaf at `x` or parity of `n` |
| [LeetCode 464 · Can I Win](https://leetcode.com/problems/can-i-win/) | Medium | [09.08](../../09-dynamic-programming/08-bitmask-dp/README.md) | states = sets of used numbers |
| [LeetCode 1728 · Cat and Mouse II](https://leetcode.com/problems/cat-and-mouse-ii/) | Hard | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | retrograde analysis on grid states |

## 8. Exercises

1. Classify `0 … 12` for the subtraction game `{1, 3, 4}` and check the period 7 of the diagram.
2. In "take 1, 2 or 3", which `n` are losing and what is the winning move from `n = 10`?
3. A position on a cycle of the game graph has a move to a terminal position. What is its value?
4. Why can memoised DFS give wrong answers on cyclic games?

<details>
<summary>Answers</summary>

1. `L W L W W W W | L W L W W W` — the pattern `LWLWWWW` repeats with period 7.
2. Multiples of 4. From 10, take 2 to leave 8.
3. Winning: the terminal position is losing for the opponent.
4. A position still on the recursion stack has no value yet; treating it as winning or losing (or skipping it) bakes a
   guess into every ancestor. Retrograde analysis decides positions only from already-decided ones.

</details>

## References

- [cp-algorithms · Games on arbitrary graphs](https://cp-algorithms.com/game_theory/games_on_graphs.html)
- [USACO Guide · Game Theory](https://usaco.guide/adv/game-theory)
- Berlekamp, E., Conway, J. and Guy, R. · Winning Ways for your Mathematical Plays
