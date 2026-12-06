# 10.05 · Aho–Corasick

> Put all patterns in a trie (04.07) and add to every node a **suffix link**: the longest proper suffix of its string
> that is also in the trie. The result is an automaton that reads the text once and, at every position, knows the
> longest pattern prefix ending there — KMP (10.02) for many patterns at once. Occurrences of `k` patterns of total
> length `m` in a text of length `n` are found in `O(n + m·Σ + occurrences)`.

---

## 1. The idea

Every node `v` of the trie spells a string `str(v)`. Define

| Link | Points to |
|---|---|
| suffix link `link(v)` | the node of the longest proper suffix of `str(v)` that is a trie node |
| dictionary link `dict(v)` | the nearest node on the suffix-link chain where a pattern ends |
| transition `go(v, c)` | the child `c` if it exists, else `go(link(v), c)` (the root goes to itself) |

The links are computed in **BFS order**, so a node's suffix link (shallower) is always ready:
`link(child(v, c)) = go(link(v), c)`. Filling the missing transitions turns the trie into a complete automaton:
reading `c` from state `v` lands in the longest suffix of `str(v) + c` that is a trie node.

![automaton](images/automaton.svg)

**Which patterns end at position `i`?** Exactly those on the suffix-link chain of the current state. Walking the
dictionary links lists them in `O(1 + count)`. **How often does every pattern occur?** Count how many times each state
is visited, then push the counts up the suffix-link tree in reverse BFS order: a pattern occurs once for every visit
of a state in its suffix-link subtree.

| Task | How |
|---|---|
| does any pattern occur? | `matches(state) > 0` at some step |
| all occurrences | dictionary links at every step |
| occurrence count of every pattern | visit counts summed over the suffix-link tree |
| count / build strings that avoid all patterns | DP over `(length, state)` with forbidden states (09.01) |
| patterns arriving online | rebuild groups of size `2^k` (binary grouping) |

```mermaid
flowchart TD
    A["insert all patterns into a trie"] --> B["BFS from the root"]
    B --> C["link(child) = go(link(v), c); missing go(v, c) = go(link(v), c)"]
    C --> D["matches(v) = patterns ending at v + matches(link(v))"]
    D --> E{"query"}
    E -- occurrences --> F["walk the text, follow dictionary links"]
    E -- counts --> G["count visits, add up the suffix-link tree"]
    E -- DP --> H["states = trie nodes, avoid matches > 0"]
```

## 2. Complexity

| Step | Time | Memory |
|---|---|---|
| build | `O(m · Σ)` (total pattern length `m`) | `O(m · Σ)` |
| scan the text | `O(n)` | — |
| list all occurrences | `O(n + occurrences)` | — |
| counts of all patterns | `O(n + m)` | `O(m)` |

The number of occurrences can be `Θ(n · √m)` with distinct patterns (and `Θ(n·k)` with duplicates); count instead of
listing when only totals matter.

## 3. When to use

| Signal | Use |
|---|---|
| a dictionary of many patterns and one long text | Aho–Corasick |
| "how many times does each of these words appear?" | visit counts over the suffix-link tree |
| count strings of length `n` that avoid / contain a set of words | DP over the automaton |
| the same with `n` up to `10¹⁸` | matrix exponentiation over states (03.16) |
| a stream of characters, any pattern ending now? | `matches(state)` |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a single pattern | a full trie is overkill | KMP (10.02) or Z (10.03) |
| the patterns are substrings of the text itself, many queries | the automaton is built from the queries | suffix array (10.06), suffix automaton (10.07) |
| a large alphabet (e.g. `10⁵` symbols) | `m · Σ` transition table | maps for children, follow links lazily without completing `go` |
| patterns change all the time | rebuilding is `O(m Σ)` | binary grouping of automata, or hashing by length |

## 5. Pitfalls

- Computing suffix links in DFS order: the link of the parent may not exist yet. Use BFS.
- Reporting only the pattern at the current node — patterns ending at **suffix-link ancestors** occur too.
- Following plain suffix links instead of dictionary links to list matches: `O(depth)` per character.
- Duplicate patterns end at the same node; keep a list of ids, not one id.
- Overflow when the counts are summed: up to `n · k` with duplicated patterns.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`aho_corasick.hpp`](../../../cpp/include/strings/aho_corasick.hpp) | [`aho_corasick_test.cpp`](../../../cpp/tests/strings/aho_corasick_test.cpp) |
| C# | [`AhoCorasick.cs`](../../../csharp/src/Algorithms/Strings/AhoCorasick.cs) | [`AhoCorasickTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/AhoCorasickTests.cs) |
| Java | [`AhoCorasick.java`](../../../java/src/main/java/algorithms/strings/AhoCorasick.java) | [`AhoCorasickTest.java`](../../../java/src/test/java/algorithms/strings/AhoCorasickTest.java) |

Implemented: `AhoCorasick` (`add`, `build`, `go`, `link`, `matches`, `count_occurrences`, `find_all`). Tests compare
counts and every occurrence with a direct search for random pattern sets, including duplicates, and check a DP over the
automaton ("strings of length `L` avoiding all patterns") against enumerating all strings.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2102 · Finding Patterns](https://cses.fi/problemset/task/2102) | String Algorithms | does each pattern occur? |
| [CSES 2103 · Counting Patterns](https://cses.fi/problemset/task/2103) | String Algorithms | occurrence counts over the suffix-link tree |
| [CSES 2104 · Pattern Positions](https://cses.fi/problemset/task/2104) | String Algorithms | first occurrence of each pattern |
| [Codeforces 1202E · You Are Given Some Strings...](https://codeforces.com/problemset/problem/1202/E) | 2400 | patterns ending / starting at each position (two automata) |
| [Codeforces 963D · Frequency of String](https://codeforces.com/problemset/problem/963/D) | 2500 | all occurrences of distinct patterns, `O(n √m)` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2781 · Length of the Longest Valid Substring](https://leetcode.com/problems/length-of-the-longest-valid-substring/) | Hard | [01.04](../../01-core-techniques/04-two-pointers/README.md) | shortest forbidden word ending here moves the left pointer |
| [Codeforces 86C · Genetic engineering](https://codeforces.com/problemset/problem/86/C) | 2500 | [09.01](../../09-dynamic-programming/01-state-design/README.md) | DP over (state, uncovered suffix length) |
| [Codeforces 696D · Legen...](https://codeforces.com/problemset/problem/696/D) | 2500 | [03.16](../../03-math/16-matrix-exponentiation/README.md) | max-plus matrix power over automaton states |
| [Codeforces 163E · e-Government](https://codeforces.com/problemset/problem/163/E) | 2800 | [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md), [07.02](../../07-range-queries/02-fenwick-tree/README.md) | toggle patterns: range add on the suffix-link tree |

## 8. Exercises

1. Build the automaton for `a, ab, bab` and list every suffix link.
2. In the diagram, which patterns end after reading `ushe`, and how are they found?
3. Why are the suffix links computed in BFS order?
4. Patterns `a, aa, aaa, …, a^k` and text `a^n`: how many occurrences are there, and what does that say about
   listing them?

<details>
<summary>Answers</summary>

1. Nodes `ε, a, ab, b, ba, bab`: `link(a) = ε`, `link(ab) = b`, `link(b) = ε`, `link(ba) = a`, `link(bab) = ab`.
2. The state is `she`; `she` itself is a pattern and its dictionary link is `he` — both end at position 3.
3. `link(child(v, c)) = go(link(v), c)` needs the link and transitions of a strictly shallower node; BFS processes
   nodes by depth.
4. About `n · k` — listing is `Θ(nk)`. Count with the suffix-link tree instead, in `O(n + m)`.

</details>

## References

- [cp-algorithms · Aho-Corasick algorithm](https://cp-algorithms.com/string/aho_corasick.html)
- [USACO Guide · String Searching](https://usaco.guide/adv/string-search)
- Aho, A. V. and Corasick, M. J. · Efficient string matching: an aid to bibliographic search (1975)
