# 03.02 · Primes and sieves

> Testing one number for primality takes `O(√n)`; finding **all** primes up to `n` takes barely more than `O(n)`. This
> topic covers trial division, the sieve of Eratosthenes and why it is `O(n log log n)`, the linear sieve that also
> records every number's smallest prime factor, and the segmented sieve for ranges like `[10¹², 10¹² + 10⁶]`.

---

## 1. Trial division

`n ≥ 2` is prime iff no `d` with `2 ≤ d ≤ √n` divides it: if `n = a·b` with `a ≤ b`, then `a ≤ √n`. Write the bound as
`d ≤ n / d` to avoid overflow in `d * d`. Checking only 2 and odd `d` halves the work. `O(√n)`: fine for one number up
to `10¹²`, too slow for `10⁶` numbers (use a sieve) or for numbers near `10¹⁸` (Miller–Rabin, phase 3 part 2).

## 2. Sieve of Eratosthenes

Mark every number as prime, then for each prime `p` cross out `p², p² + p, p² + 2p, …`. Start at `p²` because every
smaller multiple `k·p` (`k < p`) has a prime factor smaller than `p` and is already crossed out. Only `p ≤ √n` need to
cross anything.

![sieve grid](images/sieve-grid.svg)

The work is `Σ n/p` over primes `p ≤ n`, which is `n · ln ln n` — practically linear: `10⁷` takes a few tens of
milliseconds.

## 3. Linear sieve and the smallest prime factor

The linear sieve marks each composite **exactly once**, from its smallest prime factor: for every `i`, it marks `p · i`
only for primes `p ≤ spf(i)`. Every composite `c` is reached exactly from `i = c / spf(c)`. It produces two outputs at
once — the list of primes and `spf[x]` for every `x ≤ n` — in `O(n)`.

![linear sieve](images/linear-sieve.svg)

With `spf`, factorising any `x ≤ n` takes `O(log x)`: divide by `spf[x]` repeatedly (03.03).

```mermaid
flowchart TD
    A["need primes / factors of numbers ≤ N"] --> B{"N ≤ 10⁷ – 10⁸?"}
    B -- yes --> C{"also need factorisations?"}
    C -- yes --> D["linear sieve → spf[]"]
    C -- no --> E["Eratosthenes (bitset for memory)"]
    B -- no --> F{"only primes in [L, R] with R − L ≤ 10⁶–10⁷?"}
    F -- yes --> G["segmented sieve with primes ≤ √R"]
    F -- no --> H["single numbers: trial division ≤ 10¹²,<br/>Miller–Rabin beyond (part 2)"]
```

## 4. Segmented sieve

To list primes in `[L, R]` with `R` up to `10¹²` and `R − L ≤ 10⁶`: sieve the primes up to `√R` (at most `10⁶`), then
for each such prime cross out its multiples inside the window, starting at `max(p², ⌈L/p⌉ · p)`. Memory is
`O(√R + (R − L))` instead of `O(R)`.

## 5. Facts worth knowing

| Fact | Value |
|---|---|
| primes below `10⁶` | 78 498 |
| primes below `10⁹` | 50 847 534 |
| largest gap between primes below `10⁹` | 282 (so "next prime" scans are short) |
| prime counting `π(n) ≈ n / ln n` | density about `1 / ln n` |
| primes near `10⁹` used as moduli | `10⁹ + 7`, `10⁹ + 9`, `998 244 353` |
| Goldbach (checked far beyond contest limits) | every even `n > 2` is a sum of two primes |

## 6. Complexity

| Method | Time | Memory |
|---|---|---|
| trial division | `O(√n)` per number | `O(1)` |
| Eratosthenes up to `n` | `O(n log log n)` | `n` bits / bytes |
| linear sieve | `O(n)` | `O(n)` ints (spf) |
| segmented sieve on `[L, R]` | `O((R − L) log log R + √R)` | `O(√R + R − L)` |

## 7. When to use

| Signal | Use |
|---|---|
| "is x prime" for a handful of `x ≤ 10¹²` | trial division |
| many primality queries or counting primes `≤ 10⁷` | Eratosthenes |
| factorise many numbers `≤ 10⁷` | linear sieve (spf) |
| primes in a high window | segmented sieve |
| "numbers with exactly three divisors" (squares of primes), "almost primes" | sieve + a little math |

## 8. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n` up to `10¹⁸` | trial division is `10⁹` steps, sieves impossible | Miller–Rabin (deterministic bases), Pollard's rho for factors (part 2) |
| sieve up to `10⁹` | memory and time | segmented sieve, or a formula / smarter counting |
| only a few small queries | building a sieve of `10⁷` costs more than the queries | trial division |
| multiplicative functions (φ, μ, d) for every `x ≤ n` | separate passes | compute them inside the linear sieve |

## 9. Pitfalls

- `vector<bool>` / `bool[]` of size `10⁸` is fine as bits (12.5 MB) but `int[]` of the same size is 400 MB.
- `i * i` overflow in the outer loop condition when `n` is near `2³¹`.
- Forgetting that 0 and 1 are not prime.
- Segmented sieve marking the prime `p` itself as composite when `p` lies inside `[L, R]` — start at `max(p², …)`.

## 10. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sieve.hpp`](../../../cpp/include/number_theory/sieve.hpp) | [`sieve_test.cpp`](../../../cpp/tests/number_theory/sieve_test.cpp) |
| C# | [`Sieves.cs`](../../../csharp/src/Algorithms/NumberTheory/Sieves.cs) | [`SievesTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/SievesTests.cs) |
| Java | [`Sieves.java`](../../../java/src/main/java/algorithms/numbertheory/Sieves.java) | [`SievesTest.java`](../../../java/src/test/java/algorithms/numbertheory/SievesTest.java) |

Implemented: `is_prime_trial`, `sieve_of_eratosthenes`, `primes_up_to`, `linear_sieve` (primes + smallest prime
factor), `segmented_primes(L, R)`. Tests compare every method with trial division up to `10⁴`, count 78 498 primes below
`10⁶`, and check the window `[10¹², 10¹² + 1000]` number by number.

## 11. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 26A · Almost Prime](https://codeforces.com/problemset/problem/26/A) | 900 | count distinct prime factors with a sieve |
| [LeetCode 204 · Count Primes](https://leetcode.com/problems/count-primes/) | Medium | Eratosthenes |
| [LeetCode 2614 · Prime In Diagonal](https://leetcode.com/problems/prime-in-diagonal/) | Easy | trial division |
| [Codeforces 17A · Noldbach problem](https://codeforces.com/problemset/problem/17/A) | 1000 | primes up to 1000 |
| [Codeforces 776B · Sherlock and his girlfriend](https://codeforces.com/problemset/problem/776/B) | 1200 | colour primes and composites |
| [LeetCode 2523 · Closest Prime Numbers in Range](https://leetcode.com/problems/closest-prime-numbers-in-range/) | Medium | sieve, then scan neighbours |
| [LeetCode 2761 · Prime Pairs With Target Sum](https://leetcode.com/problems/prime-pairs-with-target-sum/) | Medium | sieve + pairs |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1175 · Prime Arrangements](https://leetcode.com/problems/prime-arrangements/) | Easy | [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md) | count primes, factorials modulo `10⁹ + 7` |
| [Codeforces 230B · T-primes](https://codeforces.com/problemset/problem/230/B) | 1300 | [01.02](../../01-core-techniques/02-binary-search/README.md) | `x` is a square of a prime: integer square root + sieve |
| [Codeforces 1766D · Lucky Chains](https://codeforces.com/problemset/problem/1766/D) | 1600 | [03.01](../01-gcd-and-extended-euclid/README.md) | smallest prime factor of `y − x` |

## 12. Exercises

1. Prove that the linear sieve marks every composite exactly once.
2. Count the numbers in `[1, 10⁷]` with exactly 3 divisors.
3. Sieve the **number of distinct prime factors** of every `x ≤ n` in `O(n log log n)`.
4. Why does the segmented sieve need only primes up to `√R`, not up to `R`?

<details>
<summary>Answers</summary>

1. A composite `c` with smallest prime factor `p` is marked from `i = c / p`, because `spf(i) ≥ p` allows the prime `p`.
   From any other `i' = c / p'` with `p' > p`, the loop stops before `p'` since `spf(i') ≤ p < p'`.
2. They are squares of primes: count primes `≤ √10⁷ ≈ 3162` — 446.
3. For every prime `p`, add 1 to all multiples of `p`.
4. A composite `x ≤ R` has a prime factor `≤ √x ≤ √R`, so crossing out multiples of those primes catches it.

</details>

## References

- [cp-algorithms · Sieve of Eratosthenes](https://cp-algorithms.com/algebra/sieve-of-eratosthenes.html)
- [cp-algorithms · Linear sieve](https://cp-algorithms.com/algebra/prime-sieve-linear.html)
- [USACO Guide · Divisibility](https://usaco.guide/gold/divisibility)
