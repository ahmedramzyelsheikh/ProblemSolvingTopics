# 09.12 · Probability and expected value DP

> Two DPs in one disguise. **Forward**: push probability mass from a state to its successors
> (`p[next] += p[state] · P(move)`) to get a distribution. **Backward**: the expected remaining cost of a state is
> the cost of one step plus the average of its successors' expectations (`E[s] = 1 + Σ P(t) E[t]`), filled from the
> end. Linearity of expectation turns many "expected number of …" questions into sums of probabilities.

---

## 1. The idea

**Forward (distribution).**

```
p[0][0] = 1
for round: for state s: for outcome o: p[round + 1][s + o] += p[round][s] · P(o)
```

![dice](images/dice.svg)

**Backward (expectation).** "Roll a die until the total reaches `n`; expected rolls?"

```
E[s] = 0 for s ≥ n
E[s] = 1 + (1/k) Σ_{d=1..k} E[s + d]       for s = n − 1 down to 0     (keep a sliding window sum)
```

Backward is natural for "expected time until …": the future of a state does not depend on how we got there.

**Linearity of expectation.** `E[X + Y] = E[X] + E[Y]` even for dependent variables. Expected number of fixed
points of a permutation = `n · 1/n = 1`; expected maximum of `n` draws from `1..k` =
`Σ_x x · (P(max ≤ x) − P(max ≤ x − 1))` with `P(max ≤ x) = (x/k)ⁿ`.

**Modular answers.** "Print `P · Q⁻¹ mod p`": run the same DP over the field `ℤ_p`, dividing by multiplying with
inverses (03.04).

```mermaid
flowchart TD
    A["random process"] --> B{"asked for a distribution or an expectation?"}
    B -- distribution --> C["forward: push probability"]
    B -- expectation --> D{"sum of indicator events?"}
    D -- yes --> E["linearity: add probabilities"]
    D -- no --> F["backward: E[s] = cost + Σ P(t) E[t]"]
    F --> G{"cycles between states?"}
    G -- yes --> H["solve equations (03.17) or algebra on one unknown"]
```

## 2. Complexity

| DP | Time | Memory |
|---|---|---|
| dice distribution, `n` dice | `O(n · 6n · 6)` | `O(6n)` |
| expected rolls to reach `n` with `k` faces | `O(n)` (sliding window) | `O(n + k)` |
| expected maximum | `O(k log n)` (powers) | `O(1)` |

## 3. When to use

| Signal | Use |
|---|---|
| "probability that the sum / position is …" after `t` steps | forward DP |
| "expected number of steps until …" | backward DP |
| "expected number of pairs / items with property P" | linearity + per-item probability |
| answer "modulo 998244353" for a probability | the same DP with modular inverses |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| states form cycles (a random walk can return) | no evaluation order | linear equations (03.17) |
| huge `t` with a small state space | `t` layers too many | matrix exponentiation (03.16) |
| a closed form exists (geometric, coupon collector) | DP is overkill | the formula |

## 5. Pitfalls

- Mixing forward and backward: forward states hold probabilities, backward states hold expectations.
- Floating point: many tiny products underflow; sum in a stable order, print with enough digits.
- `E[max] ≠ max(E)`; `E[X²] ≠ E[X]²` (squares need `E[X²]` tracked separately).
- Rounding the CSES-style output: half-even rules matter for `6` decimals.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`probability_dp.hpp`](../../../cpp/include/dynamic_programming/probability_dp.hpp) | [`probability_dp_test.cpp`](../../../cpp/tests/dynamic_programming/probability_dp_test.cpp) |
| C# | [`ProbabilityDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/ProbabilityDp.cs) | [`ProbabilityDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/ProbabilityDpTests.cs) |
| Java | [`ProbabilityDp.java`](../../../java/src/main/java/algorithms/dp/ProbabilityDp.java) | [`ProbabilityDpTest.java`](../../../java/src/test/java/algorithms/dp/ProbabilityDpTest.java) |

Implemented: `dice_probability` (forward), `expected_maximum` (linearity) and `expected_rolls_to_reach` (backward
with a sliding sum). Tests compare with enumerating every outcome sequence of small games.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1725 · Dice Probability](https://cses.fi/problemset/task/1725) | Mathematics | forward distribution |
| [LeetCode 688 · Knight Probability in Chessboard](https://leetcode.com/problems/knight-probability-in-chessboard/) | Medium | forward over positions |
| [CSES 1727 · Candy Lottery](https://cses.fi/problemset/task/1727) | Mathematics | expected maximum |
| [CSES 1728 · Inversion Probability](https://cses.fi/problemset/task/1728) | Mathematics | linearity over pairs |
| [CSES 1726 · Moving Robots](https://cses.fi/problemset/task/1726) | Mathematics | per-robot distributions, linearity |
| [Codeforces 518D · Ilya and Escalator](https://codeforces.com/problemset/problem/518/D) | 1700 | forward over (time, people) |
| [Codeforces 235B · Let's Play Osu!](https://codeforces.com/problemset/problem/235/B) | 2000 | expected square via expected run length |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 837 · New 21 Game](https://leetcode.com/problems/new-21-game/) | Medium | [01.05](../../01-core-techniques/05-sliding-window/README.md) | sliding window of probabilities |
| [Codeforces 280C · Game on Tree](https://codeforces.com/problemset/problem/280/C) | 2200 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | linearity: `Σ 1 / depth` |
| [Codeforces 1265E · Beautiful Mirrors](https://codeforces.com/problemset/problem/1265/E) | 2100 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | expectation modulo a prime |
| [Codeforces 16E · Fish](https://codeforces.com/problemset/problem/16/E) | 1900 | [09.08](../08-bitmask-dp/README.md) | probability over subsets of survivors |

## 8. Exercises

1. Two dice: what is `P(sum ≥ 10)`?
2. A die with 2 faces (1 and 2); expected rolls until the total reaches 3?
3. Expected number of fixed points of a random permutation of `n`?
4. Why is the expected rolls DP filled backwards?

<details>
<summary>Answers</summary>

1. Counts for 10, 11, 12 are `3, 2, 1`: `6 / 36 = 1/6`.
2. `E[2] = 1`, `E[1] = 1 + (E[2] + E[3]) / 2 = 1.5`, `E[0] = 1 + (E[1] + E[2]) / 2 = 2.25`.
3. 1: each element is fixed with probability `1/n`, and there are `n` elements.
4. `E[s]` depends on `E[s + d]` for larger totals; those are known once we start from the absorbing states and move
   down.

</details>

## References

- [Wikipedia · Expected value (linearity)](https://en.wikipedia.org/wiki/Expected_value)
- [Codeforces · Sums and Expected Value — part 1](https://codeforces.com/blog/entry/62690)
- [OI Wiki · Probability DP (概率 DP)](https://oi-wiki.org/dp/probability/)
