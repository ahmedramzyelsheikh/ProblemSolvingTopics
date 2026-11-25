# 03.03 · Factorisation and divisor functions

> Every integer is a unique product of prime powers, and almost every question about divisors — how many, their sum,
> listing them, gcd and lcm, perfect powers — becomes simple once you have that factorisation. This topic factors numbers
> by trial division and with a smallest-prime-factor table, and derives the divisor-count and divisor-sum formulas.

---

## 1. The idea

**Fundamental theorem of arithmetic:** `n = p₁^e₁ · p₂^e₂ · … · pₖ^eₖ`, uniquely. A divisor of `n` picks an exponent
`0 … eᵢ` for every prime independently:

![divisor lattice](images/divisor-lattice.svg)

| Function | Formula |
|---|---|
| number of divisors `d(n)` | `Π (eᵢ + 1)` |
| sum of divisors `σ(n)` | `Π (1 + pᵢ + pᵢ² + … + pᵢ^eᵢ) = Π (pᵢ^(eᵢ+1) − 1)/(pᵢ − 1)` |
| product of divisors | `n^(d(n)/2)` |
| `gcd(a, b)` / `lcm(a, b)` | `min` / `max` of the exponents per prime |
| `n` is a perfect `k`-th power | every `eᵢ` divisible by `k` |
| number of distinct primes `ω(n)` | `k` (at most 9 for `n ≤ 10⁹`, 15 for `n ≤ 10¹⁸`) |

## 2. Factorising one number: trial division

Divide out every `d = 2, 3, 4, …` while `d² ≤ n`. Composite `d` never divide (their prime factors were already removed).
When the loop stops, any remaining `n > 1` is prime.

![trial division](images/trial-division.svg)

`O(√n)`: about `10⁶` steps for `n = 10¹²`. Listing **all divisors** directly works the same way: every divisor `d ≤ √n`
pairs with `n / d`.

## 3. Factorising many numbers: smallest prime factor

With the linear sieve's `spf[]` (03.02), `x` factors in `O(log x)`: repeatedly divide by `spf[x]`. This is how you
factor `10⁶` numbers up to `10⁷` in a fraction of a second.

**Divisor counts for all `x ≤ n`** can also be computed by the harmonic loop "for every `d`, add 1 to every multiple
of `d`": `n/1 + n/2 + … = O(n log n)`.

```mermaid
flowchart LR
    A["how many numbers to factor?"] --> B{"one or a few"}
    B -- "n ≤ 10¹²" --> C["trial division O(√n)"]
    B -- "n ≤ 10¹⁸" --> D["Pollard's rho (part 2)"]
    A --> E{"many, all ≤ 10⁷"}
    E --> F["linear sieve spf[] → O(log x) each"]
    A --> G{"d(x) or σ(x) for every x ≤ n"}
    G --> H["harmonic loop O(n log n)<br/>or multiplicative sieve O(n)"]
```

## 4. Complexity

| Task | Cost |
|---|---|
| factorise `n` by trial division | `O(√n)` |
| list divisors of `n` | `O(√n)` (+ sorting is free with the two-list trick) |
| factorise `x ≤ N` with spf | `O(log x)` after an `O(N)` sieve |
| `d(x)` for all `x ≤ n` | `O(n log n)` harmonic loop |
| maximum number of divisors | 1344 for `n ≤ 10⁹`, 103 680 for `n ≤ 10¹⁸` |

## 5. When to use

| Signal | Use |
|---|---|
| "number / sum of divisors" | factorisation + formulas |
| gcd / lcm of many numbers with huge results | keep exponents per prime |
| "is the product a perfect square / cube", "make it a square" | exponents modulo 2 / 3 |
| divide elements by their primes to make them equal | count every prime's total exponent |
| answer queries about divisors of many numbers `≤ 10⁶` | spf table or harmonic loops |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n` up to `10¹⁸` | `√n = 10⁹` | Pollard's rho + Miller–Rabin (part 2) |
| counting numbers `≤ n` with a divisor property, `n = 10¹²` | factoring each number is impossible | count by divisors: `Σ_d ⌊n/d⌋` with `O(√n)` blocks (part 2) |
| only `gcd` is needed | factorisation is overkill | Euclid (03.01) |
| sum of divisors modulo `p` for huge exponents | the formula needs division | multiply by modular inverses (03.04) |

## 7. Pitfalls

- `d * d <= n` overflow for `n` near `2⁶³`: use `d <= n / d`.
- Forgetting the leftover prime factor `> √n` after the loop.
- Double counting `√n` when listing divisors of a perfect square.
- `σ(n)` overflows 64 bits for `n` near `10¹⁸`; keep it modulo `p` or in 128 bits.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`factorization.hpp`](../../../cpp/include/number_theory/factorization.hpp) | [`factorization_test.cpp`](../../../cpp/tests/number_theory/factorization_test.cpp) |
| C# | [`Factorization.cs`](../../../csharp/src/Algorithms/NumberTheory/Factorization.cs) | [`FactorizationTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/FactorizationTests.cs) |
| Java | [`Factorization.java`](../../../java/src/main/java/algorithms/numbertheory/Factorization.java) | [`FactorizationTest.java`](../../../java/src/test/java/algorithms/numbertheory/FactorizationTest.java) |

Implemented: `factorize` (trial division), `factorize_with_spf`, `count_divisors`, `sum_divisors`, `divisors` (sorted),
`divisor_counts_up_to` (harmonic loop). For every `n ≤ 5000` the tests check that both factorisations agree, that the
product of prime powers is `n`, and that the formulas match the listed divisors.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 263 · Ugly Number](https://leetcode.com/problems/ugly-number/) | Easy | divide out 2, 3, 5 |
| [LeetCode 1492 · The kth Factor of n](https://leetcode.com/problems/the-kth-factor-of-n/) | Medium | divisors in order |
| [Codeforces 762A · k-th divisor](https://codeforces.com/problemset/problem/762/A) | 1400 | divisors of `n ≤ 10¹⁵` |
| [Codeforces 1360D · Buying Shovels](https://codeforces.com/problemset/problem/1360/D) | 1300 | largest divisor `≤ k` |
| [Codeforces 1765M · Minimum LCM](https://codeforces.com/problemset/problem/1765/M) | 1000 | smallest prime factor of `n` |
| [LeetCode 1390 · Four Divisors](https://leetcode.com/problems/four-divisors/) | Medium | divisor listing |
| [Codeforces 1294C · Product of Three Numbers](https://codeforces.com/problemset/problem/1294/C) | 1300 | split a factorisation |
| [Codeforces 1881D · Divide and Equalize](https://codeforces.com/problemset/problem/1881/D) | 1300 | total exponent of each prime divisible by `n` |
| [LeetCode 2521 · Distinct Prime Factors of Product of Array](https://leetcode.com/problems/distinct-prime-factors-of-product-of-array/) | Medium | union of prime sets |
| [CSES 1713 · Counting Divisors](https://cses.fi/problemset/task/1713) | Mathematics | harmonic loop or spf |
| [CSES 1081 · Common Divisors](https://cses.fi/problemset/task/1081) | Mathematics | count multiples of every `d` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1165D · Almost All Divisors](https://codeforces.com/problemset/problem/1165/D) | 1600 | [01.01](../../01-core-techniques/01-sorting/README.md) | sort, guess `n = min · max`, verify the divisor list |
| [LeetCode 2183 · Count Array Pairs Divisible by K](https://leetcode.com/problems/count-array-pairs-divisible-by-k/) | Hard | [03.01](../01-gcd-and-extended-euclid/README.md) | group by `gcd(a, k)` over divisors of `k` |
| [Codeforces 1366D · Two Divisors](https://codeforces.com/problemset/problem/1366/D) | 2000 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.02](../02-primes-and-sieves/README.md) | spf: `p^e` and the rest are coprime divisors |
| [Codeforces 27E · Number With The Given Amount Of Divisors](https://codeforces.com/problemset/problem/27/E) | 2000 | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | assign decreasing exponents to the smallest primes |

## 10. Exercises

1. Which `n ≤ 100` has the most divisors? Answer with the formula, not by brute force.
2. Compute `σ(n) mod (10⁹ + 7)` for `n` given as a list of prime powers with exponents up to `10⁹`.
3. List the divisors of `n` from its factorisation without trial division.
4. Count pairs `(a, b)` with `lcm(a, b) = n`.

<details>
<summary>Answers</summary>

1. `d(n) = Π(eᵢ + 1)`: `60 = 2²·3·5`, `72 = 2³·3²`, `84`, `90` and `96 = 2⁵·3` all have 12 divisors — the maximum.
2. Each factor `(p^(e+1) − 1) / (p − 1)` with fast powers and a modular inverse (03.04); handle `p ≡ 1 (mod mod)`
   separately (the factor is `e + 1`).
3. Recursively choose an exponent `0 … eᵢ` for each prime and multiply — `d(n)` results.
4. For each prime power `p^e` of `n`, the exponents `(x, y)` with `max(x, y) = e`: `2e + 1` choices; the answer is
   `Π (2eᵢ + 1)` ordered pairs.

</details>

## References

- [cp-algorithms · Integer factorization](https://cp-algorithms.com/algebra/factorization.html)
- [cp-algorithms · Number of divisors / sum of divisors](https://cp-algorithms.com/algebra/divisors.html)
