# 03.05 · Euler's totient function

> `φ(n)` counts the integers in `[1, n]` that are coprime to `n`. It powers Euler's theorem (exponent reduction for any
> modulus), counts reduced fractions and coprime pairs, and turns sums of gcds into short divisor sums.

---

## 1. The idea

![totient 36](images/totient-36.svg)

For `n = Π pᵢ^eᵢ`:

```
φ(n) = n · Π (1 − 1/pᵢ)
```

Read it as inclusion–exclusion: start with `n` numbers, remove the multiples of each prime factor. Properties:

| Property | Statement |
|---|---|
| prime | `φ(p) = p − 1` |
| prime power | `φ(pᵏ) = pᵏ − p^(k−1)` |
| multiplicative | `φ(ab) = φ(a)·φ(b)` when `gcd(a, b) = 1` |
| divisor sum (Gauss) | `Σ_{d | n} φ(d) = n` |
| Euler's theorem | `a^φ(m) ≡ 1 (mod m)` when `gcd(a, m) = 1` |

## 2. Computing φ

| Need | Method | Cost |
|---|---|---|
| one `φ(n)` | factorise, apply the product (03.03) | `O(√n)` |
| `φ(1 … n)` | sieve: for each prime `p`, `φ[k·p] −= φ[k·p] / p` | `O(n log log n)` |
| `φ` together with primes and other multiplicative functions | linear sieve (03.02) | `O(n)` |

```mermaid
flowchart LR
    A["phi[i] = i for all i"] --> B["for p = 2 … n"]
    B --> C{"phi[p] == p?<br/>(p is prime)"}
    C -- yes --> D["for every multiple m of p:<br/>phi[m] −= phi[m] / p"]
    C -- no --> B
    D --> B
```

## 3. Applications

**Euler's theorem and exponent reduction.** For `gcd(a, m) = 1`: `aᵇ ≡ a^(b mod φ(m)) (mod m)`. For any `a` (even not
coprime) and `b ≥ log₂ m`: `aᵇ ≡ a^(b mod φ(m) + φ(m)) (mod m)` — this generalised form evaluates power towers
`a^(b^(c^…)) mod m` by recursing on `φ(m), φ(φ(m)), …`, which reaches 1 in `O(log m)` steps.

**Counting gcds.** `#{k ∈ [1, n] : gcd(k, n) = d} = φ(n / d)`. Hence

```
Σ_{k=1}^{n} gcd(k, n) = Σ_{d | n} d · φ(n / d)
```

computed in `O(√n · √n)` with factorisation, or faster with multiplicativity.

**Coprime pairs and reduced fractions.** Fractions `a/b` in lowest terms with `0 < a < b ≤ n`: `Σ_{b=2}^{n} φ(b)` (Farey
sequence length). Coprime ordered pairs `(i, j)` with `1 ≤ i, j ≤ n`: `2·Σ φ − 1`.

## 4. When to use

| Signal | Use |
|---|---|
| "how many `k ≤ n` are coprime to `n`" | `φ(n)` |
| power modulo a composite `m` with a huge exponent | Euler's theorem |
| `Σ gcd(i, n)`, `Σ lcm(i, n)` | group by the gcd value, `φ` of the cofactor |
| count fractions / coprime pairs up to `n` | prefix sums of the φ sieve |
| `gcd(a, m) = gcd(a + x, m)` for how many `x` | `φ(m / g)` |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| counting coprime pairs **inside an arbitrary array** | φ counts against `1 … n`, not your values | Möbius inversion / inclusion–exclusion over divisors (part 2) |
| prime modulus | Euler reduces to Fermat | `b mod (p − 1)` (03.04) |
| `a` and `m` not coprime, small exponent | the generalised formula needs `b ≥ log₂ m` | compute directly |
| `φ` of numbers up to `10¹⁸` | factorisation is the bottleneck | Pollard's rho (part 2) |

## 6. Pitfalls

- Applying `a^(b mod φ(m))` when `gcd(a, m) ≠ 1`.
- Integer division order in `result −= result / p` — do it once per distinct prime, not per exponent.
- `φ(1) = 1`.
- Overflowing `Σ φ(k)` for `n = 10⁷` in 32 bits (it is about `3·10¹³`).

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`totient.hpp`](../../../cpp/include/number_theory/totient.hpp) | [`totient_test.cpp`](../../../cpp/tests/number_theory/totient_test.cpp) |
| C# | [`Totient.cs`](../../../csharp/src/Algorithms/NumberTheory/Totient.cs) | [`TotientTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/TotientTests.cs) |
| Java | [`Totient.java`](../../../java/src/main/java/algorithms/numbertheory/Totient.java) | [`TotientTest.java`](../../../java/src/test/java/algorithms/numbertheory/TotientTest.java) |

Implemented: `euler_phi(n)`, `phi_up_to(n)` (sieve), `gcd_sum(n)`. Tests compare both with direct counting for every
`n ≤ 1500–2000`, compare `gcd_sum` with a direct sum, and verify Euler's theorem for all coprime `a, n < 50`.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 1295D · Same GCDs](https://codeforces.com/problemset/problem/1295/D) | 1800 | `φ(m / gcd(a, m))` |
| [Codeforces 776E · The Holmes Children](https://codeforces.com/problemset/problem/776/E) | 2100 | `f(n) = φ(n)`, iterate φ until it reaches 1 |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1514C · Product 1 Modulo N](https://codeforces.com/problemset/problem/1514/C) | 1600 | [03.01](../01-gcd-and-extended-euclid/README.md) | the coprime residues and their product |
| [Codeforces 1717E · Madoka and The Best University](https://codeforces.com/problemset/problem/1717/E) | 2200 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.03](../03-factorization-and-divisors/README.md) | `Σ lcm(c, gcd(a, b))` via φ over divisors |

## 9. Exercises

1. Prove `Σ_{d | n} φ(d) = n`.
2. Count reduced fractions `a/b` with `1 ≤ a < b ≤ 10⁶`.
3. Compute `2^(2^(2^…)) mod m` (a tower of height `10⁹`) for `m ≤ 10⁶`.
4. Compute `Σ_{i=1}^{n} gcd(i, n)` for `n ≤ 10¹²`.

<details>
<summary>Answers</summary>

1. Group `k ∈ [1, n]` by `d = gcd(k, n)`: the group has `φ(n/d)` elements, and as `d` runs over divisors so does `n/d`.
2. `Σ_{b=2}^{10⁶} φ(b)` with the φ sieve and 64-bit sums.
3. Recursively: `T(m) = 2^(T(φ(m)) + φ(m)) mod m` (generalised Euler), with `T(1) = 0`; depth is `O(log m)`.
4. Factorise `n`; `Σ_{d | n} d · φ(n/d)` — and the function is multiplicative: for `p^e` it equals
   `(e + 1)p^e − e·p^(e−1)`.

</details>

## References

- [cp-algorithms · Euler's totient function](https://cp-algorithms.com/algebra/phi-function.html)
- [cp-algorithms · Modular exponentiation with Euler's theorem](https://cp-algorithms.com/algebra/phi-function.html#generalization)
