# 10.09 · Lyndon factorisation

> A Lyndon word is a string that is strictly smaller than all of its proper suffixes — equivalently, than all of its
> non-trivial rotations: `ab`, `aab`, `abb`, `aabab`. Every string splits **uniquely** into a non-increasing sequence of
> Lyndon words (Chen–Fox–Lyndon), and Duval's algorithm finds that split in `O(n)` time with `O(1)` extra memory. The
> same loop gives the minimal rotation (10.10), the minimal suffix, and generates de Bruijn sequences.

---

## 1. The idea

**Theorem (Chen–Fox–Lyndon).** Every string `s` has exactly one factorisation `s = w₁ w₂ … w_k` with every `w_i` a
Lyndon word and `w₁ ≥ w₂ ≥ … ≥ w_k`. For example `abbaabbaab = abb · aabb · aab`.

**Duval's algorithm.** Keep three indices: `i` (start of the unfinished part), `j` (next character to read) and `k`
(the character `s[j]` is compared with). Invariant: `s[i, j) = wʳ · w'`, where `w` is a Lyndon word of length `j − k`
and `w'` is a proper prefix of `w`.

| Comparison | Meaning | Action |
|---|---|---|
| `s[k] = s[j]` | the periodic pattern continues | `k++`, `j++` |
| `s[k] < s[j]` | `s[i, j]` becomes one longer Lyndon word | `k = i`, `j++` |
| `s[k] > s[j]` (or end) | the pattern cannot continue | emit the `r` copies of `w`, restart at the leftover `w'` |

![duval](images/duval.svg)

Every character is compared at most twice before it is emitted (the leftover `w'` is shorter than `w`), so the whole
pass is `O(n)`.

| Use | How |
|---|---|
| Lyndon factorisation | Duval |
| minimal rotation | Duval on `s + s`, last factor starting before `n` (10.10) |
| minimal suffix of every prefix | a variant of the same loop |
| all Lyndon words of length `≤ n` in order | Duval's generator: repeat periodically, drop the trailing maximal letters, increment |
| de Bruijn sequence `B(k, n)` | concatenate, in order, the Lyndon words whose length divides `n` |

```mermaid
flowchart TD
    A["i = 0"] --> B["j = i + 1, k = i"]
    B --> C{"j < n and s[k] ≤ s[j]?"}
    C -- "s[k] < s[j]" --> D["k = i, j++"]
    C -- "s[k] = s[j]" --> E["k++, j++"]
    D --> C
    E --> C
    C -- no --> F["emit s[i, i + j − k) while i ≤ k; i += j − k"]
    F --> G{"i < n?"}
    G -- yes --> B
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| Duval factorisation | `O(n)` (`≤ 4n` comparisons) | `O(1)` besides the output |
| Lyndon words of length `≤ n` over `k` letters | `O(n)` amortised per word | `O(n)` |
| de Bruijn sequence `B(k, n)` | `O(kⁿ)` | `O(kⁿ)` |

## 3. When to use

| Signal | Use |
|---|---|
| lexicographically smallest rotation, canonical form of a necklace | 10.10 (Duval on `s + s`) |
| "split into pieces so that the concatenation is lexicographically …" | Lyndon factorisation |
| largest / smallest suffix of a string or of every prefix | Duval's loop on the right order |
| a shortest string containing every word of length `n` | de Bruijn via Lyndon words |
| enumerate necklaces or aperiodic strings | Lyndon word generation |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| general substring order questions | factorisation describes only the greedy split | suffix array (10.06) |
| the de Bruijn sequence must avoid some words | Lyndon concatenation is fixed | Euler circuit on the de Bruijn graph (06.10) |
| comparing rotations of many strings pairwise | factorising each pair | canonical forms + hashing (10.01) |

## 5. Pitfalls

- Resetting `k` to `i + 1` instead of `i` on `s[k] < s[j]`.
- Emitting the leftover `w'` as a factor — it is re-scanned from `i` instead.
- "Smaller than all suffixes" must be **strict**: `abab` is not Lyndon (it equals its rotation by 2).
- For the maximal suffix, flip every comparison — the loop is not symmetric otherwise.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`lyndon.hpp`](../../../cpp/include/strings/lyndon.hpp) | [`lyndon_test.cpp`](../../../cpp/tests/strings/lyndon_test.cpp) |
| C# | [`Lyndon.cs`](../../../csharp/src/Algorithms/Strings/Lyndon.cs) | [`LyndonTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/LyndonTests.cs) |
| Java | [`Lyndon.java`](../../../java/src/main/java/algorithms/strings/Lyndon.java) | [`LyndonTest.java`](../../../java/src/test/java/algorithms/strings/LyndonTest.java) |

Implemented: `is_lyndon`, `lyndon_factorization` (Duval), `lyndon_words` (all Lyndon words up to length `n`) and
`de_bruijn`. Tests compare the factorisation with "take the longest Lyndon prefix" greedily, the generator with a
filtered enumeration of all words, and check that every window of the de Bruijn sequence is distinct.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker lyndon_factorization · Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | string | Duval |
| [LeetCode 1163 · Last Substring in Lexicographical Order](https://leetcode.com/problems/last-substring-in-lexicographical-order/) | Hard | the maximal suffix with the same three-index loop |

### Mix (with earlier topics)

Lyndon factorisation is mostly a building block; its contest applications appear through the minimal rotation —
see the problems of [10.10](../10-minimum-rotation/README.md). De Bruijn problems are listed under
[06.10](../../06-graph-algorithms/10-euler-paths/README.md), where the Euler circuit construction is used.

## 8. Exercises

1. Factorise `cbaba` and `aabaab`.
2. Why is `aab` a Lyndon word but `aba` is not?
3. Generate all binary Lyndon words of length `≤ 3` in order and build `B(2, 3)` from them.
4. Why does Duval never emit the leftover `w'`?

<details>
<summary>Answers</summary>

1. `c · b · ab · a`; `aab · aab`.
2. The suffixes of `aab` are `ab`, `b`, both larger; `aba` has the suffix `a < aba`.
3. `0, 001, 01, 011, 1`; the lengths dividing 3 are 1 and 3: `0 001 011 1 = 00010111`, which contains every binary word
   of length 3 once cyclically.
4. `w'` is a proper prefix of `w` and may still grow into a larger Lyndon word together with what follows; it is
   re-scanned starting from `i`.

</details>

## References

- [cp-algorithms · Lyndon factorization](https://cp-algorithms.com/string/lyndon_factorization.html)
- Duval, J.-P. · Factorizing words over an ordered alphabet (1983)
- [Wikipedia · De Bruijn sequence](https://en.wikipedia.org/wiki/De_Bruijn_sequence)
