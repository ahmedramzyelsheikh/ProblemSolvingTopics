# 01.10 · Bit manipulation

> An integer is a vector of bits, and the CPU processes 64 of them in one instruction. Bitwise operators give `O(1)`
> answers to questions about powers of two, parity and single bits, and a bitmask can stand for a whole **subset** —
> the foundation of subset enumeration, bitmask DP (phase 9), and many constructive problems.

---

## 1. The operators

| Operator | C++ / C# / Java | Meaning per bit | Typical use |
|---|---|---|---|
| AND | `a & b` | 1 if both are 1 | test a bit, clear bits, intersection of sets |
| OR | `a \| b` | 1 if either is 1 | set a bit, union of sets |
| XOR | `a ^ b` | 1 if they differ | toggle, find the odd one out, "sum without carry" |
| NOT | `~a` | flip every bit | complement of a set |
| shift left | `a << k` | multiply by `2ᵏ` | build masks: `1 << i` |
| shift right | `a >> k` | divide by `2ᵏ` (arithmetic for signed values) | read bit `i`: `(a >> i) & 1` |
| unsigned shift | Java `>>>`, C# `>>>` (C# 11+) | shift in zeros | treat a signed value as unsigned |

As a set over `{0, …, n − 1}`: `mask | (1 << i)` adds `i`, `mask & ~(1 << i)` removes it, `mask & (1 << i)` tests it,
`a & b` is the intersection, `a | b` the union, `a & ~b` the difference, `popcount(mask)` the size.

## 2. Tricks around the lowest set bit

![bit tricks](images/bit-tricks.svg)

| Expression | Result | Why it works |
|---|---|---|
| `x & (x − 1)` | `x` without its lowest set bit | subtracting 1 flips the lowest 1 and every 0 below it |
| `x & −x` | the lowest set bit alone | `−x = ~x + 1` flips everything above the lowest 1 |
| `x != 0 && (x & (x − 1)) == 0` | `x` is a power of two | a power of two has exactly one set bit |
| `x \| (x + 1)` | sets the lowest zero bit | mirror of `x & (x − 1)` |
| `popcount(x)` by `x &= x − 1` | number of set bits | one iteration per set bit (Kernighan) |

Library equivalents: C++ `std::popcount`, `std::countr_zero`, `std::countl_zero`, `std::has_single_bit` (`<bit>`);
C# `BitOperations.PopCount`, `TrailingZeroCount`, `LeadingZeroCount`; Java `Long.bitCount`,
`Long.numberOfTrailingZeros`, `Long.numberOfLeadingZeros`. They compile to single instructions — prefer them in contests.

## 3. XOR identities

`x ^ x = 0`, `x ^ 0 = x`, XOR is commutative and associative. Consequences:

- **Single number**: XOR of all elements cancels every pair and leaves the unique one.
- **Prefix XOR** answers range XOR queries (`01.06` with XOR instead of `+`).
- **`0 ^ 1 ^ … ^ n`** follows the period-4 pattern `n, 1, n + 1, 0` (for `n mod 4 = 0, 1, 2, 3`).
- `a + b = (a ^ b) + 2 · (a & b)`: XOR is addition without carries, AND finds the carries.

## 4. Subsets as masks

All subsets of `n` elements are the masks `0 … 2ⁿ − 1`. Three enumeration patterns:

| Pattern | Code | Cost |
|---|---|---|
| all subsets | `for mask in 0 .. 2ⁿ − 1` | `O(2ⁿ)` |
| all submasks of `mask` | `for (s = mask; ; s = (s − 1) & mask) { …; if (s == 0) break; }` | `O(2^popcount(mask))`; over all masks `O(3ⁿ)` |
| all masks with exactly `k` bits | Gosper's hack: `c = x & −x; r = x + c; x = (((r ^ x) >> 2) / c) \| r` | `O(C(n, k))` |

![submask enumeration](images/submask-enumeration.svg)

Why `(s − 1) & mask` works: subtracting 1 turns the lowest set bit of `s` into 0 and all lower bits into 1; ANDing with
`mask` keeps only the allowed positions. The result is the next smaller submask. Summing `2^popcount(mask)` over all
masks gives `3ⁿ` (each element is in neither, only the mask, or both).

**Gray code** `g(i) = i ^ (i >> 1)` lists all masks so that consecutive ones differ in **one** bit. Walking subsets in
Gray order lets you update a running sum with one addition per subset instead of `n` — `min_subset_difference` uses it
to solve Apple Division ([CSES 1623](https://cses.fi/problemset/task/1623)) in `O(2ⁿ)`.

```mermaid
flowchart LR
    A["n ≤ 20–25 items"] --> B{"what do you need?"}
    B -- "every subset" --> C["for mask in 0 .. 2ⁿ−1<br/>or Gray code order"]
    B -- "subsets of a given mask" --> D["s = (s−1) & mask"]
    B -- "subsets of size k" --> E["Gosper's hack"]
    B -- "n up to 40" --> F["meet in the middle (01.12)"]
    B -- "best value over subsets with overlap" --> G["bitmask DP (phase 9)"]
```

## 5. Complexity

| Operation | Cost |
|---|---|
| single bit operations, popcount (hardware) | `O(1)` |
| Kernighan popcount | `O(popcount)` |
| enumerate all subsets | `O(2ⁿ)` (`n ≤ 25` in 1 s) |
| enumerate submasks of all masks | `O(3ⁿ)` (`n ≤ 15–16`) |

## 6. When to use

| Signal | Use |
|---|---|
| `n ≤ 20` and "choose a subset" | iterate over masks |
| "appears twice except one", "missing number" | XOR |
| powers of two, "minimum operations to reach 0 by halving/subtracting" | bit counting |
| state is a small set (visited cities, used letters, chosen columns) | a mask as the state (backtracking 01.11, DP phase 9) |
| constructive problems with AND / OR / XOR conditions | reason bit by bit, independently |
| speeding up set operations on small universes | 64 elements per word (`std::bitset`, `BitArray`, `BitSet`) |

## 7. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n ≥ 30` subsets | `2³⁰ ≈ 10⁹` | meet in the middle (`n ≤ 40`), DP on sums, greedy |
| sets over a large universe | masks only hold 32/64 elements | hash sets, sorted vectors, `bitset` of large size |
| readability matters more than speed (interviews, production code) | clever tricks hide intent | named helpers (`is_power_of_two`) or library calls |
| signed shifts on negative numbers in C++ | implementation-defined before C++20 | use unsigned types for bit work |

## 8. Pitfalls

- `1 << 40` overflows a 32-bit `int`: write `1LL << 40` (C++), `1L << 40` (C#, Java).
- Precedence: `x & 1 == 0` parses as `x & (1 == 0)` in C++/Java/C#. Always parenthesise: `(x & 1) == 0`.
- `>>` on negative numbers keeps the sign; use `>>>` (Java, C# 11+) or unsigned types.
- `x & −x` on the minimum value overflows in signed arithmetic in C++ — use unsigned.
- Gosper's hack divides by the lowest bit: special-case `k = 0`.

## 9. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`bit_manipulation.hpp`](../../../cpp/include/core_techniques/bit_manipulation.hpp) | [`bit_manipulation_test.cpp`](../../../cpp/tests/core_techniques/bit_manipulation_test.cpp) |
| C# | [`BitManipulation.cs`](../../../csharp/src/Algorithms/CoreTechniques/BitManipulation.cs) | [`BitManipulationTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/BitManipulationTests.cs) |
| Java | [`BitManipulation.java`](../../../java/src/main/java/algorithms/coretechniques/BitManipulation.java) | [`BitManipulationTest.java`](../../../java/src/test/java/algorithms/coretechniques/BitManipulationTest.java) |

Implemented: `popcount` (Kernighan), `lowest_set_bit`, `is_power_of_two`, `highest_bit_index`, `submasks`,
`masks_with_k_bits` (Gosper), `gray_code`, `xor_up_to`, `min_subset_difference` (Gray-code walk). Tests compare with the
library intrinsics on 1000 random values, check that submask enumeration over all masks of 10 bits visits `3¹⁰ = 59049`
masks, and compare Gosper's hack and Apple Division with brute force.

## 10. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 191 · Number of 1 Bits](https://leetcode.com/problems/number-of-1-bits/) | Easy | Kernighan popcount |
| [LeetCode 136 · Single Number](https://leetcode.com/problems/single-number/) | Easy | XOR cancels pairs |
| [LeetCode 190 · Reverse Bits](https://leetcode.com/problems/reverse-bits/) | Easy | read and write single bits |
| [LeetCode 338 · Counting Bits](https://leetcode.com/problems/counting-bits/) | Easy | `bits(x) = bits(x >> 1) + (x & 1)` |
| [Codeforces 579A · Raising Bacteria](https://codeforces.com/problemset/problem/579/A) | 1000 | answer = popcount |
| [Codeforces 1527A · And Then There Were K](https://codeforces.com/problemset/problem/1527/A) | 800 | highest power of two below n |
| [LeetCode 1863 · Sum of All Subset XOR Totals](https://leetcode.com/problems/sum-of-all-subset-xor-totals/) | Easy | iterate over all masks |
| [CSES 1623 · Apple Division](https://cses.fi/problemset/task/1623) | Introductory Problems | subsets as masks (or Gray code) |
| [CSES 2205 · Gray Code](https://cses.fi/problemset/task/2205) | Introductory Problems | `i ^ (i >> 1)` |
| [Codeforces 550B · Preparing Olympiad](https://codeforces.com/problemset/problem/550/B) | 1400 | brute force over masks with conditions |
| [LeetCode 371 · Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) | Medium | XOR + carry |
| [LeetCode 137 · Single Number II](https://leetcode.com/problems/single-number-ii/) | Medium | count each bit modulo 3 |
| [LeetCode 260 · Single Number III](https://leetcode.com/problems/single-number-iii/) | Medium | split by the lowest differing bit |
| [LeetCode 201 · Bitwise AND of Numbers Range](https://leetcode.com/problems/bitwise-and-of-numbers-range/) | Medium | common prefix of the two numbers |
| [Codeforces 2094E · Boneca Ambalabu](https://codeforces.com/problemset/problem/2094/E) | 1200 | count set bits per position |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1356 · Sort Integers by The Number of 1 Bits](https://leetcode.com/problems/sort-integers-by-the-number-of-1-bits/) | Easy | [01.01](../01-sorting/README.md) | comparator on popcount |
| [LeetCode 1310 · XOR Queries of a Subarray](https://leetcode.com/problems/xor-queries-of-a-subarray/) | Medium | [01.06](../06-prefix-sums-and-difference-arrays/README.md) | prefix XOR |
| [LeetCode 1442 · Count Triplets That Can Form Two Arrays of Equal XOR](https://leetcode.com/problems/count-triplets-that-can-form-two-arrays-of-equal-xor/) | Medium | [01.06](../06-prefix-sums-and-difference-arrays/README.md) | equal prefix XORs |
| [LeetCode 2401 · Longest Nice Subarray](https://leetcode.com/problems/longest-nice-subarray/) | Medium | [01.05](../05-sliding-window/README.md) | window with a running OR |
| [Codeforces 1567B · MEXor Mixup](https://codeforces.com/problemset/problem/1567/B) | 1000 | [01.09](../09-greedy/README.md) | `xor_up_to` + a greedy case analysis |
| [LeetCode 421 · Maximum XOR of Two Numbers in an Array](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | Medium | [01.09](../09-greedy/README.md) | fix bits from the top greedily with a hash set of prefixes |

## 11. Exercises

1. Count the pairs `i < j` with `a[i] & a[j] == 0` for `a[i] < 2¹⁰`, faster than `O(n²)`.
2. Given `n ≤ 20` items with weights, list every subset whose weight equals `W`, in Gray-code order.
3. Prove that `sub = (sub − 1) & mask` visits every submask of `mask` exactly once.
4. Find the two missing numbers in `1 … n` given the other `n − 2` numbers, in `O(n)` time and `O(1)` memory.

<details>
<summary>Answers</summary>

1. Count how many times each value occurs (`cnt[v]`); for every value `v`, enumerate the submasks `s` of `~v` (within 10
   bits) and add `cnt[v] · cnt[s]`; fix double counting and `v & v == 0` (only `v = 0`). `O(3¹⁰ + n)`.
2. Walk `g(i) = i ^ (i >> 1)`, update the running sum with the single changed item, report when it equals `W`.
3. Treat the bits of `mask` as a compressed number: `(sub − 1) & mask` is exactly "decrement by one" on the bits that
   `mask` allows, so the sequence counts down from `mask` to 0 through every value of that compressed counter.
4. XOR of everything with `1 … n` gives `x ^ y`; split all numbers by one set bit of `x ^ y` and XOR each group (as in
   Single Number III).

</details>

## References

- [cp-algorithms · Bit manipulation](https://cp-algorithms.com/algebra/bit-manipulation.html)
- [cp-algorithms · Enumerating submasks](https://cp-algorithms.com/algebra/all-submasks.html)
- [cp-algorithms · Gray code](https://cp-algorithms.com/algebra/gray-code.html)
- Henry S. Warren, *Hacker's Delight*
