# 13.03 · Sprague–Grundy theorem

> Every position of an impartial game (both players have the same moves, normal play) behaves exactly like a Nim heap
> of some size — its **Grundy number**, the `mex` (minimum excluded value) of the Grundy numbers of the positions it
> moves to. A position is losing exactly when its Grundy number is 0, and a game made of independent parts is won
> exactly when the **XOR** of the parts' Grundy numbers is non-zero. That turns "several games at once" into Nim.

---

## 1. The idea

**Grundy number.** `g(p) = mex { g(q) : p → q is a move }`, where `mex(S)` is the smallest non-negative integer not in
`S`. Positions with no moves have `g = 0`.

**Why it is a Nim heap.** From `p` you can reach every value `0, 1, …, g(p) − 1` (by the definition of `mex`) — like
taking stones from a heap of size `g(p)`. You may also reach larger values, but the opponent can always move back down
to `g(p)`, so they do not help. Hence `g(p) = 0` exactly at the losing positions (13.01).

**Sum of games.** Playing several independent games, a move is made in exactly one of them. By the same argument as
Bouton's theorem (13.02), `g(G₁ + G₂ + … ) = g(G₁) ⊕ g(G₂) ⊕ …`.

![mex](images/mex.svg)

| Game | Grundy values |
|---|---|
| Nim heap of size `n` | `n` |
| take `1 … k` from a heap | `n mod (k + 1)` |
| subtraction game with move set `S` | `mex` table, eventually periodic |
| split a heap into two unequal heaps (Grundy's game) | `mex` over `g(a) ⊕ g(n − a)`; non-zero for every `n > 1222` |
| a position that splits into independent sub-games | XOR of their values, inside the `mex` |

```mermaid
flowchart TD
    A["position p"] --> B["moves p → q₁, q₂, …"]
    B --> C["g(p) = mex { g(q₁), g(q₂), … }"]
    C --> D{"independent components?"}
    D -- yes --> E["g = g(part₁) ⊕ g(part₂) ⊕ …"]
    D -- no --> F["g(p) alone"]
    E --> G{"g ≠ 0?"}
    F --> G
    G -- yes --> H["first player wins: move to a position with g = 0"]
    G -- no --> I["second player wins"]
```

## 2. Complexity

| Computation | Time |
|---|---|
| Grundy table of a subtraction game to `n` with `k` moves | `O(n k)` |
| Grundy numbers of a game DAG | `O(V + E)` (plus `mex` per vertex) |
| splitting games to `n` | `O(n²)` |
| a sum of `m` games | `O(m)` XOR |

## 3. When to use

| Signal | Use |
|---|---|
| the position is several **independent** games played together | Grundy of each, XOR |
| a move splits the game into independent parts | Grundy = `mex` over XORs of parts |
| Nim with restricted moves | Grundy table, find the period |
| huge parameters | compute small Grundy values, spot the pattern, prove it |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| partizan games (players have different moves, e.g. chess pieces of a colour) | Grundy numbers need impartial games | minimax (13.05), combinatorial game theory |
| the last mover loses | normal-play theorem does not hold | misère analysis (13.04) |
| games that can cycle | `mex` needs a well-founded order | retrograde analysis (13.01) |
| scores instead of win/lose | no Grundy notion | minimax / DP |

## 5. Pitfalls

- Using `min` or `max` instead of `mex`.
- Adding Grundy numbers instead of XOR-ing them.
- Forgetting that splitting a heap creates a **sum**: the option's value is `g(a) ⊕ g(b)`, not two options.
- Allocating the `mex` buffer smaller than the number of options + 1.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sprague_grundy.hpp`](../../../cpp/include/game_theory/sprague_grundy.hpp) | [`sprague_grundy_test.cpp`](../../../cpp/tests/game_theory/sprague_grundy_test.cpp) |
| C# | [`SpragueGrundy.cs`](../../../csharp/src/Algorithms/GameTheory/SpragueGrundy.cs) | [`SpragueGrundyTests.cs`](../../../csharp/tests/Algorithms.Tests/GameTheory/SpragueGrundyTests.cs) |
| Java | [`SpragueGrundy.java`](../../../java/src/main/java/algorithms/gametheory/SpragueGrundy.java) | [`SpragueGrundyTest.java`](../../../java/src/test/java/algorithms/gametheory/SpragueGrundyTest.java) |

Implemented: `mex`, `grundy_subtraction`, `grundy_of_dag`, `grundy_split_game` and `sum_first_player_wins`. Tests check
that `g = 0` matches the losing positions of 13.01, that sums of two subtraction games and of two Grundy's-game heaps
are decided by XOR exactly as an exhaustive search over the combined game decides them, and the `mex` rule on random
DAGs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1098 · Nim Game II](https://cses.fi/problemset/task/1098) | Mathematics | take 1–3: Grundy `h mod 4`, then XOR |
| [CSES 2207 · Grundy's Game](https://cses.fi/problemset/task/2207) | Mathematics | `mex` over splits; every `n > 1222` wins |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 850C · Arpa and a game with Mojtaba](https://codeforces.com/problemset/problem/850/C) | 2200 | [03.03](../../03-math/03-factorization-and-divisors/README.md), [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | one game per prime, state = bitmask of exponents, memoised `mex` |
| [Codeforces 2004E · Not a Nim Problem](https://codeforces.com/problemset/problem/2004/E) | 2100 | [03.02](../../03-math/02-primes-and-sieves/README.md) | Grundy values by smallest prime factor, found from a table |
| [Codeforces 1823E · Removing Graph](https://codeforces.com/problemset/problem/1823/E) | 2500 | [05.03](../../05-graph-traversal/03-depth-first-search-and-components/README.md) | every component is a cycle; Grundy values of cycles by length |

## 8. Exercises

1. Compute the Grundy numbers of the game "take 1, 2 or 3" for `n = 0 … 9`.
2. Three heaps of the `{1, 3, 4}` game with sizes `3, 5, 9`: who wins, and what is a winning move?
3. Why can the player always undo a move to a position with a **larger** Grundy number?
4. A move splits a heap of size `n ≥ 2` into two heaps (possibly equal). What is `g(2)` and `g(3)`?

<details>
<summary>Answers</summary>

1. `0 1 2 3 0 1 2 3 0 1` — `n mod 4`.
2. `g = 1 ⊕ 3 ⊕ 0 = 2`: the first player wins. Make the XOR 0: change the heap of size 5 (`g = 3`) to a position with
   `g = 1`, e.g. remove 4 to leave 1 (`g(1) = 1`), giving `1 ⊕ 1 ⊕ 0 = 0`.
3. If `g(q) > g(p)`, then `q` has a move to a position with value `g(p)` (by the definition of `mex` at `q`), so the
   opponent can always restore it — larger options are useless.
4. `g(1) = 0`; from 2 the only move is `1 + 1` with value `0 ⊕ 0 = 0`, so `g(2) = mex{0} = 1`; from 3, `1 + 2` gives
   `0 ⊕ 1 = 1`, so `g(3) = mex{1} = 0`.

</details>

## References

- [cp-algorithms · Sprague-Grundy theorem. Nim](https://cp-algorithms.com/game_theory/sprague-grundy-nim.html)
- [USACO Guide · Game Theory](https://usaco.guide/adv/game-theory)
- [Wikipedia · Sprague–Grundy theorem](https://en.wikipedia.org/wiki/Sprague%E2%80%93Grundy_theorem)
