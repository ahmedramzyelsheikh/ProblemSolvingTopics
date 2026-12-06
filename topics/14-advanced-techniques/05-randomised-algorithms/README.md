# 14.05 · Randomised algorithms

> A randomised algorithm flips coins. Either its **running time** is random but its answer is always right (Las Vegas:
> quickselect, treaps, random pivots), or its running time is fixed but the answer is right only with high probability
> (Monte Carlo: Freivalds, hashing, Miller–Rabin). Randomness defeats worst-case inputs written against a fixed
> strategy and often replaces complicated deterministic machinery with a few lines.

---

## 1. The idea

| Technique | Kind | What it buys |
|---|---|---|
| random pivot quickselect / quicksort | Las Vegas | expected `O(n)` / `O(n log n)` on every input |
| Freivalds' matrix check | Monte Carlo, one-sided | verify `A·B = C` in `O(n²)` instead of `O(n³)` |
| random multiset hashing | Monte Carlo | compare multisets of ranges in `O(1)` |
| Fisher–Yates shuffle | exact | a uniformly random permutation in `O(n)` |
| reservoir sampling | exact | `k` uniform items from a stream of unknown length |
| random base hashing, random seeds | defence | anti-hash and anti-quicksort tests stop working |

**Freivalds.** Pick a random 0/1 vector `x` and compare `A(Bx)` with `Cx` — three matrix–vector products. If
`A·B ≠ C`, the difference `D` has a non-zero row, and `Dx = 0` happens with probability at most `1/2`; after `t` rounds
the error probability is `2⁻ᵗ`.

**Multiset hashing.** Give every value `v` an independent random 64-bit key `h(v)`; the hash of a multiset is the sum
of its keys modulo `2⁶⁴`. Two different multisets collide with probability about `2⁻⁶⁴` per comparison. With prefix
sums, any range hash is a difference: "is `a[l, r)` a permutation of `1 … r − l`?" becomes one comparison.

![multiset hash](images/multiset-hash.svg)

**Fisher–Yates.** For `i` from `n − 1` down to `1`, swap `a[i]` with a uniformly random `a[j]`, `j ≤ i`. Every
permutation appears with probability `1 / n!`. (Swapping with a random position in the **whole** array is biased.)

**Reservoir sampling.** Keep the first `k` items; the `i`-th item (0-based) replaces a random slot with probability
`k / (i + 1)`. Every item ends up in the sample with probability `k / n`.

```mermaid
flowchart TD
    A["deterministic solution too slow or attackable?"] --> B{"need the answer exactly?"}
    B -- "yes, randomness only in time" --> C["Las Vegas: random pivots / priorities"]
    B -- "small error is fine" --> D["Monte Carlo: hashing, Freivalds, repeated trials"]
    D --> E["repeat t times: error ≤ 2^−t (one-sided) or majority vote"]
```

## 2. Complexity

| Algorithm | Time | Error |
|---|---|---|
| quickselect | `O(n)` expected | none |
| Freivalds, `t` rounds | `O(t n²)` | `≤ 2⁻ᵗ` when it says "equal" |
| range multiset hash | `O(n)` build, `O(1)` query | `≈ 2⁻⁶⁴` per comparison |
| Fisher–Yates, reservoir sampling | `O(n)` | none (exactly uniform) |

## 3. When to use

| Signal | Use |
|---|---|
| "check whether …" where computing is expensive but checking is cheap | Freivalds-style verification |
| multiset / set equality of many ranges or subtrees | random XOR or sum hashing |
| hackable problems (open hacking phases) | random seeds from the clock |
| `k`-th element without sorting | quickselect |
| sampling uniformly from a stream or shuffling | reservoir sampling, Fisher–Yates |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the answer must be certain and the error is unacceptable | Monte Carlo can be wrong | deterministic algorithms, or Las Vegas versions |
| a fixed seed in an adversarial setting | the attacker can replay it | seed from a high-resolution clock |
| keys from `rand()` (15 bits on some platforms) | collisions are likely | `mt19937_64` |

## 5. Pitfalls

- `rand() % n` with a small `RAND_MAX`, or modulo bias for huge `n`.
- XOR hashing for multisets: a value that appears twice cancels out — use a sum (or XOR only for parity questions).
- Shuffling by swapping each position with a random position anywhere (biased).
- One round of Freivalds is not enough: the error is up to 1/2 per round.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`randomised.hpp`](../../../cpp/include/advanced_techniques/randomised.hpp) | [`randomised_test.cpp`](../../../cpp/tests/advanced_techniques/randomised_test.cpp) |
| C# | [`Randomised.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/Randomised.cs) | [`RandomisedTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/RandomisedTests.cs) |
| Java | [`Randomised.java`](../../../java/src/main/java/algorithms/advancedtechniques/Randomised.java) | [`RandomisedTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/RandomisedTest.java) |

Implemented: `quickselect`, `freivalds`, `RangeMultisetHash` (`same_multiset`, `is_permutation`), Fisher–Yates
`shuffle` and `reservoir_sample`. Tests compare quickselect with sorting, check that Freivalds accepts every true
product and rejects corrupted ones, compare multiset and permutation checks with sorting, and check the uniformity of
shuffles and samples statistically over tens of thousands of trials.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 384 · Shuffle an Array](https://leetcode.com/problems/shuffle-an-array/) | Medium | Fisher–Yates |
| [LeetCode 382 · Linked List Random Node](https://leetcode.com/problems/linked-list-random-node/) | Medium | reservoir sampling with `k = 1` |
| [LeetCode 398 · Random Pick Index](https://leetcode.com/problems/random-pick-index/) | Medium | reservoir sampling over matching indices |
| [LeetCode 470 · Implement Rand10() Using Rand7()](https://leetcode.com/problems/implement-rand10-using-rand7/) | Medium | rejection sampling |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 528 · Random Pick with Weight](https://leetcode.com/problems/random-pick-with-weight/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md), [01.02](../../01-core-techniques/02-binary-search/README.md) | prefix sums of weights, binary search a random point |
| [Codeforces 869E · The Untended Antiquity](https://codeforces.com/problemset/problem/869/E) | 2400 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | random key per rectangle, 2D Fenwick sums decide "same set" |
| [Codeforces 1175F · The Number of Subpermutations](https://codeforces.com/problemset/problem/1175/F) | 2500 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | permutation check of ranges by random XOR keys around every 1 |
| [Codeforces 1746F · Kazaee](https://codeforces.com/problemset/problem/1746/F) | 2800 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | random subsets of values, counts divisible by `k` in Fenwick trees |

## 8. Exercises

1. Check the diagram: why is `a[2, 4) = 3 3` not a permutation even though its length is 2?
2. Why is swapping every position with a uniformly random position in the whole array biased for `n = 3`?
3. How many rounds of Freivalds give an error probability below `10⁻¹⁸`?
4. Why does the reservoir keep each of `n` stream items with probability `k / n`?

<details>
<summary>Answers</summary>

1. Its hash is `902 + 902 = 1804`, but `{1, 2}` hashes to `731 + 158 = 889`.
2. It produces `3³ = 27` equally likely swap sequences, and 27 is not divisible by `3! = 6`, so the 6 permutations
   cannot be equally likely.
3. `2⁻⁶⁰ ≈ 8.7 · 10⁻¹⁹`: 60 rounds.
4. By induction: item `i` enters with probability `k / (i + 1)`, and each later item `j` evicts it with probability
   `(k / (j + 1)) · (1 / k) = 1 / (j + 1)`; the product telescopes to `k / n`.

</details>

## References

- [USACO Guide · Randomness](https://usaco.guide/adv/random)
- [Codeforces · Don't use rand(): a guide to random number generators in C++](https://codeforces.com/blog/entry/61587)
- Motwani, R. and Raghavan, P. · Randomized Algorithms
