# 09.09 · SOS DP (sum over subsets)

> For every mask, sum a function over all its submasks. The direct double loop costs `3ⁿ`; treating the bits one at a
> time costs `n · 2ⁿ`. After processing bit `b`, `g[mask]` holds the sum over masks that agree with `mask` everywhere
> except possibly in bits `0..b` where they may drop a 1. The same pass over supersets, and its inverse (Möbius),
> answer "how many numbers are submasks / supermasks of x" and power AND / OR convolutions.

---

## 1. The idea

```
g = f
for b in 0..n−1:
    for mask in 0..2ⁿ−1:
        if mask has bit b: g[mask] += g[mask without bit b]           sum over subsets
superset version: if mask lacks bit b: g[mask] += g[mask with bit b]
inverse (Möbius): same loops with −= instead of +=
```

![passes](images/passes.svg)

**Counting with SOS.** Put `freq[x]` = how many array elements equal `x`. Then for each `x`:

| Count | Formula |
|---|---|
| `y` with `x | y = x` (`y ⊆ x`) | `subset_sum(freq)[x]` |
| `y` with `x & y = x` (`y ⊇ x`) | `superset_sum(freq)[x]` |
| `y` with `x & y ≠ 0` | `n − subset_sum(freq)[~x]` |

**Convolutions.** `(f ∗_or g)[m] = Σ_{a | b = m} f[a] g[b]`: transform both by sum over subsets, multiply pointwise,
apply the inverse. AND convolution uses supersets. This is the bitwise analogue of FFT (03.18).

```mermaid
flowchart TD
    A["for every mask: aggregate over submasks / supermasks"] --> B{"n ≤ 15?"}
    B -- yes --> C["submask loops are fine: 3ⁿ"]
    B -- no --> D["SOS: one pass per bit, n·2ⁿ"]
    D --> E["counts of subsets / supersets / intersecting"]
    D --> F["OR / AND convolution: transform, multiply, invert"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| sum over subsets / supersets | `O(n 2ⁿ)` | in place |
| Möbius inverse | `O(n 2ⁿ)` | in place |
| OR / AND convolution | `O(n 2ⁿ)` | `O(2ⁿ)` |
| naive submask enumeration | `O(3ⁿ)` | — |

`n = 20`: `2 · 10⁷` operations instead of `3.5 · 10⁹`.

## 3. When to use

| Signal | Use |
|---|---|
| values `< 2²⁰`, "how many `y` with `x & y = 0`" | superset / subset sums on frequencies |
| "for each mask, the best value among its submasks" | SOS with `max` instead of `+` |
| counting subsets of an array whose AND / OR is a given value | transform + inclusion–exclusion |
| bitwise OR / AND convolution | transform, multiply, invert |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| XOR convolution | subsets are the wrong structure | Walsh–Hadamard transform |
| values up to `10⁹` | `2³⁰` too large | compress, or a binary trie (04.08) |
| only a few masks are queried | full transform is wasted | enumerate submasks of those masks |

## 5. Pitfalls

- Loop order: bits outer, masks inner. Swapping them double-counts.
- Using `max` in Möbius: only invertible operations (`+`) have an inverse transform.
- Complement `~x` must be taken inside `n` bits: `(2ⁿ − 1) ^ x`.
- Overflow in convolutions: reduce modulo after each product.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sos_dp.hpp`](../../../cpp/include/dynamic_programming/sos_dp.hpp) | [`sos_dp_test.cpp`](../../../cpp/tests/dynamic_programming/sos_dp_test.cpp) |
| C# | [`SosDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/SosDp.cs) | [`SosDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/SosDpTests.cs) |
| Java | [`SosDp.java`](../../../java/src/main/java/algorithms/dp/SosDp.java) | [`SosDpTest.java`](../../../java/src/test/java/algorithms/dp/SosDpTest.java) |

Implemented: `sum_over_subsets`, `sum_over_supersets`, `subset_mobius` and `bit_problem` (subset, superset and
intersecting counts per element). Tests compare with direct submask sums and pairwise counts.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1654 · SOS Bit Problem](https://cses.fi/problemset/task/1654) | Bitwise Operations | the three counts |
| [Codeforces 165E · Compatible Numbers](https://codeforces.com/problemset/problem/165/E) | 2200 | SOS storing a witness |
| [Codeforces 383E · Vowels](https://codeforces.com/problemset/problem/383/E) | 2700 | count words hitting a set |
| [Codeforces 1208F · Bits And Pieces](https://codeforces.com/problemset/problem/1208/F) | 2600 | two largest indices per superset |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 449D · Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) | 2400 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md), [03.10](../../03-math/10-inclusion-exclusion/README.md) | supersets, then inclusion–exclusion over bits |
| [Library Checker bitwise_and_convolution · Bitwise And Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | convolution | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | superset transform, multiply, invert |

## 8. Exercises

1. For `f = [3, 1, 4, 1, 5, 9, 2, 6]`, compute `g[011]` by hand.
2. Why must the bit loop be the outer loop?
3. How do you count pairs `(i, j)` with `a_i & a_j = 0`?
4. Give the steps of an OR convolution.

<details>
<summary>Answers</summary>

1. Submasks of `011`: `000, 001, 010, 011` → `3 + 1 + 4 + 1 = 9`.
2. Each pass adds the "bit `b` dropped" contribution exactly once; with masks outer, a mask's value would be read
   before its own submasks are complete, and the same submask would be added along several paths.
3. For each `x`, the partners are submasks of `~x`: `Σ_x sub[(2ⁿ − 1) ^ a_x]`, minus pairs of an element with itself
   when `a_x = 0`, divided by 2 for unordered pairs.
4. `F = SOS(f)`, `G = SOS(g)`, `H[m] = F[m] · G[m]`, `h = Möbius(H)`.

</details>

## References

- [Codeforces · SOS Dynamic Programming [Tutorial]](https://codeforces.com/blog/entry/45223)
- [cp-algorithms · Submask enumeration](https://cp-algorithms.com/algebra/all-submasks.html)
- [USACO Guide · Sum over Subsets DP](https://usaco.guide/plat/dp-sos)
