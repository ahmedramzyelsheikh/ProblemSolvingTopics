# 09.10 · Digit DP

> "How many numbers in `[a, b]` have property P?" with `b` up to `10¹⁸`. Count `f(b) − f(a − 1)` where `f(x)`
> counts `0..x`, and build numbers digit by digit from the most significant: the state is the position, whatever P
> needs to remember (last digit, digit sum, remainder, used digits) and a flag **tight** — are we still equal to the
> prefix of `x`? Only tight states depend on `x`; all others are memoised.

---

## 1. The idea

```
f(x): digits d[0..L−1] of x
go(pos, state, tight, started):
    if pos == L: return accept(state)
    limit = tight ? d[pos] : 9
    for digit in 0..limit:
        go(pos + 1, step(state, digit), tight and digit == limit, started or digit ≠ 0)
memoise go when not tight (the answer then does not depend on x)
```

![tight walk](images/tight-walk.svg)

**Leading zeros.** A flag `started` keeps "leading zero" apart from "a real 0" — needed whenever zeros affect the
property (adjacent equal digits, counting zeros, the first digit).

**What goes into the state.**

| Property | Extra state |
|---|---|
| digit sum `= s` / `≡ r (mod k)` | remaining sum / sum mod `k` |
| no two adjacent equal digits | last digit |
| number divisible by `k` | value mod `k` |
| at most `k` non-zero digits | count so far |
| all digits distinct | mask of used digits (09.08) |

```mermaid
flowchart TD
    A["count x in [a, b] with a digit property"] --> B["f(b) − f(a − 1)"]
    B --> C["state = (pos, property memory, tight, started)"]
    C --> D["memoise non-tight states"]
    D --> E["O(L · states · 10)"]
```

## 2. Complexity

| Part | Cost |
|---|---|
| states | `L × (property states) × 2 × 2` |
| per state | `10` digits |
| `L = 19` digits, sum up to `162` | about `3 · 10⁴` states |

## 3. When to use

| Signal | Use |
|---|---|
| bounds up to `10¹⁸`, a property of the decimal (or binary) digits | digit DP |
| "sum of digit sums from 1 to n", "count of digit 1" | digit DP with a sum |
| numbers in a range divisible by their digit sum | state (sum, value mod sum) per target sum |
| the same in base 2 | digit DP over bits |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the property is about divisibility only | closed form | `⌊b/k⌋ − ⌊(a−1)/k⌋` |
| the range is small (`≤ 10⁶`) | DP is extra code | loop over the numbers |
| the property depends on prime factors, not digits | — | sieves (03.02) |

## 5. Pitfalls

- `f(a − 1)` with `a = 0`: return 0 for negative bounds.
- Memoising tight states: they belong to one specific `x`.
- Forgetting `started`: `0` is counted many times, or leading zeros break "adjacent equal".
- Reusing memo tables between different `x` with different lengths: index by remaining positions or clear them.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`digit_dp.hpp`](../../../cpp/include/dynamic_programming/digit_dp.hpp) | [`digit_dp_test.cpp`](../../../cpp/tests/dynamic_programming/digit_dp_test.cpp) |
| C# | [`DigitDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/DigitDp.cs) | [`DigitDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/DigitDpTests.cs) |
| Java | [`DigitDp.java`](../../../java/src/main/java/algorithms/dp/DigitDp.java) | [`DigitDpTest.java`](../../../java/src/test/java/algorithms/dp/DigitDpTest.java) |

Implemented: `count_no_adjacent_equal(lo, hi)` (with `started`), `count_digit_sum(n, s)` and `total_digit_sum(n)`.
Tests compare with direct enumeration up to `10⁴` and run a bound of `10¹⁸`.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 902 · Numbers At Most N Given Digit Set](https://leetcode.com/problems/numbers-at-most-n-given-digit-set/) | Hard | tight walk only |
| [CSES 2220 · Counting Numbers](https://cses.fi/problemset/task/2220) | Dynamic Programming | last digit + leading zeros |
| [LeetCode 233 · Number of Digit One](https://leetcode.com/problems/number-of-digit-one/) | Hard | count a digit |
| [LeetCode 600 · Non-negative Integers without Consecutive Ones](https://leetcode.com/problems/non-negative-integers-without-consecutive-ones/) | Hard | binary digits |
| [Codeforces 1036C · Classy Numbers](https://codeforces.com/problemset/problem/1036/C) | 1900 | at most 3 non-zero digits |
| [Codeforces 628D · Magic Numbers](https://codeforces.com/problemset/problem/628/D) | 2200 | value mod `m`, positional rule |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1012 · Numbers With Repeated Digits](https://leetcode.com/problems/numbers-with-repeated-digits/) | Hard | [09.08](../08-bitmask-dp/README.md) | mask of used digits |
| [Codeforces 855E · Salazar Slytherin's Locket](https://codeforces.com/problemset/problem/855/E) | 2200 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | parity mask in base `b` |
| [Codeforces 1073E · Segment Sum](https://codeforces.com/problemset/problem/1073/E) | 2300 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md), [09.08](../08-bitmask-dp/README.md) | sum of numbers with ≤ k distinct digits |

## 8. Exercises

1. Use the diagram to explain why the answer for `x ≤ 327` with digit sum 5 is 18.
2. Why is it safe to memoise only the non-tight states?
3. Where does `started` matter for "no two adjacent equal digits"?
4. Which state counts numbers in `[a, b]` divisible by 7 whose digit sum is 10?

<details>
<summary>Answers</summary>

1. First digit 0, 1 or 2 frees two positions needing sums 5, 4, 3: `6 + 5 + 4 = 15`. First digit 3, second 0 or 1
   frees one position needing 2 or 1: `1 + 1 = 2`. `32` then needs last digit 0: `320`, 1 more. `327` itself has
   digit sum 12. Total 18.
2. A non-tight state allows every digit at every later position, so its count depends only on the position and the
   property state, not on `x`.
3. With leading zeros, `007` would look like two equal adjacent zeros; numbers like `7` must not be rejected.
4. `(pos, digit sum so far, value mod 7, tight)`; accept when the sum is 10 and the remainder is 0.

</details>

## References

- [Codeforces · Digit DP (tutorial)](https://codeforces.com/blog/entry/53960)
- [USACO Guide · Digit DP](https://usaco.guide/gold/digit-dp)
- [OI Wiki · Digit DP (数位 DP)](https://oi-wiki.org/dp/number/)
