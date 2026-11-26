# 04.08 · Binary trie for XOR queries

> Store integers as their bit strings from the highest bit down, in a trie with two children per node. Because a
> higher bit outweighs all lower bits together, "which stored number gives the largest XOR with `x`?" is answered
> greedily: at every level take the child with the opposite bit if it exists. The same walk counts how many stored
> numbers give an XOR below a bound, all in `O(bits)` per query.

---

## 1. The idea

Fix a bit width `B` (30 for values below `2³⁰`, 60 for 64-bit inputs). Each node has children `0` and `1` and a
`count` of stored numbers below it, so deletions just decrement counts (a multiset).

**Maximum XOR with `x`.** From bit `B − 1` down: the XOR bit is 1 exactly when you take the child opposite to `x`'s
bit. Take it whenever it exists (count > 0) — any choice that makes this bit 1 beats every choice that makes it 0,
whatever the lower bits are. **Minimum XOR** takes the same bit instead.

![max-xor](images/max-xor.svg)

**Count `y` with `x ⊕ y < k`.** Walk the bits of `x` and `k` together. Where `k` has a 1, every `y` whose XOR bit is 0
here is already smaller — add the count of the child equal to `x`'s bit — and continue into the other child (XOR bit 1,
still tied). Where `k` has a 0, the XOR bit must be 0, so follow the child equal to `x`'s bit. Stop when the child is
missing.

| Question | Technique |
|---|---|
| max XOR of two array elements | insert all, query each (or query before inserting) |
| max XOR of a subarray | prefix XORs `p₀ … pₙ`: subarray XOR = `pᵢ ⊕ pⱼ` (01.06) |
| pairs with XOR `< k` / in `[L, R]` | `count_xor_less`, and `count(< R + 1) − count(< L)` |
| max XOR with values `≤ m` per query | offline: sort queries by `m`, insert values in order (01.01) |
| global XOR applied to the whole set | keep a lazy mask and XOR it into every query |

```mermaid
flowchart TD
    A["query x, bits from high to low"] --> B{"opposite bit child exists?"}
    B -- yes --> C["take it, XOR bit = 1"]
    B -- no --> D["take the same bit, XOR bit = 0"]
    C --> E{"more bits?"}
    D --> E
    E -- yes --> B
    E -- no --> F["reached the best partner"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| insert / erase / contains | `O(B)` | up to `B` new nodes per insert |
| max / min XOR, count XOR `< k` | `O(B)` | — |
| `n` values | `O(n · B)` | `O(n · B)` nodes |

## 3. When to use

| Signal | Use |
|---|---|
| "maximum XOR of two numbers", "maximum XOR subarray" | binary trie (with prefix XORs for subarrays) |
| "count pairs with XOR less than / in a range" | `count_xor_less` |
| a multiset with insertions, deletions and "max XOR with x" | binary trie with counts |
| "minimum XOR pair" | minimum query (or sort and check neighbours) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| maximum XOR of **any subset** | the trie only pairs two values | XOR basis (03.17) |
| maximum of `x ⊕ y` with `y` in an index range `[l, r]` | the trie holds all values | persistent trie (Phase 7) or offline sorting |
| sums or other operations instead of XOR | the greedy only works for XOR | other structures (sorted sets, segment trees) |
| values above `2⁶²` in Java `long` | sign bit | treat values as unsigned or split them |

## 5. Pitfalls

- The bit width must cover the largest value **and** the query value.
- Querying an empty trie: either forbid it or insert a 0 first (prefix-XOR problems insert `p₀ = 0`).
- For "pairs `i < j`", query before inserting the current value to avoid pairing an element with itself.
- Memory: `n · B` nodes with two `int`s each; `2 · 10⁵ × 30` is fine, `10⁶ × 60` is not.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`binary_trie.hpp`](../../../cpp/include/trees/binary_trie.hpp) | [`binary_trie_test.cpp`](../../../cpp/tests/trees/binary_trie_test.cpp) |
| C# | [`BinaryTrie.cs`](../../../csharp/src/Algorithms/Trees/BinaryTrie.cs) | [`BinaryTrieTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/BinaryTrieTests.cs) |
| Java | [`BinaryTrie.java`](../../../java/src/main/java/algorithms/trees/BinaryTrie.java) | [`BinaryTrieTest.java`](../../../java/src/test/java/algorithms/trees/BinaryTrieTest.java) |

Implemented: `BinaryTrie(bits)` as a multiset with `insert`, `erase`, `contains`, `size`, `max_xor`, `min_xor`,
`count_xor_less`. Tests run 4 000 random operations on 10-bit values against a plain list.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 421 · Maximum XOR of Two Numbers in an Array](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | Medium | query before inserting |
| [Codeforces 706D · Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) | 1800 | multiset with counts |
| [Codeforces 923C · Perfect Security](https://codeforces.com/problemset/problem/923/C) | 1800 | minimum XOR, then erase the partner |
| [Library Checker set_xor_min · Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min) | data_structure | insert, erase, minimum XOR |
| [Codeforces 817E · Choosing The Commander](https://codeforces.com/problemset/problem/817/E) | 2000 | count XOR below a bound with deletions |
| [LeetCode 1803 · Count Pairs With XOR in a Range](https://leetcode.com/problems/count-pairs-with-xor-in-a-range/) | Hard | `count(< high + 1) − count(< low)` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1655 · Maximum Xor Subarray](https://cses.fi/problemset/task/1655) | Bitwise Operations | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix XORs, maximum pair |
| [Codeforces 665E · Beautiful Subarrays](https://codeforces.com/problemset/problem/665/E) | 2100 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | count prefix pairs with XOR `≥ k` |
| [Codeforces 282E · Sausage Maximization](https://codeforces.com/problemset/problem/282/E) | 2200 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix in the trie, suffix as the query |
| [LeetCode 1707 · Maximum XOR With an Element From Array](https://leetcode.com/problems/maximum-xor-with-an-element-from-array/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | queries sorted by the limit, offline insertion |

## 8. Exercises

1. What is the maximum XOR of two elements of `{3, 10, 5, 25, 2, 8}`?
2. Why is the greedy "take the opposite bit if possible" optimal?
3. How do you get the maximum XOR of a **subarray** with the trie?
4. How do you count pairs `i < j` with `aᵢ ⊕ aⱼ < k` without counting an element with itself?

<details>
<summary>Answers</summary>

1. `28` (`5 ⊕ 25`).
2. A 1 in bit `b` is worth `2ᵇ`, more than all lower bits together (`2ᵇ − 1`), so the decision at a higher bit never
   depends on the lower ones.
3. Insert the prefix XORs starting with `p₀ = 0`; for each `pⱼ`, query the maximum XOR with the previous prefixes —
   `pᵢ ⊕ pⱼ` is the XOR of `a[i+1 .. j]`.
4. Process the array left to right: add `count_xor_less(aⱼ, k)` and only then insert `aⱼ`.

</details>

## References

- [USACO Guide · XOR Basis (related subset-XOR technique)](https://usaco.guide/adv/xor-basis)
- [Codeforces · A Beautiful Technique for Some XOR Related Problems (DrSwad)](https://codeforces.com/blog/entry/68953)
