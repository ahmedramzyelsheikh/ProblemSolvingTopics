# 10.01 · Polynomial string hashing

> Turn every substring into a number so that "are these two substrings equal?" costs `O(1)` after `O(n)`
> preprocessing. A polynomial hash with a **random base** modulo the prime `2⁶¹ − 1` makes collisions so unlikely that
> hashing becomes a universal tool: pattern matching, longest common prefixes by binary search, palindromes, counting
> distinct substrings of a given length.

---

## 1. The idea

Read the string as a number in base `B`: `h(s) = s₀·B^(n−1) + s₁·B^(n−2) + … + s_{n−1}` (mod `M`). Prefix hashes
`P[i] = h(s[0, i))` satisfy `P[i + 1] = P[i]·B + s_i`, and any substring hash follows from two prefixes, exactly like a
prefix sum (01.06):

`h(s[l, r)) = P[r] − P[l] · B^(r − l)`

![prefix hashes](images/prefix-hashes.svg)

Equal substrings always have equal hashes. Different substrings of length `L` collide with probability at most
`L / M` for a **random** `B` (two different polynomials of degree `< L` agree in at most `L − 1` points). With
`M = 2⁶¹ − 1` and `10⁶` comparisons of length `10⁵`, that is about `10⁻²` in total — and for any fixed comparison
far smaller. A fixed, well-known `B` and `M = 2⁶⁴` (overflow) is **not** safe: Thue–Morse strings collide for every odd
base, and anti-hash tests exist for popular bases and 32-bit primes.

**Multiplying modulo `2⁶¹ − 1`.** The product of two 61-bit numbers fits in 128 bits. Because `2⁶¹ ≡ 1`, the high part
can simply be added to the low 61 bits: `x mod M = (x & M) + (x >> 61)`, then one conditional subtraction.

### What hashing gives you

| Question | How | Cost |
|---|---|---|
| `s[a, a+L) == s[b, b+L)`? | compare two substring hashes | `O(1)` |
| all occurrences of `p` in `t` (Rabin–Karp) | compare `h(p)` with every window of `t` | `O(n + m)` |
| LCP of two suffixes | binary search on the length, compare hashes | `O(log n)` |
| lexicographic order of two substrings | LCP, then compare one character | `O(log n)` |
| is `s[l, r)` a palindrome? | hash of `s` and of `reverse(s)` | `O(1)` |
| longest substring that repeats | binary search on `L`, set of window hashes | `O(n log n)` |
| distinct substrings of length `L` | set of `n − L + 1` hashes | `O(n)` |

```mermaid
flowchart TD
    A["string s"] --> B["prefix hashes P and powers B^k mod 2^61 − 1"]
    B --> C{"question"}
    C -- equal substrings --> D["P[r] − P[l]·B^(r−l), compare"]
    C -- longest common prefix --> E["binary search the length, compare hashes"]
    C -- longest / repeated length L --> F["binary search L, hash set of windows"]
    C -- palindrome --> G["hash of s vs hash of reverse(s)"]
    E --> H["compare the next character → order"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| preprocessing | `O(n)` | `O(n)` |
| substring hash | `O(1)` | — |
| LCP / comparison | `O(log n)` | — |
| longest repeated substring | `O(n log n)` expected | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| many "are these substrings equal?" questions | substring hashes |
| a binary search over a length with a substring check inside | hashing + binary search |
| palindromes of arbitrary substrings, or with point updates | forward and backward hashes (in a Fenwick tree when updated) |
| comparing whole subtrees, sets or sequences quickly | the same polynomial idea on other objects |
| a quick, short solution where KMP / suffix structures are overkill | hashing |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| hacks / anti-hash tests on a fixed base or `2⁶⁴` overflow | deliberate collisions | random base modulo `2⁶¹ − 1` (this topic) |
| you need a guaranteed answer, not "with high probability" | a collision gives a wrong answer silently | prefix function (10.02), Z-function (10.03) |
| all occurrences of many patterns at once | one pass per pattern | Aho–Corasick (10.05) |
| the number of distinct substrings of **all** lengths | `O(n²)` hashes | suffix array (10.06) or automaton (10.07) |

## 5. Pitfalls

- Mapping a character to `0`: then `"a"` and `"\0a"`-like strings collide; the implementation adds 1 to every
  character.
- Forgetting `B^(r − l)` when subtracting, or using `P[l] · B^l` (that is the hash read in the other direction).
- `(a − b) mod M` going negative — add `M` before subtracting.
- A fixed base in a hackable contest. Pick it at random at run time.
- Comparing hashes of strings of **different lengths** — their hashes may coincide; compare lengths first.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`string_hashing.hpp`](../../../cpp/include/strings/string_hashing.hpp) | [`string_hashing_test.cpp`](../../../cpp/tests/strings/string_hashing_test.cpp) |
| C# | [`StringHash.cs`](../../../csharp/src/Algorithms/Strings/StringHash.cs) | [`StringHashTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/StringHashTests.cs) |
| Java | [`StringHash.java`](../../../java/src/main/java/algorithms/strings/StringHash.java) | [`StringHashTest.java`](../../../java/src/test/java/algorithms/strings/StringHashTest.java) |

Implemented: `StringHash` (prefix hashes modulo `2⁶¹ − 1`, random base, `get(l, r)`), `rabin_karp`,
`longest_common_prefix`, `compare_substrings` and `longest_repeated_substring`. Tests compare every substring pair of
random binary strings, all occurrences, LCPs and comparisons with direct string operations.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 28 · Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) | Easy | Rabin–Karp |
| [LeetCode 187 · Repeated DNA Sequences](https://leetcode.com/problems/repeated-dna-sequences/) | Medium | hashes of all windows of length 10 |
| [Codeforces 271D · Good Substrings](https://codeforces.com/problemset/problem/271/D) | 1800 | distinct substrings by hash |
| [Codeforces 1326D2 · Prefix-Suffix Palindrome (Hard version)](https://codeforces.com/problemset/problem/1326/D2) | 1800 | longest palindromic prefix with forward/backward hashes |
| [Codeforces 1200E · Compress Words](https://codeforces.com/problemset/problem/1200/E) | 2000 | longest suffix = prefix while appending |
| [Codeforces 514C · Watto and Mechanism](https://codeforces.com/problemset/problem/514/C) | 2000 | hash with one changed character |
| [Codeforces 7D · Palindrome Degree](https://codeforces.com/problemset/problem/7/D) | 2200 | palindromic prefixes by rolling hashes |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2106 · Repeating Substring](https://cses.fi/problemset/task/2106) | String Algorithms | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search on the length |
| [LeetCode 1044 · Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/) | Hard | [01.02](../../01-core-techniques/02-binary-search/README.md) | the same, interview style |
| [LeetCode 1923 · Longest Common Subpath](https://leetcode.com/problems/longest-common-subpath/) | Hard | [01.02](../../01-core-techniques/02-binary-search/README.md) | hash sets intersected across many sequences |
| [CSES 2420 · Palindrome Queries](https://cses.fi/problemset/task/2420) | String Algorithms | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | forward and backward hashes in Fenwick trees |

## 8. Exercises

1. With `B = 31`, `M = 101` and `a = 1, b = 2, …`, compute the prefix hashes of `abcab` and check that
   `h(s[0, 2)) = h(s[3, 5))`.
2. Why is the probability of a collision between two fixed different strings of length `L` at most `(L − 1) / M`?
3. How do you test whether `s[l, r)` is a palindrome with hashes in `O(1)`?
4. Why does `longest_repeated_substring` binary search on the length — what makes the predicate monotone?

<details>
<summary>Answers</summary>

1. See the diagram: `P = 0, 1, 33, 16, 93, 57`; `h(s[3, 5)) = 57 − 16 · 31² mod 101 = 57 − 24 = 33 = h(s[0, 2))`.
2. `h(x) − h(y)` is a nonzero polynomial in `B` of degree `≤ L − 1` over the field `Z_M`; it has at most `L − 1` roots,
   and `B` is uniform over about `M` values.
3. Keep the hash of `reverse(s)` too. `s[l, r)` is `rev[n − r, n − l)` read backwards; the substring is a palindrome
   exactly when the two hashes are equal.
4. If a substring of length `L` repeats, so does its prefix of length `L − 1`; so "some length-`L` substring repeats"
   is true up to the answer and false after it.

</details>

## References

- [cp-algorithms · String Hashing](https://cp-algorithms.com/string/string-hashing.html)
- [USACO Guide · Hashing](https://usaco.guide/gold/hashing)
- [Codeforces · On the mathematics behind rolling hashes and anti-hash tests](https://codeforces.com/blog/entry/60442)
