# 03.08 · Discrete logarithm (baby-step giant-step)

> Given `a`, `b` and `m`, find the smallest `x ≥ 0` with `aˣ ≡ b (mod m)`. Trying every `x` costs `O(m)`; Shanks'
> baby-step giant-step meets in the middle (01.12) and needs only `O(√m)` time and memory.

---

## 1. The idea

Let `n = ⌈√m⌉` and write `x = n·p − q` with `1 ≤ p ≤ n`, `0 ≤ q ≤ n`. Then

```
aˣ ≡ b   ⇔   a^(n·p) ≡ b · a^q   (when a is invertible modulo m)
```

1. **Baby steps:** store `b · a^q` for `q = 0 … n` in a hash map (keep the largest `q` for each value).
2. **Giant steps:** compute `a^(n·p)` for `p = 1, 2, …` and look it up; the first match gives the smallest
   `x = n·p − q`.

![baby step giant step](images/baby-step-giant-step.svg)

```mermaid
flowchart TD
    A["n = ⌈√m⌉"] --> B["baby: map[b · a^q] = q, q = 0 … n"]
    B --> C["giant: g = a^n"]
    C --> D["for p = 1 … n: cur = g^p"]
    D --> E{"cur in map?"}
    E -- yes --> F["x = n·p − map[cur]"]
    E -- no --> D
    D -- "p > n" --> G["no solution"]
```

### Non-coprime `a` and `m`

If `g = gcd(a, m) > 1`, `aˣ ≡ b` with `x ≥ 1` forces `g | b`. Divide: `(a/g) · a^(x−1) ≡ b/g (mod m/g)`, and repeat while
the gcd is above 1, counting how many times you divided (each time first checking whether the current power already
equals `b`, which covers small `x`). The remaining problem has `a` coprime to the modulus and is solved by the plain
algorithm with an extra known factor `k`. The implementation follows this reduction, so it works for every `a, b, m`.

## 2. Complexity

| Step | Cost |
|---|---|
| reduction for `gcd(a, m) > 1` | `O(log m)` rounds |
| baby steps | `O(√m)` time and memory |
| giant steps | `O(√m)` time |

`m = 10⁹ + 7` needs about 32 000 baby steps — instant. `m ≈ 10¹⁸` would need `10⁹` — use Pohlig–Hellman when `m − 1` has
only small prime factors.

## 3. When to use

| Signal | Use |
|---|---|
| "smallest `x` with `aˣ ≡ b (mod m)`" | BSGS |
| an index / exponent hidden behind modular powers (cipher, cyclic process) | BSGS |
| solve `x^k ≡ b (mod p)` (discrete root) | primitive root (03.09) + BSGS |
| "after how many steps does the sequence `x → a·x mod m` reach `b`" | BSGS on `a` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `m` small (`≤ 10⁶`) | BSGS is fine, but a loop is simpler | iterate the powers |
| `m` around `10¹⁸` | `√m = 10⁹` | Pohlig–Hellman (factor the group order), index calculus |
| many queries with the same `a` and `m` | rebuilding the table every time | build the giant-step table once, run baby steps per query (balance the sizes) |
| `a` and `m` not coprime and you skip the reduction | the giant-step inverse argument breaks | the reduction in section 1 |

## 5. Pitfalls

- Returning a non-minimal `x`: store the **largest** `q` per baby value, and scan giant steps from `p = 1` upward.
- The answer `x = 0` when `b ≡ 1 (mod m)` (and `m = 1`, where every `x` works).
- Overflow in `a^n` and products for `m > 3 · 10⁹`; use 128-bit `mul_mod`.
- Hash-map anti-tests when `m` is attacker-chosen (02.05).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`discrete_log.hpp`](../../../cpp/include/number_theory/discrete_log.hpp) | [`discrete_log_test.cpp`](../../../cpp/tests/number_theory/discrete_log_test.cpp) |
| C# | [`DiscreteLog.cs`](../../../csharp/src/Algorithms/NumberTheory/DiscreteLog.cs) | [`DiscreteLogTests.cs`](../../../csharp/tests/Algorithms.Tests/NumberTheory/DiscreteLogTests.cs) |
| Java | [`DiscreteLog.java`](../../../java/src/main/java/algorithms/numbertheory/DiscreteLog.java) | [`DiscreteLogTest.java`](../../../java/src/test/java/algorithms/numbertheory/DiscreteLogTest.java) |

Implemented: `discrete_log(a, b, m)` returning the smallest exponent or nothing, for any (not necessarily coprime) `a`
and `m`. Tests compare with an exhaustive search for **every** triple `a, b < m ≤ 60` and recover an exponent modulo
`10⁹ + 7`.

## 7. Practice problems

Contest sites rarely ask for a discrete logarithm alone; the standard practice problem is on
[Library Checker](https://judge.yosupo.jp/).

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker discrete_logarithm_mod · Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | number_theory | smallest `x`, any `a, b, m ≤ 10⁹` |

### Mix (with earlier topics)

Discrete logarithms combine with matrix exponentiation and primitive roots in harder problems; those come after the
corresponding topics.

## 8. Exercises

1. Why is the first match during the giant steps the smallest solution?
2. Solve `2ˣ ≡ 0 (mod 8)` by the reduction for non-coprime moduli.
3. Balance BSGS for `Q` queries with the same `a` and `m`.

<details>
<summary>Answers</summary>

1. Giant step `p` covers the exponents `n(p − 1) … np`; scanning `p` upward and taking the largest `q` returns the
   smallest exponent in the first window that contains a solution.
2. `g = 2`: `0` divisible by 2 → modulus 4, then 2, then 1; after three divisions the modulus is 1, so `x = 3`.
3. Giant table of size `√(m·Q)`, baby steps of `√(m/Q)` per query: total `O(√(m·Q))`.

</details>

## References

- [cp-algorithms · Discrete logarithm](https://cp-algorithms.com/algebra/discrete-log.html)
