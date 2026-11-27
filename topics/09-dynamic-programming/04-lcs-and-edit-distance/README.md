# 09.04 · LCS and edit distance

> Two sequences, and a question about aligning them: the longest common subsequence, or the fewest insertions,
> deletions and replacements turning one into the other. The state is a pair of prefixes `(i, j)`; each cell looks at
> three neighbours. `O(nm)` time, `O(min(n, m))` memory if only the value is needed, and the full table walked
> backwards gives the alignment itself.

---

## 1. The idea

```
lcs[i][j]  = lcs[i−1][j−1] + 1                         if a[i] = b[j]
           = max(lcs[i−1][j], lcs[i][j−1])               otherwise
edit[i][j] = min(edit[i−1][j] + 1,                      delete a[i]
                 edit[i][j−1] + 1,                      insert b[j]
                 edit[i−1][j−1] + (a[i] ≠ b[j]))        replace or keep
base: lcs[0][*] = lcs[*][0] = 0;  edit[i][0] = i, edit[0][j] = j
```

![table](images/table.svg)

**Rebuilding.** Start at `(n, m)`; on equal characters go diagonally and record the character, otherwise step to the
neighbour that produced the value.

**Relatives.**

| Problem | Reduction |
|---|---|
| longest palindromic subsequence | `lcs(s, reverse(s))` (or an interval DP, 09.06) |
| shortest common supersequence | `n + m − lcs` |
| deletions to make two strings equal | `n + m − 2 · lcs` |
| number of times `t` occurs as a subsequence of `s` | `ways[i][j] = ways[i−1][j] + [s_i = t_j] · ways[i−1][j−1]` |
| two permutations | LIS (09.03) in `O(n log n)` |

```mermaid
flowchart TD
    A["two sequences, align / compare"] --> B["state = (prefix of a, prefix of b)"]
    B --> C{"what is compared?"}
    C -- "common part" --> D["LCS: diagonal + 1 or max"]
    C -- "cost to transform" --> E["edit distance: min of 3"]
    D --> F["walk back from (n, m) to rebuild"]
    E --> F
```

## 2. Complexity

| Need | Time | Memory |
|---|---|---|
| value only | `O(nm)` | `O(min(n, m))` with two rows |
| the alignment | `O(nm)` | `O(nm)` (or Hirschberg: `O(n + m)`) |
| bit-parallel LCS | `O(nm / 64)` | `O(m / 64)` |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum operations to turn `a` into `b`" | edit distance |
| "longest common subsequence / delete to make equal" | LCS |
| spelling correction, diff tools, DNA alignment | edit distance with costs |
| palindromic subsequences | LCS with the reverse |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| common **substring** (contiguous) | different recurrence | `best[i][j] = best[i−1][j−1] + 1` or reset; or hashing / suffix structures (phase 10) |
| `n, m ≈ 10⁵` | `10¹⁰` cells | permutations → LIS; small alphabet → bitsets |
| only "is `a` a subsequence of `b`" | DP is overkill | two pointers (01.04) |

## 5. Pitfalls

- Mixing 0-based strings with 1-based table indices.
- Rolling arrays for edit distance: the left neighbour must be from the current row, the diagonal from the previous.
- Reconstruction with tie-breaking that does not match the recurrence.
- Memory `n · m` ints for `n = m = 10⁴` is 400 MB; keep two rows when the answer is just a number.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sequence_alignment.hpp`](../../../cpp/include/dynamic_programming/sequence_alignment.hpp) | [`sequence_alignment_test.cpp`](../../../cpp/tests/dynamic_programming/sequence_alignment_test.cpp) |
| C# | [`SequenceAlignment.cs`](../../../csharp/src/Algorithms/DynamicProgramming/SequenceAlignment.cs) | [`SequenceAlignmentTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/SequenceAlignmentTests.cs) |
| Java | [`SequenceAlignment.java`](../../../java/src/main/java/algorithms/dp/SequenceAlignment.java) | [`SequenceAlignmentTest.java`](../../../java/src/test/java/algorithms/dp/SequenceAlignmentTest.java) |

Implemented: `lcs_length` (two rows), `lcs_string` (full table + walk back), `edit_distance` (two rows) and
`longest_palindromic_subsequence`. Tests compare LCS with all subsequences of short random strings and edit distance
with the plain exponential recursion.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1143 · Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) | Medium | the LCS table |
| [CSES 1639 · Edit Distance](https://cses.fi/problemset/task/1639) | Dynamic Programming | three transitions |
| [CSES 3403 · Longest Common Subsequence](https://cses.fi/problemset/task/3403) | Dynamic Programming | print the sequence |
| [LeetCode 583 · Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/) | Medium | `n + m − 2 · lcs` |
| [LeetCode 516 · Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) | Medium | LCS with the reverse |
| [LeetCode 1092 · Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/) | Hard | rebuild a supersequence |
| [LeetCode 115 · Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) | Hard | counting occurrences |
| [Codeforces 1446B · Catching Cheaters](https://codeforces.com/problemset/problem/1446/B) | 1800 | best-scoring pair of substrings |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1458 · Max Dot Product of Two Subsequences](https://leetcode.com/problems/max-dot-product-of-two-subsequences/) | Hard | [09.01](../01-state-design/README.md) | non-empty choice, `−∞` start states |

## 8. Exercises

1. Fill the LCS table for `ABC` and `AC` and read the answer.
2. Why does edit distance need `edit[i][0] = i` instead of 0?
3. How do you count the deletions needed to make `a` and `b` equal?
4. Turn LCS into "longest common **substring**". What changes?

<details>
<summary>Answers</summary>

1. Rows `A`, `B`, `C` against columns `A`, `C`: `[1 1]`, `[1 1]`, `[1 2]`; answer 2 (`AC`).
2. Turning `i` characters into the empty string takes `i` deletions.
3. `n + m − 2 · lcs(a, b)`: everything outside the common subsequence is deleted from one side or the other.
4. Keep `best[i][j] = best[i−1][j−1] + 1` on equal characters and **0** otherwise; the answer is the maximum cell,
   not the corner.

</details>

## References

- [Wikipedia · Longest common subsequence](https://en.wikipedia.org/wiki/Longest_common_subsequence)
- [Wikipedia · Levenshtein distance](https://en.wikipedia.org/wiki/Levenshtein_distance)
- [USACO Guide · Paths on Grids (LCS section)](https://usaco.guide/gold/paths-grids)
