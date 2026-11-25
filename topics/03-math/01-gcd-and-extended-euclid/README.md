# 03.01 · GCD, LCM and the extended Euclidean algorithm

> The greatest common divisor is the oldest algorithm still in daily use, and the extended version is the key that opens
> modular inverses, linear Diophantine equations and the Chinese remainder theorem. This topic proves why Euclid's
> algorithm is correct and fast, derives Bézout coefficients, and solves `a·x + b·y = c` completely.

---

## 1. The idea

`gcd(a, b)` is the largest integer dividing both. Euclid's observation: any common divisor of `a` and `b` also divides
`a − q·b`, so `gcd(a, b) = gcd(b, a mod b)`, and `gcd(a, 0) = |a|`.

![euclid squares](images/euclid-squares.svg)

**Speed.** Every two steps the larger number at least halves (if `b ≤ a/2` then `a mod b < b ≤ a/2`; otherwise
`a mod b = a − b < a/2`), so Euclid takes `O(log min(a, b))` steps. The worst case is consecutive Fibonacci numbers.

**LCM.** `lcm(a, b) = a / gcd(a, b) · b` — divide **first**, or `a · b` overflows long before the lcm does. The lcm of
many numbers grows quickly; check for overflow (the implementation throws instead of wrapping).

## 2. Extended Euclid and Bézout's identity

For any `a, b` there are integers `x, y` with `a·x + b·y = gcd(a, b)` (Bézout). The iterative algorithm keeps two rows
`(r, x, y)` that always satisfy `a·x + b·y = r`, and creates the next row as "row two above − q · row above", exactly like
the remainders in plain Euclid:

![extended euclid](images/extended-euclid.svg)

```mermaid
flowchart TD
    A["rows (a, 1, 0) and (b, 0, 1)"] --> B{"last r = 0?"}
    B -- no --> C["q = r_prev / r_last"]
    C --> D["new row = prev − q · last<br/>(r, x, y all at once)"]
    D --> B
    B -- yes --> E["the row before holds g = a·x + b·y"]
```

## 3. Linear Diophantine equations

`a·x + b·y = c` has integer solutions **iff** `g = gcd(a, b)` divides `c`. From Bézout `a·x₀ + b·y₀ = g`, multiply by
`c / g` to get one solution; all solutions are

```
x = x₀·(c/g) + t·(b/g),   y = y₀·(c/g) − t·(a/g),   t ∈ ℤ
```

To find solutions in a range (`x ≥ 0`, smallest positive `x`, …) shift `t` with floor/ceil divisions (00.02).
Special case: `a = b = 0` has solutions only when `c = 0`.

| Application | Equation |
|---|---|
| modular inverse of `a` mod `m` (03.04) | `a·x + m·y = 1` |
| measure exactly `c` litres with jugs of `a` and `b` | `a·x + b·y = c`, `c ≤ max(a, b)` |
| meeting time of two periodic events | `p₁·k₁ − p₂·k₂ = offset` |
| merging congruences (03.06) | `m₁·k ≡ r₂ − r₁ (mod m₂)` |

## 4. Complexity

| Operation | Cost |
|---|---|
| `gcd(a, b)`, extended gcd | `O(log min(a, b))` |
| gcd of `n` numbers | `O(n + log max)` in total (the gcd only shrinks) |
| lcm of two numbers | `O(log)` |

## 5. When to use

| Signal | Use |
|---|---|
| "largest common block / period / step" | gcd |
| "when do two cycles align", "smallest common multiple" | lcm |
| reachable values of `a·x + b·y` | multiples of `gcd(a, b)` (Bézout) |
| an inverse modulo a number that might not be prime | extended Euclid |
| "can we make all elements equal by adding / subtracting k" | gcd of the differences |
| gcd of a whole array, or of `a[i] + x` for many `x` | `gcd(a₁ + x, a₂ − a₁, a₃ − a₁, …)` |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| gcd of every subarray / many range queries | recomputing is `O(n²)` | sparse table (gcd is idempotent, phase 7) or the "few distinct gcds per right end" trick |
| inverse modulo a **prime** | extended Euclid works, but Fermat is shorter | `a^(p−2) mod p` (03.04) |
| lcm of many numbers that overflows | the exact value is astronomically large | keep it as a prime factorisation (03.03), or reduce modulo `p` from the factorisation |
| `gcd(INT_MIN, 0)` with `abs` | `abs(LLONG_MIN)` overflows | avoid the minimum value or use unsigned arithmetic |

## 7. Pitfalls

- `a * b / gcd(a, b)` overflows; use `a / gcd(a, b) * b`.
- Negative inputs: C++ `%` keeps the sign of the dividend; normalise with `abs` (this repo returns a non-negative gcd and
  Bézout coefficients that match it).
- `std::gcd` (C++17), `BigInteger.gcd` (Java) and `BigInteger.GreatestCommonDivisor` (C#) exist — but no library gives
  you the Bézout coefficients.
- Diophantine solutions blow up: `x₀ · (c / g)` can exceed 64 bits; compute in 128 bits and reduce with the step.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`gcd.hpp`](../../../cpp/include/number_theory/gcd.hpp) | [`gcd_test.cpp`](../../../cpp/tests/number_theory/gcd_test.cpp) |
| C# | [`Gcd.cs`](../../../csharp/src/Algorithms/NumberTheory/Gcd.cs) | [`GcdTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/GcdTests.cs) |
| Java | [`Gcd.java`](../../../java/src/main/java/algorithms/numbertheory/Gcd.java) | [`GcdTest.java`](../../../java/src/test/java/algorithms/numbertheory/GcdTest.java) |

Implemented: `gcd`, `lcm` (overflow-checked), `extended_gcd`, `solve_linear_diophantine` (one solution plus the step of
the general solution). Tests compare with the library gcd on 2000 random pairs, check `a·x + b·y = g` on 2000 pairs, and
decide solvability of 1000 random equations by brute force over a box of `401 × 401` candidates.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1979 · Find Greatest Common Divisor of Array](https://leetcode.com/problems/find-greatest-common-divisor-of-array/) | Easy | gcd of two numbers |
| [Codeforces 2063A · Minimal Coprime](https://codeforces.com/problemset/problem/2063/A) | 800 | consecutive numbers are coprime |
| [LeetCode 914 · X of a Kind in a Deck of Cards](https://leetcode.com/problems/x-of-a-kind-in-a-deck-of-cards/) | Easy | gcd of the counts |
| [LeetCode 1071 · Greatest Common Divisor of Strings](https://leetcode.com/problems/greatest-common-divisor-of-strings/) | Easy | gcd of lengths |
| [Codeforces 678C · Joty and Chocolate](https://codeforces.com/problemset/problem/678/C) | 1600 | multiples of a, b and lcm(a, b) |
| [Codeforces 1458A · Row GCD](https://codeforces.com/problemset/problem/1458/A) | 1600 | gcd of differences |
| [Codeforces 633A · Ebony and Ivory](https://codeforces.com/problemset/problem/633/A) | 1100 | `a·x + b·y = c` with `x, y ≥ 0` |
| [LeetCode 365 · Water and Jug Problem](https://leetcode.com/problems/water-and-jug-problem/) | Medium | Bézout |
| [LeetCode 1250 · Check If It Is a Good Array](https://leetcode.com/problems/check-if-it-is-a-good-array/) | Hard | Bézout for many numbers |
| [Codeforces 7C · Line](https://codeforces.com/problemset/problem/7/C) | 1800 | extended Euclid, large coefficients |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 878 · Nth Magical Number](https://leetcode.com/problems/nth-magical-number/) | Hard | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search + inclusion–exclusion with lcm |
| [LeetCode 1201 · Ugly Number III](https://leetcode.com/problems/ugly-number-iii/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search + lcm of three numbers |
| [Codeforces 1342C · Yet Another Counting Problem](https://codeforces.com/problemset/problem/1342/C) | 1600 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | period `a·b` + prefix counts |

## 10. Exercises

1. Prove that Euclid's algorithm on `(F(k+1), F(k))` takes exactly `k − 1` steps.
2. Find the smallest non-negative `x` among the solutions of `a·x + b·y = c`.
3. Show that `gcd(a₁ + x, …, aₙ + x) = gcd(a₁ + x, a₂ − a₁, …, aₙ − a₁)`.
4. Count `x ∈ [1, n]` divisible by `a` or `b`.

<details>
<summary>Answers</summary>

1. `F(k+1) mod F(k) = F(k−1)`: each step moves one index down until `(F(2), F(1)) = (1, 1)`.
2. With `step = |b / g|`: `x = ((x₀·(c/g)) mod step + step) mod step` (when `b ≠ 0`).
3. Subtracting one argument of a gcd from another does not change the gcd; `(aᵢ + x) − (a₁ + x) = aᵢ − a₁`.
4. `n/a + n/b − n/lcm(a, b)` (inclusion–exclusion, more in phase 3 part 2).

</details>

## References

- [cp-algorithms · Euclidean algorithm](https://cp-algorithms.com/algebra/euclid-algorithm.html)
- [cp-algorithms · Extended Euclidean algorithm](https://cp-algorithms.com/algebra/extended-euclid-algorithm.html)
- [cp-algorithms · Linear Diophantine equations](https://cp-algorithms.com/algebra/linear-diophantine-equation.html)
- CLRS, chapter 31.2
