# 03.12 · Binomial coefficients and Lucas' theorem

> `C(n, k)` counts the ways to choose `k` items out of `n`. In contests you need it modulo a prime, for `n` up to
> about `10⁷` (factorial tables), for tiny `n` without a modulus (Pascal's triangle), or for huge `n` modulo a small
> prime (Lucas' theorem). Stars and bars and lattice paths reduce many counting problems to one binomial.

---

## 1. The idea

```
C(n, k) = n! / (k! · (n − k)!)          C(n, k) = C(n − 1, k − 1) + C(n − 1, k)
```

Three ways to compute it, depending on the limits:

| Method | How | Works when |
|---|---|---|
| **Pascal's triangle** | the recurrence, exact integers | `n ≤ 62` fits in 64 bits; any modulus for `n ≤ ~5000` (`O(n²)` table) |
| **factorial table** | `n! · inv(k!) · inv((n − k)!) mod p` with inverse factorials (03.04) | prime `p > n`, `n ≤ ~10⁷` |
| **Lucas' theorem** | product of digit-wise binomials in base `p` | small prime `p` (`≤ 10⁶`), `n` up to `10¹⁸` |

![pascal](images/pascal-triangle.svg)

The inverse factorials are built backwards in `O(n)` with a single modular inverse:
`invfact[n] = (n!)^(p−2)`, then `invfact[i − 1] = invfact[i] · i`.

**Lucas' theorem.** Write `n = (n_m … n_1 n_0)_p` and `k = (k_m … k_1 k_0)_p`. Then
`C(n, k) ≡ Π C(nᵢ, kᵢ) (mod p)`, and the product is 0 as soon as some `kᵢ > nᵢ`. For `p = 2` it says `C(n, k)` is
odd exactly when `k & ~n == 0` (01.10).

![lucas](images/lucas-14-5-mod-3.svg)

## 2. Counting patterns that become one binomial

| Pattern | Count |
|---|---|
| choose `k` of `n` (order does not matter) | `C(n, k)` |
| ordered selections (arrangements) | `n! / (n − k)!` |
| lattice paths from `(0, 0)` to `(a, b)` with right/up steps | `C(a + b, a)` |
| **stars and bars**: `x₁ + … + x_m = n`, `xᵢ ≥ 0` | `C(n + m − 1, m − 1)` |
| the same with `xᵢ ≥ 1` | `C(n − 1, m − 1)` |
| non-decreasing sequences of length `k` with values in `[1, m]` | `C(m + k − 1, k)` |
| multinomial: arrangements of a multiset with counts `c₁ … c_m` | `n! / (c₁! · … · c_m!)` |
| Vandermonde: `Σ C(a, i) · C(b, k − i)` | `C(a + b, k)` |

```mermaid
flowchart TD
    A["need C(n, k)"] --> B{"modulus?"}
    B -- "none, n ≤ 62" --> C["Pascal's triangle (exact)"]
    B -- "prime p > n" --> D["factorial + inverse factorial tables"]
    B -- "small prime p ≤ n" --> E["Lucas' theorem"]
    B -- "composite m" --> F["Lucas per prime power + CRT (03.06),<br/>or Pascal mod m if n is small"]
```

## 3. Complexity

| Method | Precompute | Query |
|---|---|---|
| Pascal's triangle | `O(n²)` | `O(1)` |
| factorial tables | `O(n)` + one `O(log p)` inverse | `O(1)` |
| Lucas | `O(p)` small table | `O(log_p n)` |

## 4. When to use

| Signal | Use |
|---|---|
| "modulo 10⁹ + 7", many `C(n, k)` with `n ≤ 10⁶`–`10⁷` | factorial tables |
| "how many ways to distribute / split / choose" | stars and bars or a product of binomials |
| grid paths with only right/down moves | `C(a + b, a)` |
| `n` up to `10¹⁸` with a small prime modulus, or "is `C(n, k)` odd?" | Lucas |
| small `n`, exact answer or a non-prime modulus | Pascal's triangle |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| prime `p ≤ n` with factorial tables | `n!` contains `p`, no inverse | Lucas, or count powers of `p` separately |
| composite modulus such as `10⁹` | inverses may not exist | Pascal (small `n`), or Lucas/Granville per prime power + CRT |
| the count has restrictions (`xᵢ ≤ cᵢ`) | plain stars and bars overcounts | inclusion–exclusion (03.10) over violated bounds |
| exact huge answers | overflow beyond `n = 62` | big integers, or the problem expects a modulus |

## 6. Pitfalls

- Return 0 for `k < 0` or `k > n`; many formulas call `C(n, −1)` at the edges.
- The table must be sized for the **largest** `n` used, e.g. `n + m − 1` for stars and bars.
- Multiply step by step and reduce after each product: `fact[n] · invfact[k] % p · invfact[n − k] % p`.
- Pascal's triangle in signed 64 bits first overflows at row 67 (`C(67, 33) ≈ 1.4 · 10¹⁹`); the implementation stops
  at row 62, where the largest entry `C(62, 31) ≈ 4.65 · 10¹⁷` leaves room for one more addition.
- Lucas needs a prime; for prime powers use Granville's generalisation or count `p`-adic valuations.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`binomial.hpp`](../../../cpp/include/math/binomial.hpp) | [`binomial_test.cpp`](../../../cpp/tests/math/binomial_test.cpp) |
| C# | [`Binomial.cs`](../../../csharp/src/Algorithms/Mathematics/Binomial.cs) | [`BinomialTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/BinomialTests.cs) |
| Java | [`Binomial.java`](../../../java/src/main/java/algorithms/mathematics/Binomial.java) | [`BinomialTest.java`](../../../java/src/test/java/algorithms/mathematics/BinomialTest.java) |

Implemented: `Binomial` (factorial and inverse factorial tables with `choose`, `arrangements`, `stars_and_bars`),
`binomial_lucas`, `pascal_triangle` (exact up to row 62). Tests compare all three against each other, check
`C(10⁶, 5·10⁵) mod 10⁹ + 7`, and verify Lucas on 200 random cases modulo 1009 against the falling-factorial formula.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 118 · Pascal's Triangle](https://leetcode.com/problems/pascals-triangle/) | Easy | the recurrence |
| [LeetCode 62 · Unique Paths](https://leetcode.com/problems/unique-paths/) | Medium | `C(m + n − 2, m − 1)` |
| [LeetCode 1641 · Count Sorted Vowel Strings](https://leetcode.com/problems/count-sorted-vowel-strings/) | Medium | non-decreasing sequences: `C(n + 4, 4)` |
| [CSES 1079 · Binomial Coefficients](https://cses.fi/problemset/task/1079) | Mathematics | factorial tables, `10⁵` queries |
| [Library Checker binomial_coefficient_prime_mod · Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | enumerative_combinatorics | tables sized per test, any prime |
| [CSES 1715 · Creating Strings II](https://cses.fi/problemset/task/1715) | Mathematics | multinomial coefficient |
| [CSES 1716 · Distributing Apples](https://cses.fi/problemset/task/1716) | Mathematics | stars and bars |
| [Codeforces 1288C · Two Arrays](https://codeforces.com/problemset/problem/1288/C) | 1600 | one non-decreasing sequence of length `2m`: `C(n + 2m − 1, 2m)` |
| [Codeforces 869C · The Intriguing Obsession](https://codeforces.com/problemset/problem/869/C) | 1800 | `Σ k! · C(a, k) · C(b, k)` per pair of colours |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2419 · Xor Pyramid Peak](https://cses.fi/problemset/task/2419) | Bitwise Operations | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | Lucas mod 2: `C(n − 1, i)` odd iff `i & ~(n − 1) = 0` |
| [Codeforces 1462E2 · Close Tuples (hard version)](https://codeforces.com/problemset/problem/1462/E2) | 1700 | [01.01](../../01-core-techniques/01-sorting/README.md), [01.04](../../01-core-techniques/04-two-pointers/README.md) | sort, window of allowed values, `C(window − 1, m − 1)` |
| [LeetCode 2221 · Find Triangular Sum of an Array](https://leetcode.com/problems/find-triangular-sum-of-an-array/) | Medium | [03.06](../06-chinese-remainder-theorem/README.md) | `Σ C(n − 1, i) aᵢ mod 10`: Lucas mod 2 and mod 5, then CRT |
| [Codeforces 1342E · Placing Rooks](https://codeforces.com/problemset/problem/1342/E) | 2300 | [03.10](../10-inclusion-exclusion/README.md) | choose the occupied columns, surjections by inclusion–exclusion |

## 9. Exercises

1. How many right/up lattice paths go from `(0, 0)` to `(5, 3)`?
2. How many solutions does `x₁ + x₂ + x₃ = 10` have with every `xᵢ ≥ 1`?
3. Is `C(1000, 500)` odd or even?
4. Why does `fact[n] · inv(fact[k]) · inv(fact[n − k]) mod p` break when `n ≥ p`, and what do you use instead?
5. Prove `Σ_{k=0}^{n} C(n, k)² = C(2n, n)`.

<details>
<summary>Answers</summary>

1. `C(8, 3) = 56`.
2. Stars and bars with `xᵢ ≥ 1`: `C(9, 2) = 36`.
3. Even. `1000 = 1111101000₂` and `500 = 111110100₂`; bits 4 and 2 of 500 are not set in 1000, so by Lucas mod 2
   `C(1000, 500) ≡ 0`.
4. `fact[n] ≡ 0 (mod p)` once `n ≥ p`, and `fact[k]` may be 0 too, which has no inverse. Use Lucas' theorem (or track
   the power of `p` separately).
5. Vandermonde with `a = b = n`, `k = n`, using `C(n, k) = C(n, n − k)`: choosing `n` people from `n` men and `n` women
   splits by the number `k` of men chosen.

</details>

## References

- [cp-algorithms · Binomial coefficients](https://cp-algorithms.com/combinatorics/binomial-coefficients.html)
- [cp-algorithms · Stars and bars](https://cp-algorithms.com/combinatorics/stars_and_bars.html)
- [Wikipedia · Lucas's theorem](https://en.wikipedia.org/wiki/Lucas%27s_theorem)
