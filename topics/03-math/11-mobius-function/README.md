# 03.11 · The Möbius function and Möbius inversion

> The Möbius function `μ(n)` is inclusion–exclusion (03.10) over all square-free divisors at once. With the identity
> `Σ_{d | n} μ(d) = [n = 1]`, any "count pairs / tuples with gcd 1" question becomes a sum over divisors that is computed
> with a sieve and harmonic loops.

---

## 1. The idea

```
μ(n) = 1    if n = 1
μ(n) = 0    if p² | n for some prime p
μ(n) = (−1)ᵏ if n is a product of k distinct primes
```

![mobius grid](images/mobius-grid.svg)

**Key identity:** `Σ_{d | n} μ(d) = 1` if `n = 1`, else `0`. (For `n = p₁^e₁ … pₖ^eₖ`, only square-free divisors count,
and they sum to `(1 − 1)ᵏ = 0`.) Hence the "gcd is 1" indicator can be replaced by a divisor sum:

```
[gcd(a, b) = 1] = Σ_{d | gcd(a, b)} μ(d) = Σ_{d | a, d | b} μ(d)
```

## 2. Counting coprime pairs

Swap the order of summation: a divisor `d` contributes `μ(d)` for every pair whose members are both multiples of `d`.

```
#{pairs i < j with gcd(aᵢ, aⱼ) = 1} = Σ_d μ(d) · C(c_d, 2),   c_d = #{i : d | aᵢ}
```

`c_d` for all `d ≤ max` comes from a harmonic loop over multiples: `O(max log max)`.

![coprime pairs](images/coprime-pairs.svg)

The same trick gives:

| Quantity | Formula |
|---|---|
| ordered pairs `(i, j)` in `[1, n]²` with `gcd = 1` | `Σ_d μ(d) ⌊n/d⌋²` |
| pairs with `gcd = g` | the same on `⌊n/g⌋` |
| `Σ_{i,j ≤ n} gcd(i, j)` | `Σ_g g · #{pairs with gcd = g}` or `Σ_d φ(d) ⌊n/d⌋²` |
| non-empty subsequences with gcd 1 ([Codeforces 803F](https://codeforces.com/problemset/problem/803/F)) | `Σ_d μ(d) (2^(c_d) − 1)` |
| square-free numbers `≤ n` | `Σ_{d ≤ √n} μ(d) ⌊n / d²⌋` |

**Möbius inversion.** If `g(n) = Σ_{d | n} f(d)` for all `n`, then `f(n) = Σ_{d | n} μ(d) · g(n / d)`. Typical use: you
can count objects whose gcd is a **multiple** of `d` easily (`g`), and you need those with gcd **exactly** `d` (`f`).

```mermaid
flowchart LR
    A["want: #pairs with gcd = 1"] --> B["[gcd = 1] = Σ_{d | gcd} μ(d)"]
    B --> C["swap sums: Σ_d μ(d) · #pairs both divisible by d"]
    C --> D["c_d by a harmonic loop over multiples"]
    D --> E["O(max log max)"]
```

## 3. Computing μ

| Need | Method | Cost |
|---|---|---|
| `μ(1 … n)` | linear sieve: `μ(p) = −1`, `μ(i·p) = −μ(i)` if `p ∤ i`, else `0` | `O(n)` |
| a single `μ(n)` | factorise (03.03 / 03.07) | `O(√n)` or `O(n^(1/4))` |

## 4. When to use

| Signal | Use |
|---|---|
| count pairs / tuples / subsets with gcd 1 (or gcd = g) | Möbius over divisors |
| "the gcd is a multiple of d" is easy but "exactly d" is not | Möbius inversion |
| square-free counting, coprime lattice points | `Σ μ(d) …` |
| inclusion–exclusion where the sets are "divisible by d" for every `d` | Möbius |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| coprimality with **one** fixed number | full Möbius is overkill | inclusion–exclusion over its primes (03.10) or φ (03.05) |
| values up to `10¹²` | sieving `μ` up to the max value is impossible | work over divisors of the actual values, or Dirichlet-hyperbola sums (advanced) |
| `n` up to `10¹¹` for `Σ μ(d)⌊n/d⌋²` | `O(n)` sieve too slow | group equal `⌊n/d⌋` in `O(√n)` blocks with prefix sums of μ (Mertens function, advanced) |
| dynamic updates (insert / delete values, query coprime count) | recompute is slow | maintain `c_d` for the square-free divisors of each changed value (Codeforces 547C) |

## 6. Pitfalls

- Forgetting that `μ(d) = 0` terms can be skipped — essential for speed.
- Overflow in `C(c_d, 2)` or `⌊n/d⌋²` — 64-bit.
- Mixing ordered and unordered pairs, or pairs `i = j`.
- Loop bounds in the harmonic loop: `k` runs over multiples of `d` up to the **maximum value**, not up to `n` elements.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`mobius.hpp`](../../../cpp/include/number_theory/mobius.hpp) | [`mobius_test.cpp`](../../../cpp/tests/number_theory/mobius_test.cpp) |
| C# | [`Mobius.cs`](../../../csharp/src/Algorithms/NumberTheory/Mobius.cs) | [`MobiusTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/MobiusTests.cs) |
| Java | [`Mobius.java`](../../../java/src/main/java/algorithms/numbertheory/Mobius.java) | [`MobiusTest.java`](../../../java/src/test/java/algorithms/numbertheory/MobiusTest.java) |

Implemented: `mobius_up_to` (linear sieve), `mobius(n)`, `count_coprime_pairs(values)`,
`count_coprime_ordered_pairs_up_to(n)`. Tests check `Σ_{d|n} μ(d) = [n = 1]` for every `n ≤ 10⁴`, compare pair counts with
brute force, and cross-check the count for `n = 10⁶` against `2 · Σ φ(k) − 1`.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2417 · Counting Coprime Pairs](https://cses.fi/problemset/task/2417) | Mathematics | `Σ μ(d) C(c_d, 2)` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 803F · Coprime Subsequences](https://codeforces.com/problemset/problem/803/F) | 2000 | [03.04](../04-binary-exponentiation-and-modular-inverse/README.md) | `Σ μ(d)(2^(c_d) − 1)` |
| [Codeforces 900D · Unusual Sequences](https://codeforces.com/problemset/problem/900/D) | 2000 | [03.03](../03-factorization-and-divisors/README.md), [03.04](../04-binary-exponentiation-and-modular-inverse/README.md) | Möbius inversion over the divisors of `y / x` |
| [Codeforces 1036F · Relatively Prime Powers](https://codeforces.com/problemset/problem/1036/F) | 2400 | [01.02](../../01-core-techniques/02-binary-search/README.md) | count non-perfect-powers with μ and exact integer k-th roots |

## 9. Exercises

1. Prove `Σ_{d | n} μ(d) = [n = 1]`.
2. Count ordered pairs `(a, b)` with `1 ≤ a ≤ A`, `1 ≤ b ≤ B` and `gcd(a, b) = 1`.
3. Derive `φ(n) = Σ_{d | n} μ(d) · n/d` from Möbius inversion of `Σ_{d|n} φ(d) = n`.
4. Count square-free numbers up to `10¹²`.

<details>
<summary>Answers</summary>

1. With `k` distinct primes, the square-free divisors with `j` primes number `C(k, j)` and contribute `(−1)ʲ`:
   `Σ C(k, j)(−1)ʲ = (1 − 1)ᵏ = 0` for `k ≥ 1`.
2. `Σ_{d ≤ min(A, B)} μ(d) ⌊A/d⌋ ⌊B/d⌋`.
3. Apply inversion with `g(n) = n` and `f = φ`.
4. `Σ_{d ≤ 10⁶} μ(d) ⌊10¹² / d²⌋` with μ sieved up to `10⁶`.

</details>

## References

- [cp-algorithms · Inclusion–exclusion principle](https://cp-algorithms.com/combinatorics/inclusion-exclusion.html)
- Hardy and Wright, *An Introduction to the Theory of Numbers*, chapter 16 (the Möbius function)
