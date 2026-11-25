# Phase 3 · Math

Number theory, combinatorics, probability and linear algebra for counting and "modulo 10⁹ + 7" problems.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [GCD, LCM and the extended Euclidean algorithm](01-gcd-and-extended-euclid/README.md) | Bézout coefficients, linear Diophantine equations, overflow-safe lcm |
| 02 | [Primes and sieves](02-primes-and-sieves/README.md) | trial division, Eratosthenes, linear sieve with smallest prime factors, segmented sieve |
| 03 | [Factorisation and divisor functions](03-factorization-and-divisors/README.md) | factorise by trial division or spf; count, sum and list divisors |
| 04 | [Binary exponentiation and modular inverses](04-binary-exponentiation-and-modular-inverse/README.md) | `aᵇ mod m` in `O(log b)`, Fermat and Euclid inverses, the `O(n)` inverse table |
| 05 | [Euler's totient function](05-euler-totient/README.md) | φ by formula and sieve, Euler's theorem, gcd sums |
| 06 | [The Chinese remainder theorem](06-chinese-remainder-theorem/README.md) | merge congruences with any moduli, detect inconsistent systems |
| 07 | [Miller–Rabin and Pollard's rho](07-miller-rabin-and-pollard-rho/README.md) | deterministic primality and factorisation for every 64-bit number |
| 08 | [Discrete logarithm](08-discrete-logarithm/README.md) | solve `aˣ ≡ b (mod m)` in `O(√m)` with baby-step giant-step, any modulus |
| 09 | [Multiplicative order and primitive roots](09-primitive-roots/README.md) | orders, existence and search of primitive roots, roots of unity for NTT |
| 10 | [Inclusion–exclusion](10-inclusion-exclusion/README.md) | count "at least one / none of" properties; multiples, coprimes, derangements |
| 11 | [The Möbius function and Möbius inversion](11-mobius-function/README.md) | count pairs and subsets with gcd 1 over divisors |
| 12 | [Binomial coefficients and Lucas' theorem](12-binomial-coefficients-and-lucas/README.md) | `C(n, k)` by Pascal, factorial tables or Lucas; stars and bars, lattice paths |
| 13 | [Catalan and Stirling numbers](13-catalan-and-stirling-numbers/README.md) | bracket sequences and trees, set partitions, permutations by cycles, Bell numbers |
| 14 | [Burnside's lemma](14-burnside-lemma/README.md) | count necklaces, bracelets and grids up to rotation and reflection |
| 15 | [Probability and expected value](15-probability-and-expected-value/README.md) | linearity of expectation, indicators, expected maxima, answers as `P · Q⁻¹ mod p` |
| 16 | [Matrix exponentiation](16-matrix-exponentiation/README.md) | the `n`-th term of a linear recurrence and walk counts for `n = 10¹⁸` |
| 17 | [Gaussian elimination and the XOR basis](17-gaussian-elimination-and-xor-basis/README.md) | solve systems over reals or modulo `p`, rank, maximum and counted subset XORs |
| 18 | [FFT and NTT](18-fft-and-ntt/README.md) | convolutions in `O(n log n)`: pair sums, polynomial products, wildcard matching |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
