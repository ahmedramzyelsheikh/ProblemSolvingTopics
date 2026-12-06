# 13.02 · Nim

> Nim: several heaps of stones; a move takes any positive number of stones from **one** heap; the player who cannot
> move loses. Bouton's theorem solves it completely: the player to move wins exactly when the **XOR** of the heap sizes
> is non-zero, and a winning move restores XOR zero. Nim matters far beyond itself — by Sprague–Grundy (13.03) every
> impartial game is equivalent to a Nim heap.

---

## 1. The idea

Let `x = h₁ ⊕ h₂ ⊕ … ⊕ h_k`.

- **`x = 0` is losing.** Any move changes exactly one heap, so it changes the XOR: the opponent always receives
  `x ≠ 0`.
- **`x ≠ 0` is winning.** Let `b` be the highest set bit of `x`. Some heap `h_i` has bit `b` set; then `h_i ⊕ x < h_i`
  (bit `b` turns off, higher bits stay), so reducing `h_i` to `h_i ⊕ x` is a legal move and leaves XOR `0`.
- The final position (all heaps empty) has XOR `0` and is losing — consistent with the induction.

![xor](images/xor.svg)

| Variant | Answer |
|---|---|
| Nim | `XOR ≠ 0` wins |
| take at most `k` from a heap | Nim on `h mod (k + 1)` (Grundy values, 13.03) |
| staircase Nim (move stones one step down) | Nim on the stairs at odd distance from the ground |
| take from up to `k` heaps at once (Moore's Nim) | per bit, the column sum mod `k + 1` must be `0` |
| last move loses | misère Nim (13.04) |

**Staircase Nim.** Stones on stair `i` may move to stair `i − 1`; stones on stair 1 are out of play. Only the even
stairs (1-based) matter: moving from an odd stair to an even one can be undone by moving the same stones one step
further, so it never changes the outcome — the game is Nim on the even stairs.

```mermaid
flowchart TD
    A["heaps h₁ … h_k"] --> B["x = XOR of all heaps"]
    B --> C{"x = 0?"}
    C -- yes --> D["losing: every move makes x ≠ 0"]
    C -- no --> E["find h_i with the top bit of x"]
    E --> F["reduce h_i to h_i XOR x: XOR becomes 0"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| winner | `O(k)` |
| winning move | `O(k)` |
| staircase Nim | `O(number of stairs)` |

## 3. When to use

| Signal | Use |
|---|---|
| independent heaps, take any amount from one heap | Nim XOR |
| coins moving down a line or a tree towards a root | staircase Nim on parity of the distance |
| "count winning first moves" | heaps with `h_i ⊕ x < h_i` |
| the game decomposes into independent parts of a **different** game | Grundy numbers, then XOR (13.03) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| moves restricted (only 1–3 stones, only divisors, …) | heap sizes are no longer Grundy values | compute Grundy numbers (13.03) |
| a move changes several heaps | not a sum of independent games | analyse the whole state (13.01) |
| the player who takes the last stone **loses** | XOR alone is wrong near the end | misère Nim (13.04) |

## 5. Pitfalls

- Using `+` or `max` instead of XOR.
- Choosing a heap without the top bit of `x` for the winning move: `h ⊕ x` would be larger than `h`.
- Staircase indexing: whether "the ground" is stair 0 or stair 1 changes which parity counts.
- `int` heaps with values up to `10¹⁸`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`nim.hpp`](../../../cpp/include/game_theory/nim.hpp) | [`nim_test.cpp`](../../../cpp/tests/game_theory/nim_test.cpp) |
| C# | [`Nim.cs`](../../../csharp/src/Algorithms/GameTheory/Nim.cs) | [`NimTests.cs`](../../../csharp/tests/Algorithms.Tests/GameTheory/NimTests.cs) |
| Java | [`Nim.java`](../../../java/src/main/java/algorithms/gametheory/Nim.java) | [`NimTest.java`](../../../java/src/test/java/algorithms/gametheory/NimTest.java) |

Implemented: `nim_sum`, `nim_first_player_wins`, `nim_winning_move` and `staircase_nim_first_player_wins`. Tests
compare with an exhaustive search over all positions with up to 4 small heaps, check that every winning move leads to a
losing position, and compare staircase Nim with a full search of its moves.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1730 · Nim Game I](https://cses.fi/problemset/task/1730) | Mathematics | XOR of the heaps |
| [CSES 1099 · Stair Game](https://cses.fi/problemset/task/1099) | Mathematics | staircase Nim |
| [Codeforces 1965A · Everything Nim](https://codeforces.com/problemset/problem/1965/A) | 1400 | not XOR: distinct sizes and who meets the first gap |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 812E · Sagheer and Apple Tree](https://codeforces.com/problemset/problem/812/E) | 2300 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | staircase Nim on depth parity, count swaps with a hash map |
| [Codeforces 15C · Industrial Nim](https://codeforces.com/problemset/problem/15/C) | 2000 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | XOR of a range of consecutive integers in `O(1)` |
| [Codeforces 662A · Gambling Nim](https://codeforces.com/problemset/problem/662/A) | 2400 | [03.17](../../03-math/17-gaussian-elimination-and-xor-basis/README.md) | probability that a random choice has XOR 0, via a XOR basis |

## 8. Exercises

1. Heaps `1, 2, 3`: who wins? Heaps `3, 4, 5`: give every winning move.
2. Why does every move from a position with XOR `0` produce a non-zero XOR?
3. Heaps `7, 7`: show the second player wins and describe the strategy without XOR.
4. In "take 1 to 3 stones from one heap", heaps `5, 6`: who wins?

<details>
<summary>Answers</summary>

1. `1 ⊕ 2 ⊕ 3 = 0`: the second player. For `3, 4, 5` (`x = 2`) only heap `3` has bit `2` set: `3 → 1`.
2. A move changes one heap `h` to `h' ≠ h`; the XOR changes by `h ⊕ h' ≠ 0`.
3. Mirror: whatever the first player takes from one heap, take the same from the other; the heaps stay equal and the
   second player makes the last move.
4. Grundy values `5 mod 4 = 1`, `6 mod 4 = 2`, XOR `3 ≠ 0`: the first player wins (13.03 explains why `mod 4`).

</details>

## References

- [cp-algorithms · Sprague-Grundy theorem. Nim](https://cp-algorithms.com/game_theory/sprague-grundy-nim.html)
- [USACO Guide · Game Theory](https://usaco.guide/adv/game-theory)
- Bouton, C. L. · Nim, a game with a complete mathematical theory (1901)
