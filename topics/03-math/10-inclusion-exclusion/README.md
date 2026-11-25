# 03.10 · Inclusion–exclusion

> Counting elements that have **at least one** of several properties is hard directly but easy for intersections. The
> inclusion–exclusion principle adds the single sets, subtracts the pairs, adds the triples, and so on. It counts
> multiples, coprime numbers, derangements, surjections, and it is the idea behind the Möbius function (03.11).

---

## 1. The idea

For sets `A₁, …, Aₖ`:

```
|A₁ ∪ … ∪ Aₖ| = Σ|Aᵢ| − Σ|Aᵢ ∩ Aⱼ| + Σ|Aᵢ ∩ Aⱼ ∩ Aₗ| − … + (−1)^(k+1) |A₁ ∩ … ∩ Aₖ|
```

An element that lies in exactly `t ≥ 1` of the sets is counted `C(t,1) − C(t,2) + C(t,3) − … = 1` time, which proves the
formula. Equivalently, the number of elements in **none** of the sets is `Σ_{S ⊆ {1..k}} (−1)^|S| · |∩_{i∈S} Aᵢ|`
(with the empty intersection being everything).

![venn](images/venn-2-3-5.svg)

## 2. Standard applications

| Problem | Sets `Aᵢ` | Intersection |
|---|---|---|
| numbers `≤ n` divisible by at least one of `d₁ … dₖ` | multiples of `dᵢ` | multiples of `lcm` of the chosen `dᵢ`: `⌊n / lcm⌋` |
| numbers `≤ n` coprime to `x` | multiples of each prime `p | x` | multiples of the product of the chosen primes |
| **derangements** `D(n)` (permutations without fixed points) | permutations fixing `i` | `(n − |S|)!` |
| surjections from `n` items onto `k` boxes | assignments missing box `i` | `(k − |S|)ⁿ` |
| paths avoiding forbidden cells / lattice paths | paths through cell `i` | product of path counts (with binomials, part 3) |

Derangements: `D(n) = Σ_{j=0}^{n} (−1)ʲ · n! / j!`, which also satisfies `D(n) = (n − 1)(D(n − 1) + D(n − 2))` and
`D(n) / n! → 1/e`.

```mermaid
flowchart TD
    A["k properties, count elements with none / at least one"] --> B["for every subset S of the properties"]
    B --> C["count elements with all properties in S<br/>(usually easy: product, lcm, power)"]
    C --> D["add with sign (−1)^|S|"]
    D --> B
    B -- "2^k subsets done" --> E["answer"]
```

Subsets are enumerated as bitmasks (01.10), so `k ≤ 20` is comfortable. When the intersections depend only on `|S|`, the
sum collapses to `k + 1` terms with binomial coefficients.

## 3. Complexity

| Form | Cost |
|---|---|
| general, `k` sets | `O(2ᵏ · cost of one intersection)` |
| intersections depend only on the size `|S|` | `O(k)` terms |
| coprime count up to `n` for `x ≤ 10¹⁸` | at most `2¹⁵` subsets (a number below `10¹⁸` has ≤ 15 distinct primes) |

## 4. When to use

| Signal | Use |
|---|---|
| "at least one of", "none of" with few conditions | inclusion–exclusion over the conditions |
| counting multiples / coprimes for a handful of primes | over the prime factors |
| "no element in its original position" | derangements |
| "every box non-empty" | surjection formula |
| overcounting that is easy to describe for intersections | inclusion–exclusion |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `k ≥ 25` independent conditions | `2ᵏ` subsets | look for structure (Möbius over divisors, DP over conditions) |
| conditions are divisibility by all numbers up to `n` | too many sets | Möbius inversion (03.11) |
| counting with a simple complement | inclusion–exclusion is overkill | total − complement |
| sums of `lcm` over subsets overflow | huge `lcm` | stop when `lcm > n` (the count is 0) |

## 6. Pitfalls

- Wrong sign: the empty set has sign `+`, single sets `−` when counting "none of", `+` when counting "at least one".
- `lcm` overflow — cap it as soon as it exceeds `n`, as the implementation does.
- Duplicated divisors (`{2, 2}`) are harmless but waste time; deduplicate first.
- Counting `0` as a multiple when the range starts at 1.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`inclusion_exclusion.hpp`](../../../cpp/include/number_theory/inclusion_exclusion.hpp) | [`inclusion_exclusion_test.cpp`](../../../cpp/tests/number_theory/inclusion_exclusion_test.cpp) |
| C# | [`InclusionExclusion.cs`](../../../csharp/src/Algorithms/NumberTheory/InclusionExclusion.cs) | [`InclusionExclusionTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/InclusionExclusionTests.cs) |
| Java | [`InclusionExclusion.java`](../../../java/src/main/java/algorithms/numbertheory/InclusionExclusion.java) | [`InclusionExclusionTest.java`](../../../java/src/test/java/algorithms/numbertheory/InclusionExclusionTest.java) |

Implemented: `count_divisible_by_any` (lcm capped at `n`), `count_coprime_up_to`, `derangements` (exact up to `n = 20`).
Tests compare with direct counting on 300 random instances, every `x ≤ 80`, and all permutations of up to 8 elements.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2185 · Prime Multiples](https://cses.fi/problemset/task/2185) | Mathematics | `k ≤ 20` primes, `n ≤ 10¹⁸` |
| [Codeforces 888D · Almost Identity Permutations](https://codeforces.com/problemset/problem/888/D) | 1600 | derangements of at most 4 elements |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1207D · Number Of Permutations](https://codeforces.com/problemset/problem/1207/D) | 1800 | [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md), [01.01](../../01-core-techniques/01-sorting/README.md) | bad = sorted by first + by second − by both |
| [Codeforces 1750D · Count GCD](https://codeforces.com/problemset/problem/1750/D) | 1800 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.03](../03-factorization-and-divisors/README.md) | coprime count up to `m / bᵢ` against `bᵢ₋₁ / bᵢ` |
| [Codeforces 547C · Mike and Foam](https://codeforces.com/problemset/problem/547/C) | 2300 | [03.03](../03-factorization-and-divisors/README.md) | inclusion–exclusion over square-free divisors of each value |

## 9. Exercises

1. Count integers in `[1, 10⁹]` that are not divisible by 2, 3, 5 or 7.
2. Count surjections from 5 balls onto 3 boxes.
3. Count permutations of `1 … n` in which no `i` is followed immediately by `i + 1`.
4. Prove `D(n) = (n − 1)(D(n − 1) + D(n − 2))`.

<details>
<summary>Answers</summary>

1. `10⁹ − count_divisible_by_any(10⁹, {2, 3, 5, 7})` = **228 571 428** (16 subset terms `± ⌊10⁹ / product⌋`), close to
   `10⁹ · (1/2)(2/3)(4/5)(6/7)`.
2. `3⁵ − 3 · 2⁵ + 3 · 1⁵ = 150`.
3. `Σ_j (−1)ʲ C(n − 1, j) (n − j)!` — glue each forbidden pair into a block.
4. Element `n` goes to position `k ≠ n` (`n − 1` choices); either `k` goes to position `n` (`D(n − 2)` ways for the
   rest) or it does not (`D(n − 1)` ways, treating position `n` as `k`'s forbidden spot).

</details>

## References

- [cp-algorithms · Inclusion–exclusion principle](https://cp-algorithms.com/combinatorics/inclusion-exclusion.html)
- [USACO Guide · Inclusion-Exclusion](https://usaco.guide/plat/PIE)
