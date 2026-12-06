# Phase 10 · Strings

Phase 2 used strings as keys in hash maps; this phase looks inside them. It starts with the tools that compare
substrings and find patterns in linear time — hashing, the prefix function, the Z-function and Manacher's palindromes —
and continues with the structures that answer questions about **all** substrings at once: Aho–Corasick for many
patterns, suffix arrays and suffix automata, the palindromic tree, and the Lyndon factorisation behind minimal
rotations.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Polynomial string hashing](01-string-hashing/README.md) | compare substrings in `O(1)`, LCP by binary search, Rabin–Karp, safe hashing modulo `2⁶¹ − 1` |
| 02 | [Prefix function and KMP](02-prefix-function/README.md) | borders, periods, exact matching, prefix counts and the automaton for DPs |
| 03 | [Z-function](03-z-function/README.md) | match lengths at every position, periods, comparing every suffix with the string |
| 04 | [Manacher's algorithm](04-manacher/README.md) | all palindromic radii in `O(n)`, longest and counts, `O(1)` palindrome checks |
| 05 | [Aho–Corasick](05-aho-corasick/README.md) | many patterns in one pass; occurrence counts; DP over the automaton |
| 06 | [Suffix array and LCP](06-suffix-array/README.md) | sorted suffixes in `O(n log n)`, Kasai's LCP, distinct substrings, `k`-th substring |
| 07 | [Suffix automaton](07-suffix-automaton/README.md) | the minimal automaton of all substrings: counts, occurrences, longest common substring |
| 08 | [Palindromic tree](08-palindromic-tree/README.md) | every distinct palindrome with its occurrence count in `O(n)` |
| 09 | [Lyndon factorisation](09-lyndon-factorization/README.md) | Duval's algorithm and the unique factorisation into non-increasing Lyndon words |
| 10 | [Minimum rotation](10-minimum-rotation/README.md) | the lexicographically smallest cyclic shift in `O(n)` |

| Question | Tool |
|---|---|
| are these two substrings equal? | hashing (10.01), suffix array + LCP (10.06) |
| where does one pattern occur? | KMP (10.02), Z (10.03), hashing |
| where do many patterns occur? | Aho–Corasick (10.05) |
| palindromes around every centre | Manacher (10.04) |
| distinct palindromes and their counts | palindromic tree (10.08) |
| distinct substrings, `k`-th substring, LCPs of suffixes | suffix array (10.06), suffix automaton (10.07) |
| longest common substring of two strings | suffix automaton (10.07), suffix array of `s + # + t` |
| smallest rotation / canonical form of a cycle | minimum rotation (10.10), Lyndon factorisation (10.09) |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
