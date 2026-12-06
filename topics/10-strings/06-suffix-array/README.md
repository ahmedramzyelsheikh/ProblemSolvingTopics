# 10.06 · Suffix array and LCP

> Sort all suffixes of a string and keep only their start positions: that is the suffix array. Next to it, the LCP
> array stores how long each suffix agrees with the previous one in sorted order. Together they turn questions about
> **all substrings** — how many are distinct, which is the `k`-th smallest, where a pattern occurs, the longest
> repeated or common substring — into scans and range minima over two arrays. Build in `O(n log n)`, LCP in `O(n)`.

---

## 1. The idea

Every substring is a prefix of some suffix. Sorting the suffixes puts equal prefixes next to each other, so substring
questions become questions about **neighbours** in the sorted order.

![suffix array](images/suffix-array.svg)

**Building by prefix doubling.** Append a sentinel smaller than every character and sort the cyclic shifts. After round
`h`, every shift has a class: its rank by its first `2^h` characters. A shift of length `2^(h+1)` is the pair (class of
its first half, class of its second half), so the next round is a radix sort of pairs — one counting sort by the first
half, since the order by the second half is the previous order shifted by `2^h`. `log n` rounds of `O(n)` each.

**LCP by Kasai.** Walk the suffixes in text order `i = 0, 1, …`. If suffix `i` shares `k` characters with the suffix
after it in sorted order, then suffix `i + 1` shares at least `k − 1` with its own successor (drop the first character
of both). So `k` decreases by at most 1 per step and the total work is `O(n)`.

| Question | With `sa` and `lcp` |
|---|---|
| distinct substrings | `n(n + 1)/2 − Σ lcp` |
| `k`-th distinct substring | walk `sa`; suffix `i` adds lengths `lcp[i − 1] + 1 … n − sa[i]` |
| occurrences of `p` | binary search the range of suffixes starting with `p`: `O(|p| log n)` |
| LCP of any two suffixes | minimum of `lcp` between their ranks (sparse table, 07.01) |
| longest repeated substring | `max lcp` |
| longest common substring of `a`, `b` | `sa` of `a # b`, max `lcp` of neighbours from different sides |
| substrings occurring at least `k` times | windows of `k` consecutive suffixes, `min lcp` in the window |

```mermaid
flowchart TD
    A["s + sentinel"] --> B["classes by the first character (counting sort)"]
    B --> C["round h: sort pairs (class[i], class[i + 2^h])"]
    C --> D{"all classes distinct?"}
    D -- no --> C
    D -- yes --> E["sa = order without the sentinel"]
    E --> F["Kasai: lcp in O(n)"]
    F --> G["distinct / k-th / occurrences / LCS / repeats"]
```

## 2. Complexity

| Step | Time | Memory |
|---|---|---|
| suffix array (doubling + counting sort) | `O(n log n)` | `O(n)` |
| LCP (Kasai) | `O(n)` | `O(n)` |
| occurrences of `p` | `O(|p| log n)` | — |
| LCP of two arbitrary suffixes | `O(1)` after an `O(n log n)` sparse table | `O(n log n)` |

`O(n)` constructions (SA-IS, DC3) exist; `O(n log n)` is enough for `n ≤ 5 · 10⁵` in practice.

## 3. When to use

| Signal | Use |
|---|---|
| "number of distinct substrings", "`k`-th substring in order" | `sa` + `lcp` |
| substrings that repeat, longest repeat, at least `k` times | `lcp` windows |
| longest common substring of two or more strings | `sa` of the concatenation with separators |
| sums over all pairs of suffixes of their LCP | `lcp` + monotonic stack (02.02) |
| many pattern queries against one fixed text | binary search in `sa` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the string grows character by character | `sa` is rebuilt from scratch | suffix automaton (10.07) |
| one pattern in one text | sorting is overkill | KMP (10.02), Z (10.03) |
| equality of two substrings, no ordering | `sa` + sparse table is heavy | hashing (10.01) |
| counts of every distinct substring as a DP over states | `sa` has no transitions | suffix automaton (10.07) |

## 5. Pitfalls

- Sorting suffixes with a comparison sort of strings: `O(n² log n)`.
- No sentinel (or one that is not the smallest symbol) — cyclic shifts then do not order like suffixes.
- Separators in a concatenation that are equal to each other or to a character: an LCP crosses into the next string.
- Off-by-one between `lcp[i]` (with the **next** suffix) and "with the previous suffix" — pick one convention.
- `n(n + 1)/2` overflows 32 bits for `n > 65 535`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`suffix_array.hpp`](../../../cpp/include/strings/suffix_array.hpp) | [`suffix_array_test.cpp`](../../../cpp/tests/strings/suffix_array_test.cpp) |
| C# | [`SuffixArray.cs`](../../../csharp/src/Algorithms/Strings/SuffixArray.cs) | [`SuffixArrayTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/SuffixArrayTests.cs) |
| Java | [`SuffixArray.java`](../../../java/src/main/java/algorithms/strings/SuffixArray.java) | [`SuffixArrayTest.java`](../../../java/src/test/java/algorithms/strings/SuffixArrayTest.java) |

Implemented: `suffix_array` (strings and integer sequences), `lcp_array` (Kasai), `count_distinct_substrings`,
`kth_distinct_substring`, `count_occurrences` and `longest_common_substring`. Tests compare with sorting the suffixes,
direct LCPs, a sorted set of all substrings and an `O(n²)` common-substring search.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker suffixarray · Suffix Array](https://judge.yosupo.jp/problem/suffixarray) | string | build it fast |
| [Library Checker number_of_substrings · Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) | string | `n(n + 1)/2 − Σ lcp` |
| [CSES 2105 · Distinct Substrings](https://cses.fi/problemset/task/2105) | String Algorithms | the same |
| [CSES 2108 · Substring Order I](https://cses.fi/problemset/task/2108) | String Algorithms | `k`-th distinct substring |
| [CSES 2109 · Substring Order II](https://cses.fi/problemset/task/2109) | String Algorithms | `k`-th substring counted with repetitions |
| [CSES 3225 · Inverse Suffix Array](https://cses.fi/problemset/task/3225) | String Algorithms | which adjacent pairs force a strictly larger letter |
| [Codeforces 123D · String](https://codeforces.com/problemset/problem/123/D) | 2300 | sum over substrings of `occ(occ + 1)/2` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2110 · Substring Distribution](https://cses.fi/problemset/task/2110) | String Algorithms | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | each suffix adds a range of lengths |
| [Codeforces 873F · Forbidden Indices](https://codeforces.com/problemset/problem/873/F) | 2400 | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | largest `length × count` over LCP intervals |
| [Codeforces 1526E · Oolimry and Suffix Array](https://codeforces.com/problemset/problem/1526/E) | 2400 | [03.12](../../03-math/12-binomial-coefficients-and-lucas/README.md) | forced increases, then stars and bars |
| [Codeforces 204E · Little Elephant and Strings](https://codeforces.com/problemset/problem/204/E) | 2800 | [01.04](../../01-core-techniques/04-two-pointers/README.md), [07.01](../../07-range-queries/01-sparse-table/README.md) | windows covering `k` strings, range-min LCP |

## 8. Exercises

1. Build `sa` and `lcp` for `abaabab` and count its distinct substrings.
2. What is the 4th distinct substring of `abaabab` in lexicographic order?
3. Why can `k` drop by at most 1 between consecutive steps of Kasai's algorithm?
4. How do you find the longest substring that occurs at least 3 times?

<details>
<summary>Answers</summary>

1. `sa = 2 5 0 3 6 1 4`, LCP with the previous suffix `— 1 2 3 0 1 2`; `28 − 9 = 19` distinct substrings.
2. In order: `a`, `aa`, `aab`, `aaba`, … — suffix `aabab` alone gives the first five (`a, aa, aab, aaba, aabab`), so
   the 4th is `aaba`.
3. If suffix `i` matches its sorted successor `j` on `k > 0` characters, then suffix `i + 1` is followed (somewhere
   after it) by `j + 1`, which matches it on `k − 1`; the successor of `i + 1` lies between them in sorted order and
   matches at least as much.
4. Take every window of 3 consecutive suffixes in `sa`; its common prefix is the minimum of the 2 `lcp` values
   inside; the answer is the maximum over the windows (a sliding-window minimum, 01.05).

</details>

## References

- [cp-algorithms · Suffix Array](https://cp-algorithms.com/string/suffix-array.html)
- [USACO Guide · Suffix Array](https://usaco.guide/adv/suffix-array)
- Kasai, T. et al. · Linear-time longest-common-prefix computation in suffix arrays (2001)
