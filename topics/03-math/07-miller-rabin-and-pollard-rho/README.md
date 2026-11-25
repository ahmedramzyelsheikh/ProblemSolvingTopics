# 03.07 · Miller–Rabin and Pollard's rho

> Trial division stops being practical around `10¹²`. For 64-bit numbers, Miller–Rabin decides primality with a dozen
> modular exponentiations, and Pollard's rho finds a factor in about `n^(1/4)` steps — together they factor any number up
> to `9 · 10¹⁸` in milliseconds.

---

## 1. Miller–Rabin

**Fermat's test is not enough.** If `n` is prime, `a^(n−1) ≡ 1 (mod n)` for every `a` (03.04). The converse fails:
**Carmichael numbers** such as `561 = 3 · 11 · 17` pass Fermat's test for every base coprime to them.

**The stronger test.** Write `n − 1 = 2ˢ · d` with `d` odd. Modulo a prime, the only square roots of 1 are `±1`, so the
sequence `a^d, a^(2d), …, a^(2^s · d) = a^(n−1)` must either start at 1 or contain `−1` right before it first becomes 1.
A base `a` that violates this is a **witness** that `n` is composite.

![miller rabin 561](images/miller-rabin-561.svg)

Base 50 is a **strong liar** for 561: it passes although 561 is composite. At most a quarter of the bases lie for any
odd composite, and for 64-bit numbers a fixed set is enough: the first twelve primes `2, 3, …, 37` are proven to give a
**deterministic** test for every `n < 3.3 · 10²⁴`.

```mermaid
flowchart TD
    A["n"] --> B{"n < 2 or divisible by a small prime?"}
    B -- yes --> C["answer directly"]
    B -- no --> D["n − 1 = 2^s · d"]
    D --> E["for each base a in 2 … 37"]
    E --> F["x = a^d mod n"]
    F --> G{"x == 1 or x == n − 1?"}
    G -- yes --> E
    G -- no --> H["square up to s − 1 times,<br/>looking for n − 1"]
    H -- found --> E
    H -- "not found" --> I["composite"]
    E -- "all bases passed" --> J["prime"]
```

The products `x · x mod n` need 128-bit intermediates (`__int128`, `UInt128`); Java uses doubling when the product would
not fit in 63 bits.

## 2. Pollard's rho

Iterate `x ↦ f(x) = x² + c (mod n)`. Modulo an unknown prime factor `p` of `n` the sequence is "random" and must repeat
within about `√p` steps (birthday paradox), forming the shape of the letter ρ. Floyd's cycle detection (02.04) runs a
slow and a fast pointer; as soon as `x ≡ y (mod p)` but not modulo `n`, `gcd(|x − y|, n)` is a proper factor.

![pollard rho 8051](images/pollard-rho-8051.svg)

If the gcd is `n` itself (both cycles closed at once), retry with another constant `c`. Expected cost:
`O(n^(1/4))` multiplications and gcds — about `3 · 10⁴` for `n ≈ 10¹⁸`.

**Full factorisation:** strip small primes by trial division, then recursively: if the rest is prime (Miller–Rabin),
record it; otherwise split it with Pollard's rho and recurse on both parts.

Faster variants (not needed below `10¹⁸` in practice): Brent's cycle detection and batching 100 differences into one gcd.

## 3. Complexity

| Algorithm | Cost |
|---|---|
| Miller–Rabin, `k` bases | `O(k log n)` multiplications |
| Pollard's rho, one factor | expected `O(n^(1/4))` |
| complete factorisation of a 64-bit number | `O(n^(1/4) · log n)` expected |

## 4. When to use

| Signal | Use |
|---|---|
| primality of numbers up to `10¹⁸` | Miller–Rabin |
| factorise one or a few numbers up to `10¹⁸` | Pollard's rho + Miller–Rabin |
| divisors / φ / μ of a huge number | factorise with rho, then 03.03 / 03.05 / 03.11 |
| checking that a generated modulus is prime | Miller–Rabin |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| many numbers `≤ 10⁷` | per-number work is wasteful | sieve / spf table (03.02) |
| one number `≤ 10¹²` | trial division is simpler and fast enough | trial division (03.03) |
| numbers beyond 64 bits (RSA-size) | Pollard's rho is far too slow | quadratic sieve / number field sieve (out of contest scope) |
| probabilistic bases on an adversarial judge | random bases can be attacked if the seed is known | the deterministic 12-base set |

## 6. Pitfalls

- `x * x % n` overflows 64 bits — use 128-bit multiplication.
- Forgetting even `n` and tiny primes before the Miller–Rabin loop (base `a` must not be a multiple of `n`).
- Pollard's rho on a prime never terminates — always test primality first.
- Pollard's rho on a perfect power of a prime with `c` that fails repeatedly — strip small factors first; retry with
  new `c` when the gcd equals `n`.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`primality.hpp`](../../../cpp/include/number_theory/primality.hpp) | [`primality_test.cpp`](../../../cpp/tests/number_theory/primality_test.cpp) |
| C# | [`Primality.cs`](../../../csharp/src/Algorithms/NumberTheory/Primality.cs) | [`PrimalityTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/PrimalityTests.cs) |
| Java | [`Primality.java`](../../../java/src/main/java/algorithms/numbertheory/Primality.java) | [`PrimalityTest.java`](../../../java/src/test/java/algorithms/numbertheory/PrimalityTest.java) |

Implemented: `is_prime` (deterministic 12-base Miller–Rabin), `pollard_rho`, `factorize_large`. Tests compare with the
sieve up to `2 · 10⁵` and with trial division on 3000 random numbers below `10¹²`, include strong pseudoprimes
(`3 215 031 751`, `3 825 123 056 546 413 051`), factor `(2³¹ − 1)²`, `(10⁹ + 7)(998 244 353)` and `2⁶²`, and rebuild random
63-bit numbers from their factorisations.

## 8. Practice problems

Contest sites rarely need these algorithms on their own; the standard practice problems are on
[Library Checker](https://judge.yosupo.jp/), which runs your code on adversarial 64-bit inputs.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker primality_test · Primality Test](https://judge.yosupo.jp/problem/primality_test) | number_theory | `10⁵` queries up to `10¹⁸` |
| [Library Checker factorize · Factorize](https://judge.yosupo.jp/problem/factorize) | number_theory | 100 numbers up to `10¹⁸` |

### Mix (with earlier topics)

Large factorisations reappear inside later number theory and combinatorics problems.

## 9. Exercises

1. Show that 561 is a Carmichael number using `a^560 ≡ 1 (mod 3)`, `(mod 11)`, `(mod 17)`.
2. Why does a prime `p` have only the square roots `±1` of 1?
3. Count the divisors of `n ≤ 10¹⁸`.
4. Estimate the number of Pollard iterations to split `(10⁹ + 7)(998 244 353)`.

<details>
<summary>Answers</summary>

1. By Fermat, `a² ≡ 1 (mod 3)`, `a¹⁰ ≡ 1 (mod 11)`, `a¹⁶ ≡ 1 (mod 17)`, and 2, 10, 16 all divide 560; combine with CRT.
2. `x² ≡ 1` means `p | (x − 1)(x + 1)`, and a prime dividing a product divides a factor.
3. `factorize_large` then `Π (eᵢ + 1)`.
4. About `√(998 244 353) ≈ 3 · 10⁴` steps for the smaller factor.

</details>

## References

- [cp-algorithms · Primality tests](https://cp-algorithms.com/algebra/primality_tests.html)
- [cp-algorithms · Integer factorization (Pollard's rho)](https://cp-algorithms.com/algebra/factorization.html)
