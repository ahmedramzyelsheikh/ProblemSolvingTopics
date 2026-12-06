# 10.04 · Manacher's algorithm

> For every centre of a string, find the longest palindrome around it — all of them in `O(n)`. Manacher's algorithm
> keeps the rightmost palindrome found so far and **mirrors** each new centre inside it, the same reuse idea as the
> Z-box. From the radii you get the longest palindromic substring, the number of palindromic substrings, and an `O(1)`
> "is `s[l, r)` a palindrome?" check.

---

## 1. The idea

Two arrays, because palindromes of odd and even length have different centres:

| Array | Meaning | Palindrome |
|---|---|---|
| `odd[i]` | number of odd palindromes centred at `i` | longest is `s[i − odd[i] + 1, i + odd[i])`, length `2·odd[i] − 1` |
| `even[i]` | number of even palindromes centred between `i − 1` and `i` | longest is `s[i − even[i], i + even[i])`, length `2·even[i]` |

**Mirroring.** Keep the box `[l, r]` of the palindrome with the largest right end. For a centre `i ≤ r`, its mirror
`j = l + r − i` has already been processed, and inside the box the string reads the same on both sides. So the
palindrome around `j` is copied around `i`, as far as the box allows:
`odd[i] ≥ min(odd[j], r − i + 1)`. Then extend by direct comparison. Every successful comparison pushes `r` to the
right, so the total work is `O(n)`.

![manacher](images/manacher.svg)

The even case is the same with centres between characters. (A common alternative inserts `#` between all characters
so that every palindrome becomes odd.)

| Question | From the radii |
|---|---|
| longest palindromic substring | the largest `2·odd[i] − 1` or `2·even[i]` |
| number of palindromic substrings | `Σ odd[i] + Σ even[i]` |
| is `s[l, r)` a palindrome? | centre `c = l + len/2`: `odd[c] ≥ len/2 + 1` (odd `len`) or `even[c] ≥ len/2` |
| palindromes starting / ending at each position | difference arrays over the radii (01.06) |

```mermaid
flowchart TD
    A["centre i"] --> B{"i ≤ r?"}
    B -- yes --> C["k = min(odd[l + r − i], r − i + 1)"]
    B -- no --> D["k = 1"]
    C --> E["while s[i − k] = s[i + k]: k++"]
    D --> E
    E --> F["odd[i] = k"]
    F --> G{"i + k − 1 > r?"}
    G -- yes --> H["l = i − k + 1, r = i + k − 1"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| both radius arrays | `O(n)` | `O(n)` |
| palindrome check of a substring | `O(1)` | — |
| longest / count | `O(n)` | — |

## 3. When to use

| Signal | Use |
|---|---|
| longest palindromic substring with `n` up to `10⁶` | Manacher |
| count palindromic substrings (by position) | `Σ radii` |
| many "is this substring a palindrome?" queries | `PalindromeChecker` |
| per position: palindromes starting or ending here | radii + difference arrays |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| palindromes with point updates to the string | radii change everywhere | forward/backward hashes in a Fenwick tree (10.01) |
| **distinct** palindromes, or how often each occurs | radii count by position | palindromic tree (10.08) |
| palindromic **subsequences** | not contiguous | interval DP (09.04, 09.06) |
| `n ≤ 5000` and a quick solution is enough | more code than needed | `O(n²)` expand-around-centre or a DP table |

## 5. Pitfalls

- Mixing up the two conventions for `even[i]` (centre before or after `i`).
- Forgetting the cap `r − i + 1`: the mirror's palindrome may stick out of the box.
- Updating the box with the wrong ends for the even case (`l = i − k − 1` after the post-decrement).
- Counting distinct palindromes with `Σ radii` — that counts occurrences.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`manacher.hpp`](../../../cpp/include/strings/manacher.hpp) | [`manacher_test.cpp`](../../../cpp/tests/strings/manacher_test.cpp) |
| C# | [`Manacher.cs`](../../../csharp/src/Algorithms/Strings/Manacher.cs) | [`ManacherTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/ManacherTests.cs) |
| Java | [`Manacher.java`](../../../java/src/main/java/algorithms/strings/Manacher.java) | [`ManacherTest.java`](../../../java/src/test/java/algorithms/strings/ManacherTest.java) |

Implemented: `manacher` (odd and even radii), `longest_palindrome`, `count_palindromic_substrings` and
`PalindromeChecker`. Tests compare the radii with expanding around every centre, and the checker, count and longest
palindrome with a check of every substring.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1111 · Longest Palindrome](https://cses.fi/problemset/task/1111) | String Algorithms | the largest radius |
| [LeetCode 5 · Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) | Medium | the same, interview style |
| [LeetCode 647 · Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) | Medium | `Σ radii` |
| [LeetCode 1960 · Maximum Product of the Length of Two Palindromic Substrings](https://leetcode.com/problems/maximum-product-of-the-length-of-two-palindromic-substrings/) | Hard | best odd palindrome ending before / starting after each cut |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 245H · Queries for Number of Palindromes](https://codeforces.com/problemset/problem/245/H) | 1800 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | palindrome table, 2D prefix counts |
| [Codeforces 1827C · Palindrome Partition](https://codeforces.com/problemset/problem/1827/C) | 2600 | [09.01](../../09-dynamic-programming/01-state-design/README.md) | shortest even palindrome ending at `i`, DP |
| [Codeforces 17E · Palisection](https://codeforces.com/problemset/problem/17/E) | 2900 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | palindromes starting / ending at each position |
| [Codeforces 1080E · Sonya and Matrix Beauty](https://codeforces.com/problemset/problem/1080/E) | 2400 | [10.01](../01-string-hashing/README.md) | Manacher over hashed column multisets |

## 8. Exercises

1. Compute `odd` and `even` for `abacaba`.
2. Follow the diagram at `i = 5` of `abacabacabb`: which mirror is used and why is the copied value capped?
3. How many palindromic substrings (by position) does `aaa` have?
4. Why is Manacher `O(n)` even though it has a nested loop?

<details>
<summary>Answers</summary>

1. `odd = 1 2 1 4 1 2 1`, `even = 0 0 0 0 0 0 0` (no two equal neighbours).
2. The box is `[0, 6]` (`abacaba` around 3); the mirror of 5 is `1`, `odd[1] = 2`, and `r − i + 1 = 2` keeps it inside
   the box; the extension then runs past `r`.
3. `odd = 1 2 1`, `even = 0 1 1`: `4 + 2 = 6` (`a, a, a, aa, aa, aaa`).
4. Every successful comparison in the inner loop moves `r` right, and `r` never moves left and stops at `n − 1`; failed
   comparisons are one per centre.

</details>

## References

- [cp-algorithms · Manacher's Algorithm](https://cp-algorithms.com/string/manacher.html)
- [Wikipedia · Longest palindromic substring](https://en.wikipedia.org/wiki/Longest_palindromic_substring)
