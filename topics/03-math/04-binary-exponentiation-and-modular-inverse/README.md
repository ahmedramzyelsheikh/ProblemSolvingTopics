# 03.04 · Binary exponentiation and modular inverses

> `aᵇ mod m` in `O(log b)` multiplications, and division under a modulus by multiplying with an inverse. These two
> tools appear in nearly every counting problem that says "print the answer modulo 10⁹ + 7": binomial coefficients,
> probabilities as fractions, geometric series, hashing.

---

## 1. Binary exponentiation

Write the exponent in binary: `a¹³ = a⁸ · a⁴ · a¹` because `13 = 1101₂`. Square the base each step (`a, a², a⁴, a⁸, …`)
and multiply it into the result when the current bit is 1:

![binary exponentiation](images/binary-exponentiation.svg)

`O(log b)` multiplications instead of `b`. The same loop works for anything associative: matrices (part 3), modular
multiplication of 64-bit numbers via 128-bit products, permutations, string doubling.

```mermaid
flowchart TD
    A["result = 1, base = a mod m"] --> B{"e > 0?"}
    B -- no --> F["return result"]
    B -- yes --> C{"e odd?"}
    C -- yes --> D["result = result · base mod m"]
    C -- no --> E
    D --> E["base = base² mod m;  e = e / 2"]
    E --> B
```

## 2. Modular inverses

`a⁻¹ mod m` is the `x` with `a·x ≡ 1 (mod m)`. It exists **iff** `gcd(a, m) = 1`.

![inverses mod 7](images/inverses-mod-7.svg)

| Method | Works when | Cost |
|---|---|---|
| Fermat: `a^(p−2) mod p` | `m = p` prime, `p ∤ a` | `O(log p)` |
| extended Euclid: `a·x + m·y = 1` (03.01) | any `m` with `gcd(a, m) = 1` | `O(log m)` |
| inverse table `inv[i] = −⌊p/i⌋ · inv[p mod i] mod p` | all `1 … n` modulo a prime `p > n` | `O(n)` total |

**Fermat's little theorem**: for prime `p` and `p ∤ a`, `a^(p−1) ≡ 1 (mod p)`, so `a · a^(p−2) ≡ 1`. It also reduces huge
exponents: `a^b ≡ a^(b mod (p−1)) (mod p)` when `p ∤ a` — this is how `a^(b^c) mod p` is computed
([CSES 1712](https://cses.fi/problemset/task/1712)). For composite moduli the general version uses Euler's totient (03.05).

**Why the `O(n)` table works.** Write `p = q·i + r` with `q = ⌊p/i⌋`, `r = p mod i`. Modulo `p`: `q·i + r ≡ 0`, so
`i ≡ −r · q⁻¹`... equivalently `i⁻¹ ≡ −q · r⁻¹`, and `r < i` was computed earlier.

**Division in formulas.** `a / b mod p` becomes `a · b⁻¹ mod p`, valid only when the true result is an integer **or** when
the problem asks for the fraction `P · Q⁻¹ mod p` (probabilities, expected values).

## 3. Complexity

| Operation | Cost |
|---|---|
| `a^b mod m` | `O(log b)` multiplications |
| one inverse | `O(log m)` |
| inverses of `1 … n` | `O(n)` |
| 64-bit `mul_mod` | `O(1)` with 128-bit products (C++, C#), `BigInteger` or binary multiplication in Java |

## 4. When to use

| Signal | Use |
|---|---|
| "answer modulo 10⁹ + 7" with powers | binary exponentiation |
| division inside a modular formula (binomials, `(rᵏ − 1)/(r − 1)`, averages) | multiply by an inverse |
| "print the probability as `P · Q⁻¹ mod p`" | inverse of `Q` |
| exponents themselves are huge (`a^(b^c)`) | Fermat / Euler exponent reduction |
| many inverses of small numbers | the `O(n)` table |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `gcd(a, m) ≠ 1` | no inverse exists | restructure (factor out the common part), or use CRT over prime powers (03.06) |
| modulus is not prime and you use Fermat | wrong answers silently | extended Euclid, or Euler's theorem with `φ(m)` (03.05) |
| exact (non-modular) huge powers | `aᵇ` has `b · log a` digits | big integers, or logarithms for comparisons |
| floating-point powers `pow(a, b)` for integers | rounding errors above `2⁵³` | integer binary exponentiation |
| exponent reduction `b mod (p − 1)` when `p | a` | `0^0` vs `0^k` edge case | handle `a ≡ 0` separately |

## 6. Pitfalls

- `result * base` overflows when `m > 3 · 10⁹`; use 128-bit `mul_mod` (all three implementations do).
- `pow` from `<cmath>` / `Math.Pow` returns a `double` — never use it for modular arithmetic.
- Negative bases: normalise `a mod m` into `[0, m)` first.
- `1 % m` as the initial result so that `m = 1` gives 0.
- Reducing an exponent `b` modulo `m` instead of `m − 1` (or `φ(m)`).

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`modular.hpp`](../../../cpp/include/number_theory/modular.hpp) | [`modular_test.cpp`](../../../cpp/tests/number_theory/modular_test.cpp) |
| C# | [`ModularArithmetic.cs`](../../../csharp/src/Algorithms/NumberTheory/ModularArithmetic.cs) | [`ModularArithmeticTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/ModularArithmeticTests.cs) |
| Java | [`ModularArithmetic.java`](../../../java/src/main/java/algorithms/numbertheory/ModularArithmetic.java) | [`ModularArithmeticTest.java`](../../../java/src/test/java/algorithms/numbertheory/ModularArithmeticTest.java) |

Implemented: `mul_mod`, `mod_pow`, `mod_inverse` (extended Euclid, `nullopt` when no inverse exists),
`mod_inverse_prime` (Fermat), `inverses_up_to` (linear table). Tests compare `mod_pow` with repeated multiplication,
check every `a < m ≤ 60` for the existence and correctness of inverses, verify `10⁵` table entries modulo `10⁹ + 7`, and
confirm Fermat's exponent reduction on `3^(10¹⁸)`.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1095 · Exponentiation](https://cses.fi/problemset/task/1095) | Mathematics | binary exponentiation |
| [LeetCode 50 · Pow(x, n)](https://leetcode.com/problems/powx-n/) | Medium | negative exponents with doubles |
| [LeetCode 1922 · Count Good Numbers](https://leetcode.com/problems/count-good-numbers/) | Medium | `5^⌈n/2⌉ · 4^⌊n/2⌋ mod p` |
| [CSES 1712 · Exponentiation II](https://cses.fi/problemset/task/1712) | Mathematics | Fermat: reduce `b^c` modulo `p − 1` |
| [LeetCode 372 · Super Pow](https://leetcode.com/problems/super-pow/) | Medium | exponent given digit by digit |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2182 · Divisor Analysis](https://cses.fi/problemset/task/2182) | Mathematics | [03.03](../03-factorization-and-divisors/README.md) | count, sum and product of divisors modulo `p` |
| [LeetCode 1808 · Maximize Number of Nice Divisors](https://leetcode.com/problems/maximize-number-of-nice-divisors/) | Hard | [01.09](../../01-core-techniques/09-greedy/README.md), [03.03](../03-factorization-and-divisors/README.md) | split into threes, power modulo `p` |

## 9. Exercises

1. Compute `1 + r + r² + … + r^(n−1) mod p` for `n` up to `10¹⁸`, including `r ≡ 1`.
2. Compute `a^(b^c) mod p` for prime `p` and explain the special case `p | a`.
3. Prove the `O(n)` inverse recurrence.
4. Compute `n! mod p` and `(n!)⁻¹ mod p` for all `n ≤ 10⁶` in `O(n)` total.

<details>
<summary>Answers</summary>

1. `(rⁿ − 1) · (r − 1)⁻¹` when `r ≢ 1`; `n mod p` when `r ≡ 1`. Or divide and conquer on `n` without inverses.
2. If `p ∤ a`: `a^(b^c mod (p − 1))`. If `p | a`: the answer is 0 unless the exponent `b^c` is 0 (then 1).
3. `p = ⌊p/i⌋·i + (p mod i)` gives `⌊p/i⌋·i ≡ −(p mod i)`; multiply by `i⁻¹ · (p mod i)⁻¹`:
   `i⁻¹ ≡ −⌊p/i⌋ · (p mod i)⁻¹`.
4. Factorials forward; one inverse of `n!` by Fermat; then `(k−1)!⁻¹ = k!⁻¹ · k` backwards (binomials in part 3).

</details>

## References

- [cp-algorithms · Binary exponentiation](https://cp-algorithms.com/algebra/binary-exp.html)
- [cp-algorithms · Modular multiplicative inverse](https://cp-algorithms.com/algebra/module-inverse.html)
