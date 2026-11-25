# 03.18 · FFT and NTT

> Multiplying two polynomials of degree `n` naively costs `O(n²)`. The fast Fourier transform does it in
> `O(n log n)` by evaluating both at the `n`-th roots of unity, multiplying pointwise, and interpolating back. The
> number-theoretic transform (NTT) does the same with roots of unity modulo a prime, so the result is exact. Any
> "sum over `i + j = k`" — counting pairs with a given sum, string matching with wildcards, big-number products — is a
> convolution.

---

## 1. The idea

The **convolution** of `a` and `b` is `c[k] = Σ_{i + j = k} a[i] · b[j]`: exactly the coefficients of `A(x) · B(x)`.

1. Pad both to a power of two `n ≥ |a| + |b| − 1`.
2. **Evaluate** both at `1, ω, ω², …, ωⁿ⁻¹` where `ω` is a primitive `n`-th root of unity.
3. Multiply the values pointwise: `C(ωʲ) = A(ωʲ) · B(ωʲ)`.
4. **Interpolate**: the inverse transform is the same transform with `ω⁻¹`, divided by `n`.

![evaluation](images/evaluation-mod-97.svg)

Evaluation is fast because of divide and conquer: `A(x) = A_even(x²) + x · A_odd(x²)`, and the squares of the `n`-th
roots are the `n/2`-th roots, so both halves are transforms of half the size. The iterative version first permutes
the input into **bit-reversed** order, then runs `log₂ n` stages of butterflies.

![butterfly](images/butterfly-8.svg)

| Transform | Roots | Exact? | Use |
|---|---|---|---|
| **FFT** | complex `e^(2πi/n)` in `double` | rounding error; safe while results stay below ~`10¹⁵` | integer products with small values |
| **NTT** | `g^((p − 1)/n) mod p`, e.g. `p = 998244353 = 119 · 2²³ + 1`, `g = 3` (03.09) | yes, modulo `p` | answers "modulo 998244353" |
| NTT + CRT | three NTT primes, combine with CRT (03.06) | yes, any modulus up to ~`10¹⁸` results | "modulo 10⁹ + 7" convolutions |

```mermaid
flowchart TD
    A["sum over i + j = k (or i − j = k)"] --> B["build two coefficient arrays"]
    B --> C{"modulus"}
    C -- "998244353 (or another NTT prime)" --> D["NTT"]
    C -- "none, values small" --> E["FFT with doubles, round"]
    C -- "10⁹ + 7 or large exact values" --> F["three NTTs + CRT, or split FFT"]
    D --> G["read c[k]"]
    E --> G
    F --> G
```

**Common reductions.**

| Question | Arrays |
|---|---|
| number of pairs with `aᵢ + bⱼ = s` | frequency arrays of `a` and `b`; `c[s]` |
| differences `aᵢ − bⱼ = d` | reverse one frequency array |
| matching a pattern with wildcards | `Σ (pᵢ − tᵢ₊ⱼ)² pᵢ tᵢ₊ⱼ` expands into three convolutions |
| big-integer multiplication | digits as coefficients, then carry |
| `k`-fold sums | repeated squaring of the polynomial |

## 2. Complexity

| Method | Cost |
|---|---|
| naive convolution | `O(|a| · |b|)` |
| FFT / NTT | `O(n log n)`, `n` = padded size |
| NTT size limit for 998244353 | `n ≤ 2²³ ≈ 8.4 · 10⁶` |

## 3. When to use

| Signal | Use |
|---|---|
| arrays of length `≥ ~10⁴` and a formula `Σ_{i+j=k}` | convolution |
| "count pairs with sum / difference `s`" for all `s` at once | frequency convolution |
| string matching with mismatches or wildcards | correlation via FFT |
| polynomial products modulo 998244353 | NTT |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| small inputs (`|a| · |b| ≤ ~10⁷`) | overhead and precision risk | naive `O(nm)` |
| results larger than ~`10¹⁵` with doubles | rounding errors | NTT with CRT, or split values into 15-bit halves |
| only one coefficient `c[k]` needed | the full transform is wasted | compute that sum directly in `O(n)` |
| exact string matching without wildcards | FFT is overkill | prefix function / hashing (Phase 7) |

## 5. Pitfalls

- Padding must cover `|a| + |b| − 1`, not `max(|a|, |b|)`, or the result wraps around (cyclic convolution).
- Round FFT results with `llround`, never truncate.
- NTT inputs must be reduced into `[0, p)` first, including negative values.
- The inverse transform needs the inverse root **and** the division by `n`.
- For 998244353 the length must divide `2²³`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`fft.hpp`](../../../cpp/include/math/fft.hpp) | [`fft_test.cpp`](../../../cpp/tests/math/fft_test.cpp) |
| C# | [`Convolution.cs`](../../../csharp/src/Algorithms/Mathematics/Convolution.cs) | [`ConvolutionTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/ConvolutionTests.cs) |
| Java | [`Convolution.java`](../../../java/src/main/java/algorithms/mathematics/Convolution.java) | [`ConvolutionTest.java`](../../../java/src/test/java/algorithms/mathematics/ConvolutionTest.java) |

Implemented: iterative `multiply_fft` (complex doubles, rounded) and `multiply_ntt` (modulo 998244353, `g = 3`). Tests
compare both with the naive product on 200 random pairs of length up to 300 and multiply two arrays of 200 000 ones.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker convolution_mod · Convolution](https://judge.yosupo.jp/problem/convolution_mod) | convolution | NTT modulo 998244353 |
| [CSES 2111 · Apples and Bananas](https://cses.fi/problemset/task/2111) | Advanced Techniques | pairs with each sum, frequency convolution |
| [CSES 2112 · One Bit Positions](https://cses.fi/problemset/task/2112) | Advanced Techniques | correlation of the string with itself |
| [CSES 2113 · Signal Processing](https://cses.fi/problemset/task/2113) | Advanced Techniques | reversed convolution |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker convolution_mod_1000000007 · Convolution (Mod 1,000,000,007)](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | convolution | [03.06](../06-chinese-remainder-theorem/README.md) | three NTT primes combined with CRT |
| [Codeforces 993E · Nikita and Order Statistics](https://codeforces.com/problemset/problem/993/E) | 2300 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | counts of prefix sums convolved with their reverse |
| [Codeforces 528D · Fuzzy Search](https://codeforces.com/problemset/problem/528/D) | 2500 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | difference array marks per letter, one convolution per letter |
| [Library Checker stirling_number_of_the_second_kind · Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | enumerative_combinatorics | [03.12](../12-binomial-coefficients-and-lucas/README.md), [03.13](../13-catalan-and-stirling-numbers/README.md) | `S(n, k) = Σ (−1)ʲ/j! · (k − j)ⁿ/(k − j)!` as one convolution |

## 8. Exercises

1. `A = {1, 2, 3}` and `B = {2, 4}`. How many pairs `(a, b)` have `a + b = 5`? Which convolution answers this for every
   sum at once?
2. Why does FFT with doubles fail for 10⁶ values up to 10⁹ each?
3. What padded size do you need to multiply a polynomial of degree 999 by one of degree 1999?
4. Why is 998244353 a good NTT prime?

<details>
<summary>Answers</summary>

1. Two (`1 + 4` and `3 + 2`). Convolve the frequency arrays `[0, 1, 1, 1]` and `[0, 0, 1, 0, 1]`; coefficient 5 is 2.
2. Coefficients reach `10⁶ · 10¹⁸ = 10²⁴`, far beyond the 53-bit mantissa of a double.
3. The product has `1000 + 2000 − 1 = 2999` coefficients, so `4096`.
4. `998244353 − 1 = 119 · 2²³`, so roots of unity of every power-of-two order up to `2²³` exist, and 3 is a primitive
   root (03.09).

</details>

## References

- [cp-algorithms · Fast Fourier transform](https://cp-algorithms.com/algebra/fft.html)
- [Codeforces · [Tutorial] FFT (-is-this-fft-)](https://codeforces.com/blog/entry/111371)
