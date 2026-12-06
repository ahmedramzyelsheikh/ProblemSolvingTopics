# 10.08 · Palindromic tree

> A string of length `n` has at most `n` distinct non-empty palindromes, because each new character can create at most
> one new one — the longest palindromic suffix. The palindromic tree (**eertree**) keeps one node per distinct
> palindrome, edges "wrap with `c` on both sides" and suffix links to the longest proper palindromic suffix. It is built
> online in `O(n)` and gives distinct palindromes, how often each occurs, and the palindromes ending at every position.

---

## 1. The idea

**Why at most one new palindrome per character.** After appending `c`, every new palindrome is a suffix. If `P` is the
longest palindromic suffix and `Q` a shorter one, `Q` is also a prefix of `P` (reverse it), so it occurred earlier —
only `P` can be new.

**Structure.** Two roots: an imaginary one of length `−1` (wrapping it with `c` gives the one-letter palindrome `c`)
and the empty palindrome of length 0.

| Field | Meaning |
|---|---|
| `len(v)` | length of the palindrome |
| `next(v, c)` | the node `c + v + c` |
| `link(v)` | the longest proper palindromic suffix of `v` |
| `depth(v)` | number of palindromic suffixes of `v` = `depth(link(v)) + 1` |

**Adding `c` at position `i`.** Start from `last` (the longest palindromic suffix so far) and follow suffix links until
the palindrome `X` can be wrapped: `s[i − 1 − len(X)] = c`. If `cXc` is new, create it; its suffix link is found the same
way starting from `link(X)` (a one-letter palindrome links to the empty one). Then `last = cXc`.

![eertree](images/eertree.svg)

| Question | Answer |
|---|---|
| distinct palindromes | number of nodes − 2 |
| occurrences of every palindrome | count `last` per position, add counts up the suffix links in reverse creation order |
| palindromes ending at `i` | `depth(last)` after step `i` |
| longest palindrome ending at `i` | `len(last)` after step `i` |
| minimum palindromic factorisation | DP over the suffix-link chain with **series links** (`O(n log n)`) |

```mermaid
flowchart TD
    A["append c at position i"] --> B["X = last"]
    B --> C{"s[i − 1 − len(X)] = c?"}
    C -- no --> D["X = link(X)"]
    D --> C
    C -- yes --> E{"node cXc exists?"}
    E -- yes --> F["last = cXc"]
    E -- no --> G["create cXc; link = wrap from link(X) (or ε if length 1)"]
    G --> F
    F --> H["count[last]++"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build (all `n` characters) | `O(n)` amortised (`O(n Σ)` with arrays) | `n + 2` nodes |
| occurrence counts | `O(n)` | `O(n)` |
| per-position answers | `O(1)` per position, online | — |

The suffix-link walks are amortised: the length of `last` grows by at most 2 per character and every link step
shortens it.

## 3. When to use

| Signal | Use |
|---|---|
| distinct palindromic substrings | the number of nodes |
| "for each distinct palindrome, how many times / where" | counts over suffix links |
| palindromes ending (or starting) at each position | `depth`, `len` of `last` (reverse the string for starts) |
| split into the minimum number of palindromes, `n ≤ 10⁶` | eertree with series links |
| characters arrive online | `add(c)` one at a time |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only the longest palindrome or counts by position | the tree is more than needed | Manacher (10.04) |
| palindrome checks of arbitrary substrings | the tree does not answer `[l, r)` directly | Manacher (10.04), hashing (10.01) |
| characters are added at both ends | the basic tree is one-sided | a double-ended eertree |
| general (non-palindromic) substrings | not what it stores | suffix automaton (10.07) |

## 5. Pitfalls

- Forgetting the imaginary root of length `−1`: one-letter palindromes then have no parent.
- Setting the new node's edge **before** computing its suffix link: for `cXc` with `X = c…` the search would find the
  new node itself.
- Pushing counts up in an order where a node is processed after its suffix link — creation order reversed is safe.
- Treating the `depth` of the root nodes as 1; both roots have depth 0.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`palindromic_tree.hpp`](../../../cpp/include/strings/palindromic_tree.hpp) | [`palindromic_tree_test.cpp`](../../../cpp/tests/strings/palindromic_tree_test.cpp) |
| C# | [`PalindromicTree.cs`](../../../csharp/src/Algorithms/Strings/PalindromicTree.cs) | [`PalindromicTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/PalindromicTreeTests.cs) |
| Java | [`PalindromicTree.java`](../../../java/src/main/java/algorithms/strings/PalindromicTree.java) | [`PalindromicTreeTest.java`](../../../java/src/test/java/algorithms/strings/PalindromicTreeTest.java) |

Implemented: `PalindromicTree` (`add`, `distinct_palindromes`, `palindrome(node)`, `occurrences`,
`longest_suffix_palindromes`, `palindromes_ending_at`). Tests compare distinct palindromes with their counts, and the
per-position answers, with checking every substring.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 3138 · All Palindromes](https://cses.fi/problemset/task/3138) | String Algorithms | `len(last)` after every character |
| [Codeforces 835D · Palindromic characteristics](https://codeforces.com/problemset/problem/835/D) | 1900 | degree of every distinct palindrome via its half, times its count |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 132 · Palindrome Partitioning II](https://leetcode.com/problems/palindrome-partitioning-ii/) | Hard | [09.01](../../09-dynamic-programming/01-state-design/README.md) | DP over the palindromes ending at each position |
| [LeetCode 2472 · Maximum Number of Non-overlapping Palindrome Substrings](https://leetcode.com/problems/maximum-number-of-non-overlapping-palindrome-substrings/) | Hard | [09.01](../../09-dynamic-programming/01-state-design/README.md) | shortest palindrome of length `≥ k` ending at `i`, DP |
| [Codeforces 932G · Palindrome Partition](https://codeforces.com/problemset/problem/932/G) | 2900 | [09.01](../../09-dynamic-programming/01-state-design/README.md) | interleave `s` with its reverse, series-link DP |

## 8. Exercises

1. Build the tree for `abacaba` and list the nodes with their suffix links.
2. Why can a single character add at most one new distinct palindrome?
3. How do you count the palindromes **starting** at every position?
4. In `aaaa`, how many times does `aa` occur, and how does the counting pass find it?

<details>
<summary>Answers</summary>

1. `a → ε`, `b → ε`, `aba → a`, `c → ε`, `aca → a`, `bacab → b`, `abacaba → aba`: 7 palindromes.
2. All new palindromes are suffixes; any palindromic suffix shorter than the longest one is a prefix of it, hence an
   earlier occurrence.
3. Build the tree for the reversed string; palindromes ending at `n − 1 − i` in the reverse start at `i`.
4. 3 times. `last` visits `a, aa, aaa, aaaa` once each; pushing counts down the chain `aaaa → aaa → aa → a` gives
   `aa` the counts of `aa`, `aaa` and `aaaa`: `1 + 1 + 1 = 3`.

</details>

## References

- [Codeforces · Palindromic tree: behind the scenes](https://codeforces.com/blog/entry/13959)
- [Rubinchik, M. and Shur, A. M. · EERTREE: An Efficient Data Structure for Processing Palindromes in Strings](https://arxiv.org/abs/1506.04862)
- [Wikipedia · Palindrome tree](https://en.wikipedia.org/wiki/Palindrome_tree)
