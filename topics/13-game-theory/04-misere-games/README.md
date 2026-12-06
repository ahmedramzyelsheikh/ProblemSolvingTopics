# 13.04 · Misère games

> In a **misère** game the player who makes the last move **loses**. The win/lose rules of 13.01 still work position by
> position — only the terminal positions flip, from losing to winning. But the Sprague–Grundy theorem does not carry
> over: sums of misère games are not decided by XOR in general. Misère Nim is the famous exception with a one-line
> answer: play normal Nim until the end is near, then fix the parity of the single stones.

---

## 1. The idea

**Position by position.** A position with no moves is now a **win** for the player to move (the opponent made the last
move). Everything else is unchanged: W if some move reaches L, L if all moves reach W. Retrograde analysis (13.01)
works with the terminal rule flipped, including draws in cyclic games.

**Misère Nim.**

- If **every heap has at most one stone**, the moves are forced: whoever faces an odd number of 1-heaps takes the last
  stone. The player to move wins exactly when the number of 1-heaps is **even**.
- Otherwise the player to move wins exactly when the **XOR is non-zero**, as in normal Nim. The winning strategy plays
  normal Nim until the move that would leave only heaps of size ≤ 1; then it leaves an **odd** number of 1-heaps instead
  of an even one.

![misere nim](images/misere-nim.svg)

| Situation | Misère answer |
|---|---|
| Nim, some heap ≥ 2 | XOR ≠ 0 wins (same as normal) |
| Nim, all heaps ≤ 1 | even number of 1-heaps wins (opposite of normal) |
| any single game | flip the terminal rule, then backward induction |
| sums of general misère games | no XOR rule; analyse the combined game (or use misère quotients) |

```mermaid
flowchart TD
    A["misère Nim position"] --> B{"some heap ≥ 2?"}
    B -- yes --> C["XOR ≠ 0 → win: play normal Nim moves"]
    C --> D["…until the move that leaves only 0/1 heaps: leave an odd number of 1-heaps"]
    B -- no --> E{"number of 1-heaps even?"}
    E -- yes --> F["win"]
    E -- no --> G["lose"]
```

## 2. Complexity

| Computation | Time |
|---|---|
| misère Nim | `O(k)` |
| misère subtraction game to `n` | `O(n · |moves|)` |
| misère retrograde analysis | `O(V + E)` |

## 3. When to use

| Signal | Use |
|---|---|
| "the player who takes the last … **loses**" | misère analysis |
| misère with Nim heaps | the Nim rule above |
| misère with any small single game | backward induction with terminal = win |
| misère sums of non-Nim games | search the combined state, or prove a parity argument |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the last mover **wins** | that is normal play | 13.01–13.03 |
| a sum of independent general misère games | XOR of Grundy values is wrong | combined state search for small cases, then look for a pattern |
| scores instead of win/lose | no notion of "last move" | minimax (13.05) |

## 5. Pitfalls

- Applying XOR to misère Nim when all heaps are 1 (or 0): the answer flips.
- Forgetting that an empty game (no stones at all) is a **win** for the player to move under misère play.
- Using Grundy numbers to combine misère games.
- In "take 1–3 stones" misère games, the losing positions are `n ≡ 1 (mod 4)`, not `0` — recompute small cases.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`misere.hpp`](../../../cpp/include/game_theory/misere.hpp) | [`misere_test.cpp`](../../../cpp/tests/game_theory/misere_test.cpp) |
| C# | [`Misere.cs`](../../../csharp/src/Algorithms/GameTheory/Misere.cs) | [`MisereTests.cs`](../../../csharp/tests/Algorithms.Tests/GameTheory/MisereTests.cs) |
| Java | [`Misere.java`](../../../java/src/main/java/algorithms/gametheory/Misere.java) | [`MisereTest.java`](../../../java/src/test/java/algorithms/gametheory/MisereTest.java) |

Implemented: `misere_nim_first_player_wins`, `misere_subtraction_game` and `misere_retrograde_analysis`. Tests compare
misère Nim with an exhaustive search over up to 4 heaps, the subtraction game with plain recursion, and retrograde
analysis with the fixed-point definition on random cyclic graphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

Misère problems are rare on the four judges whose problem lists this repo verifies (CSES, Codeforces, LeetCode,
Library Checker), and they are usually presented as normal-play problems with a twist in the statement. Practise by
re-solving the problems of [13.01](../01-winning-and-losing-states/README.md) and
[13.02](../02-nim/README.md) under misère rules — compute small cases with `misere_subtraction_game` or the misère
retrograde analysis and compare with the normal-play answers — and work through the exercises below.

## 8. Exercises

1. Misère "take 1, 2 or 3": which `n` are losing?
2. Misère Nim with heaps `1, 1, 2`: who wins, and what is the winning move?
3. Why does misère Nim agree with normal Nim whenever some heap has at least 2 stones?
4. Why does the XOR rule for sums fail in misère play? Give two games whose misère sum it misjudges.

<details>
<summary>Answers</summary>

1. `n ≡ 1 (mod 4)`. From 1 the only move takes the last stone and loses; from 2, 3 or 4 you can leave 1; from 5
   every move leaves 2, 3 or 4, which are wins for the opponent.
2. Some heap ≥ 2, XOR `1 ⊕ 1 ⊕ 2 = 2 ≠ 0`: the first player wins. Normal Nim would reduce the 2-heap to 0, leaving two
   1-heaps (even) — but that is the end phase, so leave an odd number instead: reduce the 2-heap to **1**, leaving three
   1-heaps.
3. With a heap ≥ 2 the winning side can always postpone the end phase until it is its turn to fix the parity; the XOR
   strategy keeps it on the winning side until then, and the one-move deviation at the end only changes the parity of
   the 1-heaps.
4. Take two games, each a single heap of size 1. Alone, each is a loss for the player to move (they must take the last
   stone). If misère games combined like Nim heaps, with "losing" playing the role of value 0, the sum would be losing
   too (`0 ⊕ 0 = 0`). But heaps `1, 1` are a misère **win**: take one stone, and the opponent must take the last.

</details>

## References

- [Wikipedia · Misère](https://en.wikipedia.org/wiki/Mis%C3%A8re)
- [Wikipedia · Nim (Misère game)](https://en.wikipedia.org/wiki/Nim)
- Conway, J. H. · On Numbers and Games, chapter 12
