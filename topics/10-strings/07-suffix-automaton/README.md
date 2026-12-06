# 10.07 · Suffix automaton

> The suffix automaton of `s` is the smallest deterministic automaton that accepts exactly the substrings of `s`. It
> has at most `2n − 1` states and `3n − 4` transitions, is built **online** one character at a time in `O(n)`, and
> each state groups the substrings that end at the same set of positions. That grouping turns "for every distinct
> substring…" into a loop over `O(n)` states: distinct substrings, occurrence counts, first positions, the longest
> common substring of two strings.

---

## 1. The idea

For a substring `t`, `endpos(t)` is the set of positions where an occurrence of `t` ends. Substrings with the same
`endpos` form one **state**. Inside a state the strings are suffixes of one another with consecutive lengths
`len(link(v)) + 1 … len(v)`; the **suffix link** of `v` points to the state of the longest suffix that ends in more
places.

![states](images/states.svg)

| Fact | Consequence |
|---|---|
| a state holds `len(v) − len(link(v))` distinct substrings | distinct substrings `= Σ (len(v) − len(link(v)))` |
| suffix links form a tree rooted at the empty string | `|endpos(v)|` = number of prefix-ending states in `v`'s subtree |
| reading `t` from the root reaches `t`'s state, or falls off | `contains(t)` in `O(|t|)` |
| every state is reached by exactly the strings of its class | DP over the DAG of transitions counts paths = substrings |

**Adding a character `c`** (`last` = the state of the whole current string):

1. Create `cur` with `len = len(last) + 1`.
2. Walk suffix links from `last`, adding the transition `c → cur` until a state `p` already has a `c`-edge.
3. If none has one, `link(cur) = root`. Otherwise let `q = go(p, c)`. If `len(p) + 1 = len(q)`, `link(cur) = q`.
4. Otherwise **clone** `q`: the clone gets `len(p) + 1`, `q`'s transitions and link; redirect the `c`-edges that
   pointed to `q` along the chain to the clone; `link(q) = link(cur) = clone`.

```mermaid
flowchart TD
    A["extend(c): cur, len = len(last) + 1"] --> B["p = last; while p has no c-edge: add c → cur, p = link(p)"]
    B --> C{"p exists?"}
    C -- no --> D["link(cur) = root"]
    C -- yes --> E{"len(p) + 1 = len(q), q = go(p, c)?"}
    E -- yes --> F["link(cur) = q"]
    E -- no --> G["clone q with len(p) + 1; redirect c-edges; link(q) = link(cur) = clone"]
    D --> H["last = cur"]
    F --> H
    G --> H
```

**Occurrences.** Give every non-clone state the count 1 (it ends a prefix), then add counts from children to parents
in decreasing `len` — this is `|endpos|`. **Longest common substring with `t`**: walk `t`, following suffix links on a
missing edge (exactly like Aho–Corasick, 10.05) and keep the current matched length.

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build | `O(n · Σ)` with arrays, `O(n log Σ)` with maps | `≤ 2n − 1` states |
| contains / count / first occurrence of `t` | `O(|t|)` | — |
| distinct substrings | `O(n)` | — |
| longest common substring with `t` | `O(|t|)` amortised | — |

## 3. When to use

| Signal | Use |
|---|---|
| the string is built online, queries in between | extend one character at a time |
| counts over **distinct** substrings with their occurrence counts | loop over states with `|endpos|` |
| `k`-th substring in order (distinct or with repetitions) | DP over the transition DAG, then walk |
| longest common substring of two strings, or of `s` with many `t` | walk `t` in the automaton of `s` |
| substrings of several strings at once | generalised automaton (reset `last` per string) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| you need suffixes in sorted order or LCPs of arbitrary suffixes | the automaton does not sort | suffix array (10.06) |
| one pattern search in one text | build cost and memory | KMP (10.02) |
| large alphabets with tight memory | `Σ` transitions per state | maps per state, or a suffix array |
| palindromes | the automaton does not see reversals | Manacher (10.04), palindromic tree (10.08) |

## 5. Pitfalls

- Forgetting to copy the transitions **and** the link into the clone.
- Giving clones an occurrence count of 1 — they do not end a new prefix.
- Propagating occurrence counts in creation order instead of decreasing `len` (a clone can be created after its child).
- `2n` states × `Σ = 26` integers is a lot of memory for `n = 10⁶`; size arrays accordingly.
- Expecting the states to be in topological order of transitions — sort by `len` instead.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`suffix_automaton.hpp`](../../../cpp/include/strings/suffix_automaton.hpp) | [`suffix_automaton_test.cpp`](../../../cpp/tests/strings/suffix_automaton_test.cpp) |
| C# | [`SuffixAutomaton.cs`](../../../csharp/src/Algorithms/Strings/SuffixAutomaton.cs) | [`SuffixAutomatonTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/SuffixAutomatonTests.cs) |
| Java | [`SuffixAutomaton.java`](../../../java/src/main/java/algorithms/strings/SuffixAutomaton.java) | [`SuffixAutomatonTest.java`](../../../java/src/test/java/algorithms/strings/SuffixAutomatonTest.java) |

Implemented: `SuffixAutomaton` (`find`, `contains`, `count_occurrences`, `first_occurrence`,
`count_distinct_substrings`, `longest_common_substring`). Tests check the `2n − 1` state bound, distinct substrings
against a set, and counts, first positions and common substrings against brute force.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 128B · String](https://codeforces.com/problemset/problem/128/B) | 2100 | `k`-th substring with repetitions: DP over states |
| [Codeforces 427D · Match & Catch](https://codeforces.com/problemset/problem/427/D) | 2200 | shortest substring unique in both strings |
| [Codeforces 316G3 · Good Substrings](https://codeforces.com/problemset/problem/316/G3) | 2400 | occurrence counts in several strings per state |
| [Codeforces 452E · Three strings](https://codeforces.com/problemset/problem/452/E) | 2400 | generalised automaton, counts per string, range add over lengths |
| [Codeforces 235C · Cyclical Quest](https://codeforces.com/problemset/problem/235/C) | 2700 | rotations as a sliding window walk |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1780G · Delicious Dessert](https://codeforces.com/problemset/problem/1780/G) | 2400 | [03.03](../../03-math/03-factorization-and-divisors/README.md) | occurrence count divisible by length, per state |
| [Codeforces 666E · Forensic Examination](https://codeforces.com/problemset/problem/666/E) | 3100 | [07.10](../../07-range-queries/10-segment-tree-merging/README.md), [08.01](../../08-advanced-trees/01-lca-and-binary-lifting/README.md) | merge segment trees up the link tree, jump to the right state |
| [Codeforces 1037H · Security](https://codeforces.com/problemset/problem/1037/H) | 3200 | [07.10](../../07-range-queries/10-segment-tree-merging/README.md) | endpos sets as merged segment trees |

## 8. Exercises

1. Build the automaton of `abcbc` by hand and compare with the diagram. When is the clone created?
2. Why does the automaton of `aaaa` have only 5 states?
3. How do you count the occurrences of every distinct substring in one pass?
4. Why must occurrence counts be pushed up in decreasing order of `len`?

<details>
<summary>Answers</summary>

1. Adding the second `b` (position 3): the walk from `abc` reaches the root, whose `b`-edge goes to the state of `ab`
   (`len 2 ≠ 0 + 1`), so `b` is split off as a clone with `len 1`. Adding the last `c` splits `{c, bc}` off the state of `abc` as a second clone.
2. Every substring `aᵏ` ends at a different set of positions `{k − 1, …, 3}`, so each has its own state; no clones are
   needed: root + 4.
3. Every state `v` holds `len(v) − len(link(v))` substrings, all with the same count `|endpos(v)|`; compute the counts
   once (push up the link tree) and loop over the states.
4. A state's suffix link always has a strictly smaller `len`, so decreasing `len` processes every child before its
   parent; creation order fails because a clone (the parent) can be created after its children.

</details>

## References

- [cp-algorithms · Suffix Automaton](https://cp-algorithms.com/string/suffix-automaton.html)
- [USACO Guide · String Suffix Structures](https://usaco.guide/adv/string-suffix)
- Blumer, A. et al. · The smallest automaton recognizing the subwords of a text (1985)
