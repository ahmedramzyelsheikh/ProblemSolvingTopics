# 03.14 · Burnside's lemma

> "Count the colourings, where two colourings that are rotations (or reflections) of each other are the same." Counting
> the distinct objects directly is painful, because some colourings have many symmetric copies and some have few.
> Burnside's lemma replaces that with an average: the number of distinct objects equals the average number of
> colourings that a symmetry leaves unchanged.

---

## 1. The idea

Let a finite group `G` of symmetries act on a set `X` of colourings. Two colourings are the same object when some
symmetry maps one to the other (they lie in the same **orbit**). Then

```
number of orbits = (1 / |G|) · Σ_{g ∈ G} |Fix(g)|,     Fix(g) = colourings left unchanged by g
```

Why: count the pairs `(g, x)` with `g(x) = x` in two ways. Per colouring, `x` is fixed by `|G| / |orbit(x)|`
symmetries (orbit–stabiliser), so each orbit contributes exactly `|G|` pairs.

![orbits](images/necklace-orbits.svg)

A symmetry splits the positions into **cycles**; a colouring is fixed exactly when each cycle is single-coloured, so
`|Fix(g)| = k^(number of cycles of g)` for `k` colours.

![burnside](images/burnside-rotations.svg)

## 2. Standard groups

| Objects | Group | Cycles of each symmetry | Result |
|---|---|---|---|
| **necklaces**, `n` beads, rotations only | `n` rotations | rotation by `r` has `gcd(r, n)` cycles | `(1/n) Σ_{d|n} φ(d) · k^(n/d)` |
| **bracelets**, rotations and reflections | `2n` symmetries | odd `n`: each reflection has `(n + 1)/2`; even `n`: half have `n/2`, half `n/2 + 1` | `(necklace sum + reflection sum) / 2n` |
| `n × n` grid up to rotation | 4 rotations | `n²`, `⌈n²/4⌉`, `⌈n²/2⌉`, `⌈n²/4⌉` | `(k^(n²) + 2k^⌈n²/4⌉ + k^⌈n²/2⌉) / 4` |
| strings up to reversal | 2 symmetries | `n` and `⌈n/2⌉` | `(kⁿ + k^⌈n/2⌉) / 2` |

The necklace formula groups the rotations by `d = n / gcd(r, n)`: exactly `φ(d)` rotations (03.05) have
`n / d` cycles, so only the divisors of `n` (03.03) are visited.

```mermaid
flowchart TD
    A["objects equal up to symmetry"] --> B["list the symmetry group G"]
    B --> C["for each g (or each class of g): count its cycles c(g)"]
    C --> D["Fix(g) = k^c(g), or count fixed objects directly"]
    D --> E["answer = Σ Fix(g) / |G|"]
    E --> F["modulo p: multiply by inverse of |G| (03.04)"]
```

**Pólya's enumeration** is the same lemma with the cycle structure kept symbolic, so you can also count colourings with
a prescribed number of beads of each colour.

## 3. Complexity

| Case | Cost |
|---|---|
| necklaces / bracelets | `O(√n)` divisors + `O(log n)` per power |
| grid rotations | 4 terms, `O(log)` each |
| general group of size `|G|` acting on `m` positions | `O(|G| · m)` to find the cycles |

## 4. When to use

| Signal | Use |
|---|---|
| "rotations / reflections are considered the same" | Burnside over that group |
| necklaces, bracelets, cubes, grids, symmetric strings | standard groups above |
| counting "distinct up to some transformation" | orbits of a group action |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the "symmetries" do not form a group (not closed under composition) | the lemma does not apply | find the generated group, or count canonical forms |
| objects with extra constraints (no two adjacent beads equal) | `Fix(g)` is no longer `k^cycles` | count fixed objects per `g` with a recurrence on the cycle |
| tiny `n` | Burnside is overkill | canonical form (minimum rotation) + a set |
| `|G|` not invertible modulo `p` (`p` divides `|G|`) | no inverse | compute exactly or with a larger modulus |

## 6. Pitfalls

- Forgetting the identity symmetry (it fixes everything).
- Bracelets with even `n` have two kinds of reflections (through beads and through edges).
- Dividing modulo `p` needs the inverse of `|G|`; `n` itself may be up to `10⁹`, so use `n mod p`.
- Including symmetries the problem does not allow (reflections when only rotations are allowed).

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`burnside.hpp`](../../../cpp/include/math/burnside.hpp) | [`burnside_test.cpp`](../../../cpp/tests/math/burnside_test.cpp) |
| C# | [`Burnside.cs`](../../../csharp/src/Algorithms/Mathematics/Burnside.cs) | [`BurnsideTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/BurnsideTests.cs) |
| Java | [`Burnside.java`](../../../java/src/main/java/algorithms/mathematics/Burnside.java) | [`BurnsideTest.java`](../../../java/src/test/java/algorithms/mathematics/BurnsideTest.java) |

Implemented: `count_necklaces` and `count_bracelets` modulo a prime, reusing `divisors` (03.03), `euler_phi` (03.05)
and `mod_pow` (03.04). Tests enumerate every colouring for `n ≤ 7` and up to 4 colours and count orbits by canonical
form.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2209 · Counting Necklaces](https://cses.fi/problemset/task/2209) | Mathematics | rotations, `Σ k^gcd(r, n)` |
| [CSES 2210 · Counting Grids](https://cses.fi/problemset/task/2210) | Mathematics | four rotations of an `n × n` grid |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1065E · Side Transmutations](https://codeforces.com/problemset/problem/1065/E) | 2300 | [03.04](../04-binary-exponentiation-and-modular-inverse/README.md) | orbits under swapping symmetric blocks, modular powers |

## 9. Exercises

1. How many necklaces of 6 beads in 3 colours are there (rotations only)?
2. How many bracelets of 6 beads in 3 colours?
3. How many `2 × 2` grids with 2 colours are there up to rotation?
4. Why does the necklace formula only need the divisors of `n`?

<details>
<summary>Answers</summary>

1. `(3⁶ + 3³ + 2 · 3² + 2 · 3) / 6 = (729 + 27 + 18 + 6) / 6 = 130`.
2. Rotations give 780; the 6 reflections give `3 · 3³ + 3 · 3⁴ = 324`; `(780 + 324) / 12 = 92`.
3. Rotations by 0°, 90°, 180°, 270° fix `16, 2, 4, 2` grids: `24 / 4 = 6`.
4. The rotation by `r` has `gcd(r, n)` cycles, and `gcd(r, n)` is always a divisor of `n`; exactly `φ(n / g)` values of
   `r` give `gcd = g`.

</details>

## References

- [cp-algorithms · Burnside's lemma / Pólya enumeration theorem](https://cp-algorithms.com/combinatorics/burnside.html)
- [Wikipedia · Burnside's lemma](https://en.wikipedia.org/wiki/Burnside%27s_lemma)
- [Wikipedia · Necklace (combinatorics)](https://en.wikipedia.org/wiki/Necklace_(combinatorics))
