# 03.09 · Multiplicative order and primitive roots

> The order of `a` modulo `m` is the length of the cycle `1, a, a², …`. A primitive root is an element whose cycle
> covers every residue coprime to `m`, turning multiplication into addition of exponents. Primitive roots power the
> number-theoretic transform (`3` modulo `998 244 353`), discrete roots, and many cyclic-group arguments.

---

## 1. Multiplicative order

For `gcd(a, m) = 1`, `ord(a)` is the smallest `k > 0` with `aᵏ ≡ 1 (mod m)`. By Euler's theorem (03.05), `ord(a)`
divides `φ(m)`. To compute it, start from `φ(m)` and, for each prime `p` of `φ(m)`, divide by `p` while `a^(order/p) ≡ 1`
— at most `O(log m)` modular powers.

## 2. Primitive roots

`g` is a primitive root modulo `m` when `ord(g) = φ(m)`, i.e. the powers of `g` list all residues coprime to `m`:

![powers mod 7](images/powers-mod-7.svg)

**When they exist:** exactly for `m = 1, 2, 4, pᵏ, 2pᵏ` (odd prime `p`). For example 8 and 15 have none.

**Finding one:** factor `φ(m) = Π qᵢ^eᵢ`, then try `g = 2, 3, …`: `g` is a primitive root iff `g^(φ(m)/qᵢ) ≢ 1` for every
prime `qᵢ`. Primitive roots are dense (there are `φ(φ(m))` of them), so the smallest is tiny in practice: 5 for
`10⁹ + 7`, 3 for `998 244 353`.

```mermaid
flowchart TD
    A["m"] --> B{"m ∈ {1, 2, 4, p^k, 2p^k}?"}
    B -- no --> C["no primitive root"]
    B -- yes --> D["φ = φ(m), primes q of φ"]
    D --> E["g = 2, 3, …"]
    E --> F{"gcd(g, m) = 1 and<br/>g^(φ/q) ≠ 1 for every q?"}
    F -- yes --> G["g is a primitive root"]
    F -- no --> E
```

## 3. Uses

| Use | Why it works |
|---|---|
| **NTT** modulo `998 244 353 = 119 · 2²³ + 1` (phase 3 part 3) | `g = 3` has order `p − 1`, so `g^((p−1)/2ᵏ)` is a `2ᵏ`-th root of unity |
| **discrete roots** `xᵏ ≡ b (mod p)` | write `x = g^y`, `b = g^t` (discrete log, 03.08): solve `k·y ≡ t (mod p − 1)` (03.01) |
| **index calculus / logs** | every coprime residue is `gⁱ`, multiplication becomes addition of indices |
| **counting `k`-th power residues** | there are `(p − 1) / gcd(k, p − 1)` of them |

## 4. Complexity

| Operation | Cost |
|---|---|
| order of `a` | factor `φ(m)` + `O(ω · log m)` powers |
| smallest primitive root | factor `φ(m)` + a few candidates × `ω(φ(m))` powers |

## 5. When to use

| Signal | Use |
|---|---|
| "cycle length of `x → a·x mod m`" | multiplicative order |
| roots of unity modulo a prime, NTT | primitive root |
| solve `xᵏ ≡ b (mod p)` | primitive root + discrete log |
| "how many residues are `k`-th powers" | cyclic group structure |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| modulus without primitive roots (8, 12, 15, …) | the group is not cyclic | CRT into prime powers, handle `2ᵏ` separately |
| only need `ord(a)` for tiny `m` | factorising is overkill | iterate powers |
| NTT with a different prime | `g` changes | recompute the primitive root for that prime |

## 7. Pitfalls

- Testing `g^(φ/q)` for **all** divisors of `φ` instead of only the prime ones (slow) — prime divisors suffice.
- Forgetting the existence condition and searching forever.
- Using `g` with `gcd(g, m) > 1` for prime-power moduli.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`primitive_root.hpp`](../../../cpp/include/number_theory/primitive_root.hpp) | [`primitive_root_test.cpp`](../../../cpp/tests/number_theory/primitive_root_test.cpp) |
| C# | [`PrimitiveRoots.cs`](../../../csharp/src/Algorithms/NumberTheory/PrimitiveRoots.cs) | [`PrimitiveRootsTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/PrimitiveRootsTests.cs) |
| Java | [`PrimitiveRoots.java`](../../../java/src/main/java/algorithms/numbertheory/PrimitiveRoots.java) | [`PrimitiveRootsTest.java`](../../../java/src/test/java/algorithms/numbertheory/PrimitiveRootsTest.java) |

Implemented: `multiplicative_order`, `has_primitive_root`, `primitive_root` (the smallest one). Tests compute the order
of every coprime `a < m ≤ 300` by iteration and the smallest primitive root of every `m ≤ 400–500` by listing powers,
and check the known roots 3 (mod `998 244 353`) and 5 (mod `10⁹ + 7`).

## 9. Practice problems

The standard practice problem is on [Library Checker](https://judge.yosupo.jp/); contest problems use primitive roots
inside NTT and discrete-root tasks that come later.

### Pure

On small moduli the topic is a direct application of the code above; the practice problem needs a 64-bit factorisation.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker primitive_root · Primitive Root](https://judge.yosupo.jp/problem/primitive_root) | number_theory | [03.07](../07-miller-rabin-and-pollard-rho/README.md) | factor `p − 1` for primes up to `10¹⁸`, then test candidates |

## 10. Exercises

1. List all primitive roots modulo 11.
2. Prove that `ord(a)` divides `φ(m)`.
3. Show that 8 has no primitive root.

<details>
<summary>Answers</summary>

1. `2, 6, 7, 8` — there are `φ(10) = 4` of them.
2. Write `φ(m) = q · ord(a) + r` with `0 ≤ r < ord(a)`; then `1 ≡ a^φ = (a^ord)^q · aʳ ≡ aʳ`, so `r = 0` by minimality.
3. The odd residues are 1, 3, 5, 7 and each squares to 1, so every order divides 2 < φ(8) = 4.

</details>

## References

- [cp-algorithms · Primitive root](https://cp-algorithms.com/algebra/primitive-root.html)
- [cp-algorithms · Discrete root](https://cp-algorithms.com/algebra/discrete-root.html)
