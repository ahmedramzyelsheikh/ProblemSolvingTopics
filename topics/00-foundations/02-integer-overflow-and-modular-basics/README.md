# 00.02 · Integer overflow and modular basics

> Wrong Answer on test 37 is very often not a wrong idea but a number that did not fit. This topic covers integer
> ranges, overflow in C++, C# and Java, division and remainder of negative numbers, the overflow-safe midpoint, and the
> modular arithmetic rules you will use in almost every counting problem.

---

## 1. Integer ranges

| Type (C++ / C# / Java) | Bits | Range | Safe up to roughly |
|---|---|---|---|
| `int` / `int` / `int` | 32 | −2 147 483 648 … 2 147 483 647 | `2.1 · 10⁹` |
| `long long` / `long` / `long` | 64 | −9.22 · 10¹⁸ … 9.22 · 10¹⁸ | `9.2 · 10¹⁸` |
| `unsigned long long` / `ulong` / — | 64 | 0 … 1.8 · 10¹⁹ | `1.8 · 10¹⁹` |
| `__int128` / `Int128` / — (`BigInteger`) | 128 | ±1.7 · 10³⁸ | `1.7 · 10³⁸` |

Quick check: if two values up to `10⁹` are **multiplied**, or `10⁵` values up to `10⁹` are **summed**, you need 64 bits.
If two values up to `10¹⁸` are multiplied, you need 128 bits or modular tricks.

![int32 wraparound](images/int32-wraparound.svg)

### What happens on overflow

| Language | Signed overflow | How to detect |
|---|---|---|
| C++ | **undefined behaviour** — the compiler may assume it never happens and delete your checks | `__builtin_add_overflow`, `__builtin_mul_overflow`, `-fsanitize=undefined` while testing |
| C# | wraps silently by default (`unchecked`) | `checked(a * b)` throws `OverflowException`; `Int128` for a wider product |
| Java | wraps silently | `Math.addExact`, `Math.multiplyExact` throw `ArithmeticException`; `Math.multiplyHigh` for the high 64 bits |

The classic silent bug: `long long x = a * b;` with `int a, b`. The multiplication happens in `int` **before** the
assignment, overflows, and only then is widened. Write `1LL * a * b` (C++), `(long)a * b` (C#, Java).

## 2. Division and remainder of negative numbers

All three languages **truncate toward zero**: `-7 / 2 == -3` and `-7 % 2 == -1`. The identity
`a == (a / b) * b + a % b` always holds, so the remainder takes the sign of the **dividend**.

![truncation vs floor](images/truncation-vs-floor.svg)

| Need | C++ / C# | Java |
|---|---|---|
| floor `⌊a / b⌋` | `floor_div` below | `Math.floorDiv(a, b)` |
| ceil `⌈a / b⌉` for positive values | `(a + b - 1) / b` | `Math.ceilDiv(a, b)` (Java 18+) |
| ceil for any sign | `ceil_div` below | `Math.ceilDiv(a, b)` |
| remainder in `[0, m)` | `((a % m) + m) % m` | `Math.floorMod(a, m)` |

Never use floating point (`ceil(a / (double) b)`) for large integers: a `double` has 53 bits of mantissa, so values
above `9 · 10¹⁵` are rounded.

### The overflow-safe midpoint

`mid = (lo + hi) / 2` overflows when `lo + hi > INT_MAX` — the famous bug that lived in Java's `Arrays.binarySearch` for
nine years. Two safe forms:

- `lo + (hi - lo) / 2` — safe when `0 ≤ lo ≤ hi` (the usual binary search).
- `(a & b) + ((a ^ b) >> 1)` — the floor of the average for **any** two signed values: the common bits plus half of the
  differing bits. This is what the `midpoint` helper in this repo uses.

## 3. Modular arithmetic basics

"Print the answer modulo `10⁹ + 7`" means the true answer is huge and you must keep every intermediate value reduced.
The rules that make this legal:

```
(a + b) mod m = ((a mod m) + (b mod m)) mod m
(a − b) mod m = ((a mod m) − (b mod m) + m) mod m
(a · b) mod m = ((a mod m) · (b mod m)) mod m
```

Division is **not** on the list: `(a / b) mod m` needs a modular inverse, which comes with number theory in phase 3.

![modular clock](images/modular-clock.svg)

| Operation (inputs already in `[0, m)`) | Max intermediate | Type needed for `m = 10⁹ + 7` | For `m ≈ 10¹⁸` |
|---|---|---|---|
| `a + b` | `2m` | `int` is not enough (`2 · 10⁹ > 2.1 · 10⁹`), use 64-bit | 64-bit if `m < 4.6 · 10¹⁸` |
| `a − b + m` | `2m` | 64-bit | 64-bit |
| `a · b` | `m²` | 64-bit (`10¹⁸ < 9.2 · 10¹⁸`) | 128-bit, or binary multiplication |

Why `10⁹ + 7`? It is prime (so every non-zero value has an inverse) and `(10⁹ + 7)²` still fits in a signed 64-bit
integer. `998 244 353` is the other common prime: it suits the number-theoretic transform (phase 3).

### Multiplying two 64-bit residues

- C++: `(__int128)a * b % m`.
- C#: `(long)((Int128)a * b % m)`.
- Java has no 128-bit integer. The repo uses **binary multiplication**: write `b` in binary and add `a, 2a, 4a, …` with
  `add_mod`, which never exceeds `2m`. `O(log b)` per product, correct for `m < 2⁶²`.

```mermaid
flowchart TD
    A[New arithmetic expression] --> B{Can any intermediate value<br/>exceed 2.1 · 10⁹?}
    B -- no --> C[int is fine]
    B -- yes --> D{Can it exceed 9.2 · 10¹⁸?}
    D -- no --> E[use 64-bit everywhere it flows:<br/>1LL * a * b, long sums, long array]
    D -- yes --> F{Is the answer asked modulo m?}
    F -- yes --> G[reduce after every + − ·<br/>128-bit or binary multiplication if m > 3 · 10⁹]
    F -- no --> H{Only comparing magnitudes?}
    H -- yes --> I[compare with division: a > LIMIT / b<br/>or use overflow checks]
    H -- no --> J[big integers: BigInteger / Int128 / __int128]
```

## 4. When to use what

| Situation | Use |
|---|---|
| sums of many values, products of two `int`s, counts of pairs `n(n−1)/2` with `n ≥ 65 536` | 64-bit integers |
| "answer modulo p" | reduce after every operation; keep values in `[0, p)` |
| exact answer that can exceed `9.2 · 10¹⁸` (factorials, Catalan numbers without a modulus) | `BigInteger` / `__int128` |
| ceiling of a positive division | `(a + b − 1) / b`, or `ceil_div` when signs vary |
| binary search on huge ranges or negative bounds | `midpoint(lo, hi)` |
| detecting that a product exceeds a limit (`a · b > 10¹⁸`?) | `a > LIMIT / b`, or `mul_overflows` |

## 5. When not to (and what to do instead)

| Do not | Because | Instead |
|---|---|---|
| use `double` for exact integer math | 53-bit mantissa, rounding errors | integer formulas (`ceil_div`, `floor_div`) |
| take the modulus of a value you will **compare** (`max`, `<`) | after reduction, order is lost: `10⁹ + 8 ≡ 1` | compare the real values, reduce only when building the final count |
| divide under a modulus with `/` | `(6 / 2) mod 7` ≠ `(6 mod 7) / (2 mod 7)` in general | multiply by the modular inverse (phase 3) |
| use `__int128` / `BigInteger` everywhere "just in case" | 2–10× slower, `BigInteger` allocates | 64-bit by default, wider types only where the analysis requires |
| rely on overflow wrapping in C++ | undefined behaviour | unsigned types if wrap-around is intended (hashing), otherwise prevent the overflow |

## 6. Pitfalls

- `int` loop counters with `i * i <= n` when `n` is near `INT_MAX`: `i * i` overflows before the comparison.
- `abs(INT_MIN)` and `-LLONG_MIN` overflow — there is no positive counterpart.
- Reading a 64-bit value into an `int` variable (`scanf("%d")`, `int.Parse` into an `int`, `nextInt()`).
- Initialising "infinity" as `INT_MAX` and then computing `dist + w` — it overflows. Use `1e18` with `long` or
  `INF = 0x3f3f3f3f` with care.
- `(a - b) % m` with `a < b` returns a negative value in all three languages.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`integer_arithmetic.hpp`](../../../cpp/include/foundations/integer_arithmetic.hpp) | [`integer_arithmetic_test.cpp`](../../../cpp/tests/foundations/integer_arithmetic_test.cpp) |
| C# | [`IntegerArithmetic.cs`](../../../csharp/src/Algorithms/Foundations/IntegerArithmetic.cs) | [`IntegerArithmeticTests.cs`](../../../csharp/tests/Algorithms.Tests/Foundations/IntegerArithmeticTests.cs) |
| Java | [`IntegerArithmetic.java`](../../../java/src/main/java/algorithms/foundations/IntegerArithmetic.java) | [`IntegerArithmeticTest.java`](../../../java/src/test/java/algorithms/foundations/IntegerArithmeticTest.java) |

Helpers: `floor_div`, `ceil_div`, `midpoint`, `normalize_mod`, `add_mod`, `sub_mod`, `mul_mod`, `add_overflows`,
`mul_overflows`. Preconditions for the modular helpers: inputs in `[0, m)`, and `m < 4.6 · 10¹⁸` (Java's `mul_mod`:
`m < 2⁶²`).

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 1A · Theatre Square](https://codeforces.com/problemset/problem/1/A) | 1000 | ceiling division, answer up to `10¹⁸` |
| [CSES 1068 · Weird Algorithm](https://cses.fi/problemset/task/1068) | Introductory Problems | values grow beyond 32 bits |
| [CSES 1617 · Bit Strings](https://cses.fi/problemset/task/1617) | Introductory Problems | `2ⁿ mod (10⁹ + 7)` with a loop |
| [CSES 1618 · Trailing Zeros](https://cses.fi/problemset/task/1618) | Introductory Problems | count factors of 5 without computing `n!` |
| [LeetCode 7 · Reverse Integer](https://leetcode.com/problems/reverse-integer/) | Medium | detect 32-bit overflow before it happens |
| [LeetCode 29 · Divide Two Integers](https://leetcode.com/problems/divide-two-integers/) | Medium | `INT_MIN / −1`, truncation toward zero |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1083 · Missing Number](https://cses.fi/problemset/task/1083) | Introductory Problems | [00.01](../01-complexity-analysis/README.md) | `O(n)` formula with a 64-bit sum |
| [CSES 1643 · Maximum Subarray Sum](https://cses.fi/problemset/task/1643) | Sorting and Searching | [00.01](../01-complexity-analysis/README.md) | Kadane with sums up to `2 · 10¹⁴` |
| [CSES 1094 · Increasing Array](https://cses.fi/problemset/task/1094) | Introductory Problems | [00.01](../01-complexity-analysis/README.md) | one pass, 64-bit total |
| [CSES 1072 · Two Knights](https://cses.fi/problemset/task/1072) | Introductory Problems | [00.01](../01-complexity-analysis/README.md) | closed formula for every `k`, 64-bit |

## 9. Exercises

1. `n ≤ 10⁵`, `a[i] ≤ 10⁹`. Count pairs `i < j` with `a[i] + a[j]` even. Which variables must be 64-bit?
2. Compute `⌈a / b⌉` for `a, b` in `[−10¹⁸, 10¹⁸]`, `b ≠ 0`, without floating point.
3. Given `a, b, c ≤ 10¹⁸`, decide whether `a · b ≤ c` without 128-bit types.
4. Why does `(a + b) % m` overflow in 64 bits when `a, b < m = 6 · 10¹⁸`?
5. Prove that `(a & b) + ((a ^ b) >> 1)` equals `⌊(a + b) / 2⌋`.

<details>
<summary>Answers</summary>

1. The answer: it can reach `n(n−1)/2 ≈ 5 · 10⁹`, and `even · (even − 1) / 2` is a product of counts. A single `a[i] + a[j] ≤ 2 · 10⁹` still fits in `int`, but only by 7%, so parity checks (`a[i] % 2`) are the safer way to write it.
2. `q = a / b`; if `a % b != 0` and `a`, `b` have the same sign, `q + 1`, else `q` — this is `ceil_div`.
3. If `b == 0` the answer is `true`; otherwise compare `a ≤ c / b` (integer division, valid for non-negative values).
4. `a + b` can reach `1.2 · 10¹⁹ > 9.2 · 10¹⁸`. Use unsigned 64-bit or subtract: `a ≥ m − b ? a − (m − b) : a + b`.
5. `a + b = 2(a & b) + (a ^ b)`: shared bits are counted twice, differing bits once. Halving gives `(a & b) + (a ^ b)/2`, and an arithmetic right shift is a floor division by 2.

</details>

## References

- [cp-algorithms · Binary exponentiation (modular multiplication section)](https://cp-algorithms.com/algebra/binary-exp.html)
- [USACO Guide](https://usaco.guide/)
- Joshua Bloch, *Extra, Extra — Read All About It: Nearly All Binary Searches and Mergesorts are Broken* (Google Research blog, 2006)
