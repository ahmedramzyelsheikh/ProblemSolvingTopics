# 04.07 · Tries

> A trie (prefix tree) stores a set of strings as a tree of characters: every root-to-node path spells a prefix, and
> strings that share a prefix share the path. Inserting or searching a word of length `L` takes `O(L)` no matter how
> many words are stored, and prefix questions — "how many words start with `te`?", autocomplete, longest common
> prefix — become one walk.

---

## 1. The idea

Each node has up to `Σ` children (26 for lowercase letters), stored as an array of indices (`−1` = absent) or a map.
Two counters per node answer most questions:

- `pass` — how many inserted words go **through** the node (= words with this prefix);
- `end` — how many inserted words **end** at the node (duplicates counted).

![trie](images/trie.svg)

| Operation | Walk |
|---|---|
| insert(w) | create missing children, `pass++` on the path, `end++` at the last node |
| count(w) | walk; `end` at the last node (0 if the walk falls off) |
| count_prefix(p) | walk; `pass` at the last node |
| erase(w) | if present, `pass−−` on the path and `end−−` at the last node |
| longest common prefix of all words | walk while a node has one child, no word ends, and `pass` = total |
| wildcard search (`.` matches anything) | DFS over all children at a wildcard |

```mermaid
flowchart TD
    A["set of strings + prefix questions"] --> B["trie: node = prefix, edge = next character"]
    B --> C["pass / end counters"]
    C --> D["count words, count prefixes, erase"]
    B --> E["DFS for wildcards / autocomplete in lexicographic order"]
    B --> F["insert all suffixes (small n): distinct substrings = nodes − 1"]
    B --> G["bits instead of letters: binary trie (04.08)"]
```

**Suffix trie.** Inserting every suffix of a string of length `n` creates one node per distinct substring
(`O(n²)` nodes), so it only fits small `n` (a few thousand); suffix automata and suffix arrays (Phase 10) do the same in
linear size.

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| insert / search / erase a word of length `L` | `O(L)` | up to `L` new nodes |
| all words, total length `S` | `O(S)` | `O(S · Σ)` with child arrays, `O(S)` with maps |
| autocomplete listing `k` words | `O(prefix + output)` | — |

## 3. When to use

| Signal | Use |
|---|---|
| "how many words start with …", autocomplete, search suggestions | trie with `pass` counts |
| replace each word by its shortest dictionary root | walk until the first `end` |
| many words searched in a grid / stream | trie to prune the search |
| wildcard queries over a dictionary | trie + DFS |
| distinct substrings of a short string | suffix trie |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only exact membership | trie memory overhead | hash set (02.05) |
| huge alphabets with child arrays | `Σ` integers per node | maps / sorted child lists, or hashing |
| total length `10⁶` with 26-int arrays | about 100 MB | reduce `Σ`, use maps, or compress chains |
| substring questions on a long string | suffix trie is `O(n²)` | suffix array / automaton, Z-function (Phase 10) |
| many patterns searched in a text at once | walking the trie from every position is `O(n · L)` | Aho–Corasick (Phase 10) |

## 5. Pitfalls

- Mixing up "word ends here" and "some word passes here".
- Allocating nodes with `new` for every character in Java/C# — store children in flat arrays or lists of arrays.
- Erasing a word that is not present (check `count` first) corrupts the counters.
- Characters outside the alphabet (`'A'`, digits) indexing out of bounds; validate or map them.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`trie.hpp`](../../../cpp/include/trees/trie.hpp) | [`trie_test.cpp`](../../../cpp/tests/trees/trie_test.cpp) |
| C# | [`Trie.cs`](../../../csharp/src/Algorithms/Trees/Trie.cs) | [`TrieTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/TrieTests.cs) |
| Java | [`Trie.java`](../../../java/src/main/java/algorithms/trees/Trie.java) | [`TrieTest.java`](../../../java/src/test/java/algorithms/trees/TrieTest.java) |

Implemented: `Trie` over lowercase letters with `insert`, `erase`, `count`, `count_prefix`, `node_count`. Tests run
5 000 random operations over a 3-letter alphabet against a multiset of words.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 14 · Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/) | Easy | walk while there is a single child |
| [LeetCode 208 · Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | Medium | insert, search, startsWith |
| [LeetCode 720 · Longest Word in Dictionary](https://leetcode.com/problems/longest-word-in-dictionary/) | Medium | every prefix must end a word |
| [LeetCode 648 · Replace Words](https://leetcode.com/problems/replace-words/) | Medium | first `end` on the walk |
| [LeetCode 1268 · Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/) | Medium | three smallest words under each prefix node |
| [LeetCode 211 · Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | Medium | DFS at wildcards |
| [LeetCode 2416 · Sum of Prefix Scores of Strings](https://leetcode.com/problems/sum-of-prefix-scores-of-strings/) | Hard | sum of `pass` along each word |
| [Codeforces 271D · Good Substrings](https://codeforces.com/problemset/problem/271/D) | 1800 | suffix trie counts distinct substrings |
| [LeetCode 1032 · Stream of Characters](https://leetcode.com/problems/stream-of-characters/) | Hard | trie of reversed words, walk the recent stream backwards |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 212 · Word Search II](https://leetcode.com/problems/word-search-ii/) | Hard | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | grid backtracking pruned by the trie |
| [Codeforces 514C · Watto and Mechanism](https://codeforces.com/problemset/problem/514/C) | 2000 | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | trie search with exactly one changed character |

## 8. Exercises

1. How many nodes (including the root) does the trie of `a`, `ab`, `abc`, `b` have?
2. Estimate the memory of a trie with child arrays of 26 `int`s for words of total length `10⁶`.
3. How do you find the longest common prefix of all inserted words with the counters?
4. How many distinct non-empty substrings does `aba` have, and how does a suffix trie count them?

<details>
<summary>Answers</summary>

1. 5: root, `a`, `ab`, `abc`, `b`.
2. Up to `10⁶ + 1` nodes × 26 × 4 bytes ≈ **104 MB**, plus the counters — too much for many judges.
3. From the root, move while the node has exactly one child, no word ends there, and its `pass` equals the number of
   words; the path walked is the prefix.
4. Five (`a`, `b`, `ab`, `ba`, `aba`). Insert the suffixes `aba`, `ba`, `a`: the trie gets 6 nodes, and each non-root
   node is one distinct substring.

</details>

## References

- [cp-algorithms · Aho–Corasick (the trie section)](https://cp-algorithms.com/string/aho_corasick.html)
- [Wikipedia · Trie](https://en.wikipedia.org/wiki/Trie)
