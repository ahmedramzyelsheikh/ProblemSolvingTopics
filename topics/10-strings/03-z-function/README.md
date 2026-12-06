# 10.03 · Z-function

> `z[i]` is the length of the longest common prefix of `s` and its suffix starting at `i`. One left-to-right pass that
> reuses the rightmost match found so far (the **Z-box**) computes all of them in `O(n)`. It answers "how far does the
> pattern match from here?" for every position at once: pattern matching, periods, and comparing every suffix with the
> whole string.

---

## 1. The idea

`z[i] = max { k : s[0, k) = s[i, i + k) }`, with `z[0] = n` by convention (some texts use 0).

**The Z-box.** Keep `[left, right)`, the match `s[left, right) = s[0, right − left)` with the largest `right` found so
far. For a new `i < right`, the characters `s[i, right)` are a copy of `s[i − left, right − left)`, so
`z[i] ≥ min(right − i, z[i − left])`. Start from that value and extend by direct comparison. Every successful
comparison moves `right` forward, so the whole pass is `O(n)`.

![z-function](images/z-function.svg)

**Matching.** Compute `z` of `pattern + separator + text`; a text position `i` is a match when its `z` value is
`≥ |pattern|`. The separator (here `−1`, which no character equals) stops matches from crossing into the pattern.

| Question | With `z` |
|---|---|
| occurrences of `p` in `t` | `z(p + # + t)[m + 1 + i] ≥ m` |
| how long `p` matches at every position of `t` | `z(p + # + t)[m + 1 + i]` |
| periods `p` of `s` (`s[i] = s[i + p]`) | `p + z[p] = n` |
| `s` = block repeated | smallest `p` with `n mod p = 0` and `p + z[p] = n` |
| sum of the LCPs of `s` with all its suffixes | `Σ z[i]` |
| does a suffix of `s` equal a prefix? | `i + z[i] = n` |

```mermaid
flowchart TD
    A["i = 1 .. n − 1"] --> B{"i < right?"}
    B -- yes --> C["z[i] = min(right − i, z[i − left])"]
    B -- no --> D["z[i] = 0"]
    C --> E["while s[z[i]] = s[i + z[i]]: z[i]++"]
    D --> E
    E --> F{"i + z[i] > right?"}
    F -- yes --> G["left = i, right = i + z[i]"]
    F -- no --> A
    G --> A
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| Z-function | `O(n)` | `O(n)` |
| search / match lengths | `O(n + m)` | `O(n + m)` |

## 3. When to use

| Signal | Use |
|---|---|
| compare the whole string with each of its suffixes | `z` directly |
| "how long does `p` match starting at every `i`?" | `z(p + # + t)` |
| all periods / all borders | `i + z[i] = n` |
| check whether removing a prefix leaves something that starts like `s` | `z[k]` for the removed length `k` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a stream of text characters | `z` needs the whole string | prefix function (10.02) |
| an automaton for a DP | `z` has no transitions | prefix function automaton (10.02) |
| many patterns | one pass per pattern | Aho–Corasick (10.05) |
| LCP of two arbitrary suffixes | `z` compares with the start only | suffix array + LCP (10.06), hashing (10.01) |

## 5. Pitfalls

- Using `z[i − left]` without the `min` with `right − i`: the copy is only known inside the box.
- Forgetting to move the box after extending, which makes the algorithm quadratic.
- No separator between pattern and text — a "match" may run past the end of the pattern.
- The `z[0]` convention differs between sources; check before summing.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`z_function.hpp`](../../../cpp/include/strings/z_function.hpp) | [`z_function_test.cpp`](../../../cpp/tests/strings/z_function_test.cpp) |
| C# | [`ZFunction.cs`](../../../csharp/src/Algorithms/Strings/ZFunction.cs) | [`ZFunctionTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/ZFunctionTests.cs) |
| Java | [`ZFunction.java`](../../../java/src/main/java/algorithms/strings/ZFunction.java) | [`ZFunctionTest.java`](../../../java/src/test/java/algorithms/strings/ZFunctionTest.java) |

Implemented: generic `z_function` (strings or integer sequences), `z_search`, `match_lengths` and
`smallest_full_period`. Tests compare `z` with a direct common-prefix count at every position, and search, match
lengths and periods with brute force on random binary strings.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1733 · Finding Periods](https://cses.fi/problemset/task/1733) | String Algorithms | `i + z[i] = n` |
| [LeetCode 2223 · Sum of Scores of Built Strings](https://leetcode.com/problems/sum-of-scores-of-built-strings/) | Hard | `Σ z[i]` |
| [LeetCode 3031 · Minimum Time to Revert Word to Initial State II](https://leetcode.com/problems/minimum-time-to-revert-word-to-initial-state-ii/) | Hard | first `i = k·t` with `i + z[i] = n` |
| [Codeforces 535D · Tavas and Malekas](https://codeforces.com/problemset/problem/535/D) | 1900 | overlapping placements agree via `z` |
| [Codeforces 526D · Om Nom and Necklace](https://codeforces.com/problemset/problem/526/D) | 2200 | `(AB)^k A` prefixes from `z` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2107 · String Functions](https://cses.fi/problemset/task/2107) | String Algorithms | [10.02](../02-prefix-function/README.md) | both functions side by side |
| [Codeforces 1968G1 · Division + LCP (easy version)](https://codeforces.com/problemset/problem/1968/G1) | 1900 | [01.02](../../01-core-techniques/02-binary-search/README.md), [01.09](../../01-core-techniques/09-greedy/README.md) | binary search on the LCP, greedy cut count |
| [Codeforces 1051E · Vasya and Big Integers](https://codeforces.com/problemset/problem/1051/E) | 2600 | [09.01](../../09-dynamic-programming/01-state-design/README.md), [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | compare pieces with bounds via `z`, DP with prefix sums |

## 8. Exercises

1. Compute `z` for `aaabaab`.
2. Using `z`, list all periods of `abaab` + `aba` = `abaababa`.
3. Why can `z[i]` be copied from `z[i − left]` only up to `right − i`?
4. How many character comparisons can fail during the whole algorithm?

<details>
<summary>Answers</summary>

1. `7 2 1 0 2 1 0`.
2. `z = 8 0 1 3 0 3 0 1`; `i + z[i] = 8` for `i = 5, 7`, plus `n` itself: periods `5, 7, 8`.
3. Only `s[left, right)` is known to equal `s[0, right − left)`; past `right` the characters are unknown and may differ.
4. At most one per `i` (each extension loop stops at its first mismatch), so at most `n − 1`.

</details>

## References

- [cp-algorithms · Z-function and its calculation](https://cp-algorithms.com/string/z-function.html)
- [USACO Guide · String Searching](https://usaco.guide/adv/string-search)
