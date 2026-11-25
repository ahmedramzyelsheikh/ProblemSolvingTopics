# 03.15 · Probability and expected value

> Contest probability is mostly **counting** (favourable / total) and **linearity of expectation**. The second is the
> real superpower: the expected value of a sum is the sum of expected values, even when the parts depend on each
> other. Answers are printed either as a floating-point number or as a fraction `P · Q⁻¹ mod p`.

---

## 1. The tools

| Tool | Statement | Typical use |
|---|---|---|
| uniform counting | `P(A) = |A| / |Ω|` when all outcomes are equally likely | dice, random permutations, random subsets |
| complement | `P(A) = 1 − P(not A)` | "at least one" |
| **linearity** | `E[X + Y] = E[X] + E[Y]`, always | split a count into indicator variables |
| indicators | `E[1_A] = P(A)` | `E[number of …] = Σ P(each one happens)` |
| independence | `P(A ∩ B) = P(A) · P(B)`, `E[XY] = E[X]E[Y]` only if independent | products of independent events |
| tail sum | `E[X] = Σ_{m ≥ 1} P(X ≥ m)` for `X ≥ 0` integer | maxima, waiting times |
| geometric waiting | success probability `q` per try → `E[tries] = 1 / q` | coupon collector, retries |
| conditional / Bayes | `P(A | B) = P(A ∩ B) / P(B)` | updates after an observation |

**The maximum trick.** `P(max ≤ m)` is easy (every die `≤ m`), so `P(max = m) = P(max ≤ m) − P(max ≤ m − 1)` and
`E[max] = Σ m · P(max = m)`.

![dice](images/expected-maximum-two-dice.svg)

**Indicator examples.**

- Expected fixed points of a random permutation: `n` indicators, each with probability `1/n`, so `E = 1`.
- Expected inversions: each of the `C(n, 2)` pairs is inverted with probability `1/2`, so `E = n(n − 1)/4`.
- Coupon collector: with `i` coupons collected the next new one takes `n / (n − i)` tries on average, so
  `E = n · (1 + 1/2 + … + 1/n) = n · Hₙ`.

```mermaid
flowchart TD
    A["expected value of a count"] --> B{"can it be written as a sum of indicators?"}
    B -- yes --> C["E = Σ P(indicator) — dependence does not matter"]
    B -- no --> D{"is P(X ≤ m) or P(X ≥ m) easy?"}
    D -- yes --> E["difference of cumulative probabilities / tail sum"]
    D -- no --> F["states and transitions: DP or a linear system (03.17)"]
    C --> G{"output format"}
    E --> G
    G -- "real number" --> H["double, print with enough digits"]
    G -- "P · Q⁻¹ mod p" --> I["keep fractions modulo p (03.04)"]
```

## 2. Answers modulo a prime

When the answer is a rational `P / Q` and the statement asks for `P · Q⁻¹ mod p`, carry every probability as a residue:
`1/6` becomes `inv(6)`, sums and products stay modular, and the final residue is the answer. The fraction never has
to be reduced, because `(aP) · (aQ)⁻¹ ≡ P · Q⁻¹`.

## 3. Complexity

| Computation | Cost |
|---|---|
| expected maximum of `k` dice with `f` faces | `O(f log k)` with fast powers |
| coupon collector modulo `p` | `O(n)` inverses (or `O(n)` with the inverse table) |
| a sum over `n` indicators | `O(n)` or a closed form |

## 4. When to use

| Signal | Use |
|---|---|
| "expected number of …" | indicators + linearity |
| "expected maximum / minimum" | cumulative probabilities |
| "expected number of steps until …" with a constant success chance | `1 / q` per stage, add the stages |
| "print the answer as `P · Q⁻¹` modulo 998244353" | modular fractions |
| small finite sample space | enumerate it and verify your formula |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the process depends on its history (states) | no closed form | DP over states (Phase 5), or a linear system (03.17) for cycles |
| products of dependent variables | `E[XY] ≠ E[X]E[Y]` | expand into pairs of indicators: `E[X²] = Σᵢ Σⱼ P(Aᵢ ∩ Aⱼ)` |
| `E[f(X)]` for non-linear `f` | `E[f(X)] ≠ f(E[X])` | compute the distribution of `X` first |
| very small probabilities in floating point | underflow / cancellation | logarithms, or exact modular arithmetic |

## 6. Pitfalls

- Linearity needs no independence, but products do.
- `E[1/X] ≠ 1/E[X]` and `E[max] ≠ max of E`.
- Printing doubles with too few digits; use `setprecision(10)` or more.
- Negative numerators modulo `p`: normalise with `((x % p) + p) % p` before multiplying.
- Uniformity assumptions: "pick a random pair" may mean ordered or unordered pairs.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`probability.hpp`](../../../cpp/include/math/probability.hpp) | [`probability_test.cpp`](../../../cpp/tests/math/probability_test.cpp) |
| C# | [`Probability.cs`](../../../csharp/src/Algorithms/Mathematics/Probability.cs) | [`ProbabilityTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/ProbabilityTests.cs) |
| Java | [`Probability.java`](../../../java/src/main/java/algorithms/mathematics/Probability.java) | [`ProbabilityTest.java`](../../../java/src/test/java/algorithms/mathematics/ProbabilityTest.java) |

Implemented: `fraction_mod`, `coupon_collector_expected` (double) and `coupon_collector_mod`,
`expected_maximum_of_dice`, `expected_inversions`. Tests enumerate every outcome of up to 4 dice with up to 6 faces and
every permutation of up to 7 elements.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1227 · Airplane Seat Assignment Probability](https://leetcode.com/problems/airplane-seat-assignment-probability/) | Medium | symmetry argument: `1/2` for `n ≥ 2` |
| [CSES 1727 · Candy Lottery](https://cses.fi/problemset/task/1727) | Mathematics | expected maximum via `P(max ≤ m)` |
| [Codeforces 453A · Little Pony and Expected Maximum](https://codeforces.com/problemset/problem/453/A) | 1600 | the same with large `n` and doubles |
| [CSES 1728 · Inversion Probability](https://cses.fi/problemset/task/1728) | Mathematics | indicators over pairs with different ranges |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1265E · Beautiful Mirrors](https://codeforces.com/problemset/problem/1265/E) | 2100 | [03.04](../04-binary-exponentiation-and-modular-inverse/README.md) | expected days as a modular fraction |
| [Codeforces 1278F · Cards](https://codeforces.com/problemset/problem/1278/F) | 2600 | [03.04](../04-binary-exponentiation-and-modular-inverse/README.md), [03.12](../12-binomial-coefficients-and-lucas/README.md), [03.13](../13-catalan-and-stirling-numbers/README.md) | `E[xᵏ]` via Stirling numbers and falling factorials |

## 9. Exercises

1. What is the expected number of rolls of a fair die until the first 6?
2. What is the expected number of fixed points of a uniformly random permutation of `n` elements?
3. What is the expected maximum of three fair dice?
4. What is `1/3` modulo `10⁹ + 7`?
5. How many draws, on average, collect all 3 coupons when each draw is uniform?

<details>
<summary>Answers</summary>

1. Geometric with `q = 1/6`: `6`.
2. `n` indicators with probability `1/n` each: `1`, for every `n`.
3. `6 − Σ_{m=0}^{5} (m/6)³ = 6 − 225/216 = 119/24 ≈ 4.9583`.
4. `333333336`, since `3 · 333333336 = 1000000008 ≡ 1`.
5. `3 · (1 + 1/2 + 1/3) = 5.5`.

</details>

## References

- [Wikipedia · Expected value (linearity)](https://en.wikipedia.org/wiki/Expected_value)
- [Wikipedia · Coupon collector's problem](https://en.wikipedia.org/wiki/Coupon_collector%27s_problem)
- [Codeforces · Sums and Expected Value, part 1 (Errichto)](https://codeforces.com/blog/entry/62690)
