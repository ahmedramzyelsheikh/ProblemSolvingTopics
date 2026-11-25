# 03.06 · The Chinese remainder theorem

> Given remainders of an unknown `x` modulo several numbers, CRT reconstructs `x` modulo their lcm — or proves that no
> such `x` exists. It merges periodic events, splits computations modulo a composite into computations modulo prime
> powers, and combines answers computed modulo several primes.

---

## 1. The idea

**Theorem.** If `m₁, …, mₖ` are pairwise coprime, the system `x ≡ rᵢ (mod mᵢ)` has exactly one solution modulo
`M = m₁·…·mₖ`.

![crt number line](images/crt-number-line.svg)

**General moduli.** Without coprimality, two congruences `x ≡ r₁ (mod m₁)`, `x ≡ r₂ (mod m₂)` are compatible iff
`r₁ ≡ r₂ (mod gcd(m₁, m₂))`, and then the solution is unique modulo `lcm(m₁, m₂)`.

## 2. Merging two congruences

Write `x = r₁ + m₁·k`. The second congruence becomes `m₁·k ≡ r₂ − r₁ (mod m₂)` — a linear congruence (03.01):

1. `g = gcd(m₁, m₂)`, with Bézout `m₁·p + m₂·q = g`.
2. If `g ∤ (r₂ − r₁)` there is no solution.
3. Otherwise `k ≡ (r₂ − r₁)/g · p (mod m₂/g)`.
4. The merged congruence is `x ≡ r₁ + m₁·k (mod lcm(m₁, m₂))`.

![crt merge](images/crt-merge.svg)

Fold the whole system one congruence at a time. Intermediate products `m₁ · k` reach `lcm²`, so the implementation uses
128-bit arithmetic (C++, C#) and `BigInteger` (Java), and stops if the combined modulus exceeds `4 · 10¹⁸`.

```mermaid
flowchart TD
    A["x ≡ 0 (mod 1)"] --> B["take next x ≡ b (mod n)"]
    B --> C["g = gcd(m, n), Bézout m·p + n·q = g"]
    C --> D{"g divides b − r?"}
    D -- no --> E["no solution"]
    D -- yes --> F["k = (b − r)/g · p mod (n/g)"]
    F --> G["r = r + m·k,  m = lcm(m, n)"]
    G --> B
```

## 3. Uses

| Use | How |
|---|---|
| when do several periodic events coincide | congruences on time |
| `n! / (k!(n−k)!) mod m` for composite `m` | compute modulo each prime power of `m`, combine with CRT |
| big answers computed modulo two primes | combine into one residue modulo their product |
| "is `x mod k` determined by `x mod cᵢ`" ([Codeforces 687B](https://codeforces.com/problemset/problem/687/B)) | iff `k | lcm(cᵢ)` |
| Garner's algorithm (mixed radix) | the same merging step, avoiding big intermediate products |

## 4. Complexity

| Operation | Cost |
|---|---|
| merge two congruences | `O(log m)` (extended Euclid) |
| a system of `k` congruences | `O(k log M)` |

## 5. When to use

| Signal | Use |
|---|---|
| several remainders of the same unknown | CRT |
| alignment of cycles with different periods | CRT on the phases |
| modulus is composite and the computation is easy modulo primes | split, solve, combine |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| combined modulus far beyond 64 bits | overflow | keep the system, or big integers, or Garner with the final answer modulo something small |
| only need to know whether congruences conflict pairwise | full CRT is unnecessary | check `rᵢ ≡ rⱼ (mod gcd(mᵢ, mⱼ))` |
| linear congruence `a·x ≡ b (mod m)` alone | not a system | divide by `g`, multiply by an inverse (03.01, 03.04) |

## 7. Pitfalls

- Assuming the moduli are coprime when they are not (`x ≡ 1 (mod 4)` and `x ≡ 2 (mod 6)` has no solution).
- Negative remainders: normalise into `[0, mᵢ)` first.
- Overflow of `m₁ · k` before taking the modulus.
- Returning a solution modulo `Π mᵢ` instead of `lcm(mᵢ)` for non-coprime moduli.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`crt.hpp`](../../../cpp/include/number_theory/crt.hpp) | [`crt_test.cpp`](../../../cpp/tests/number_theory/crt_test.cpp) |
| C# | [`ChineseRemainder.cs`](../../../csharp/src/Algorithms/NumberTheory/ChineseRemainder.cs) | [`ChineseRemainderTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/ChineseRemainderTests.cs) |
| Java | [`ChineseRemainder.java`](../../../java/src/main/java/algorithms/numbertheory/ChineseRemainder.java) | [`ChineseRemainderTest.java`](../../../java/src/test/java/algorithms/numbertheory/ChineseRemainderTest.java) |

Implemented: `chinese_remainder(system)` for arbitrary (not necessarily coprime) moduli, returning the smallest
non-negative solution and the lcm, or nothing when the system is inconsistent. Tests combine `10⁹ + 7` with
`998 244 353`, and compare 500 random systems of up to three moduli `≤ 12` with a brute-force search.

## 9. Practice problems

CRT always rests on extended Euclid (03.01), so every problem here is a mix. Phase 0 skills and the standard library's
arrays, strings and hash maps are assumed.

### Pure

The theorem is built on extended Euclid, so there are no problems that use it alone.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 687B · Remainders Game](https://codeforces.com/problemset/problem/687/B) | 1800 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.03](../03-factorization-and-divisors/README.md) | `k` divides the lcm of the `cᵢ` |
| [Codeforces 1770C · Koxia and Number Theory](https://codeforces.com/problemset/problem/1770/C) | 1700 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.02](../02-primes-and-sieves/README.md) | pigeonhole on residues modulo small primes |
| [Codeforces 919E · Congruence Equation](https://codeforces.com/problemset/problem/919/E) | 2100 | [03.04](../04-binary-exponentiation-and-modular-inverse/README.md) | `n·aⁿ ≡ b`: CRT over `n mod (p − 1)` and `n mod p` |
| [Codeforces 710D · Two Arithmetic Progressions](https://codeforces.com/problemset/problem/710/D) | 2500 | [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md), [03.01](../01-gcd-and-extended-euclid/README.md) | merge two progressions, count in a range |

## 10. Exercises

1. Solve `x ≡ 3 (mod 4)`, `x ≡ 5 (mod 6)`, `x ≡ 2 (mod 5)` by hand.
2. Show that the general merge gives a unique answer modulo `lcm(m₁, m₂)`.
3. Compute `C(n, k) mod 30` for `n ≤ 10¹⁸` (preview: Lucas' theorem in part 3, combined with CRT).

<details>
<summary>Answers</summary>

1. The first two give `x ≡ 11 (mod 12)`; with `x ≡ 2 (mod 5)`: `x ≡ 47 (mod 60)`.
2. Two solutions `x, y` satisfy `m₁ | x − y` and `m₂ | x − y`, hence `lcm(m₁, m₂) | x − y`.
3. `30 = 2 · 3 · 5`: compute `C(n, k)` modulo 2, 3 and 5 with Lucas, then combine with CRT.

</details>

## References

- [cp-algorithms · Chinese remainder theorem](https://cp-algorithms.com/algebra/chinese-remainder-theorem.html)
- [cp-algorithms · Linear congruence equation](https://cp-algorithms.com/algebra/linear_congruence_equation.html)
