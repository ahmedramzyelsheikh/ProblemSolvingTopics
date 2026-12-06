# 10.02 · Prefix function and KMP

> The prefix function `π[i]` is the length of the longest proper prefix of `s[0..i]` that is also its suffix (a
> **border**). Computed in `O(n)` with an amortised fallback loop, it gives exact pattern matching (Knuth–Morris–Pratt),
> every border and period of a string, occurrence counts of every prefix, and an automaton that DPs can walk on.

---

## 1. The idea

`π[i] = max { k < i + 1 : s[0, k) = s[i − k + 1, i + 1) }`.

**Computing it.** Suppose `π[i − 1] = k`: the prefix of length `k` ends at `i − 1`. If `s[i] = s[k]`, the border grows to
`k + 1`. Otherwise try the next shorter border of `s[0, k)`, which is `π[k − 1]` — every border of a border is a border
— and repeat. `k` grows by at most 1 per step and every fallback shrinks it, so the total work is `O(n)`.

![prefix function](images/prefix-function.svg)

**KMP search.** Walk the text keeping `k` = the length of the longest prefix of the pattern that ends at the current
text position, with the same fallback rule. When `k = m`, the pattern ends here. (Equivalently: the prefix function of
`pattern + '#' + text`.)

| Fact | Formula |
|---|---|
| all borders of `s` | `π[n − 1], π[π[n − 1] − 1], …` |
| shortest period | `p = n − π[n − 1]` |
| `s` is `t` repeated (`t` shortest) | `n mod p = 0`, then `t = s[0, p)` |
| occurrences of every prefix | count `π` values, then push counts down the border chain |
| automaton `next[k][c]` | `k + 1` if `s[k] = c`, else `next[π[k − 1]][c]` |

```mermaid
flowchart TD
    A["i from 1 to n − 1"] --> B["k = π[i − 1]"]
    B --> C{"k > 0 and s[i] ≠ s[k]?"}
    C -- yes --> D["k = π[k − 1] (next shorter border)"]
    D --> C
    C -- no --> E{"s[i] = s[k]?"}
    E -- yes --> F["k = k + 1"]
    E -- no --> G["k stays 0"]
    F --> H["π[i] = k"]
    G --> H
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| prefix function | `O(n)` amortised | `O(n)` |
| KMP search | `O(n + m)` | `O(m)` |
| prefix occurrence counts | `O(n)` | `O(n)` |
| automaton | `O(m · Σ)` | `O(m · Σ)` |

## 3. When to use

| Signal | Use |
|---|---|
| find a pattern in a text, exactly, worst case guaranteed | KMP |
| "longest prefix that is also a suffix", borders | `π[n − 1]` and its chain |
| periods, "is the string a repetition of a block?" | `n − π[n − 1]` |
| count strings of length `n` that avoid / contain a pattern | DP over the automaton states (09.01) |
| the text arrives one character at a time (stream) | KMP keeps one integer of state |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| many patterns at once | one automaton per pattern | Aho–Corasick (10.05) |
| equality of arbitrary substrings, not just prefixes | `π` speaks about prefixes only | hashing (10.01), suffix array (10.06) |
| "longest common prefix of `s` and every suffix" | possible with `π` but awkward | Z-function (10.03) |
| palindromes | borders do not see reversals | Manacher (10.04) |

## 5. Pitfalls

- Falling back with `k = π[k]` instead of `π[k − 1]` — off by one, loops forever or skips borders.
- Running KMP with `k = m` without falling back first: the next comparison reads `pattern[m]`.
- Gluing `pattern + text` without a separator: a match may cross the boundary.
- The shortest period always exists (`p = n` at worst); "is a repetition" additionally needs `n mod p = 0`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`prefix_function.hpp`](../../../cpp/include/strings/prefix_function.hpp) | [`prefix_function_test.cpp`](../../../cpp/tests/strings/prefix_function_test.cpp) |
| C# | [`PrefixFunction.cs`](../../../csharp/src/Algorithms/Strings/PrefixFunction.cs) | [`PrefixFunctionTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/PrefixFunctionTests.cs) |
| Java | [`PrefixFunction.java`](../../../java/src/main/java/algorithms/strings/PrefixFunction.java) | [`PrefixFunctionTest.java`](../../../java/src/test/java/algorithms/strings/PrefixFunctionTest.java) |

Implemented: `prefix_function`, `kmp_search`, `count_prefix_occurrences`, `borders`, `shortest_period` and
`prefix_automaton`. Tests check `π` against the definition, search against `compare` at every position, counts,
borders and periods against brute force, and the automaton against "longest prefix that is a suffix of what was read".

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1753 · String Matching](https://cses.fi/problemset/task/1753) | String Algorithms | KMP search |
| [CSES 1732 · Finding Borders](https://cses.fi/problemset/task/1732) | String Algorithms | the border chain |
| [LeetCode 459 · Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/) | Easy | `n mod (n − π[n − 1]) = 0` |
| [LeetCode 1392 · Longest Happy Prefix](https://leetcode.com/problems/longest-happy-prefix/) | Hard | `π[n − 1]` |
| [LeetCode 214 · Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) | Hard | `π` of `s + '#' + reverse(s)` |
| [Codeforces 126B · Password](https://codeforces.com/problemset/problem/126/B) | 1700 | a border that also occurs inside |
| [Codeforces 432D · Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) | 2000 | occurrence counts of every border |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1112 · Required Substring](https://cses.fi/problemset/task/1112) | String Algorithms | [09.01](../../09-dynamic-programming/01-state-design/README.md) | DP over the automaton, complement |
| [LeetCode 3008 · Find Beautiful Indices in the Given Array II](https://leetcode.com/problems/find-beautiful-indices-in-the-given-array-ii/) | Hard | [01.04](../../01-core-techniques/04-two-pointers/README.md) | two KMP runs, then two pointers |
| [Codeforces 808G · Anthem of Berland](https://codeforces.com/problemset/problem/808/G) | 2300 | [09.01](../../09-dynamic-programming/01-state-design/README.md) | DP over automaton states with `?` |

## 8. Exercises

1. Compute `π` for `abacaba` and list all its borders.
2. What is the shortest period of `abcabca`? Is the string a repetition of a block?
3. Why is the total number of fallbacks in the prefix function at most `n`?
4. Design the DP for "count strings of length `n` over `a..z` that do not contain `p`".

<details>
<summary>Answers</summary>

1. `π = 0 0 1 0 1 2 3`; borders `aba` (3) and `a` (1).
2. `7 − π[6] = 7 − 4 = 3`; `7 mod 3 ≠ 0`, so it is not a repetition (`abc` repeated would need length 6 or 9).
3. `k` increases by at most 1 per character, never drops below 0, and every fallback decreases it by at least 1.
4. `dp[i][k]` = number of strings of length `i` whose longest prefix-of-`p` suffix has length `k < m`;
   `dp[i + 1][next[k][c]] += dp[i][k]` for every letter `c` with `next[k][c] < m`. Answer `Σ_k dp[n][k]`.

</details>

## References

- [cp-algorithms · Prefix function. Knuth–Morris–Pratt algorithm](https://cp-algorithms.com/string/prefix-function.html)
- [USACO Guide · String Searching](https://usaco.guide/adv/string-search)
- CLRS, chapter 32.4 · The Knuth-Morris-Pratt algorithm
