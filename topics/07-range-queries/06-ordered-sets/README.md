# 07.06 · Ordered sets and order statistics

> An ordered set answers "how many elements are smaller than x?" (rank) and "what is the k-th smallest?" (select) while
> elements are inserted and erased. Libraries give you ordered sets without rank (`std::set`, `TreeSet`, `SortedSet`);
> for rank and select in contests the standard tool is a **Fenwick tree over the value range** (compressed if needed),
> or `__gnu_pbds::tree` in C++.

---

## 1. The idea

Keep `count[v]` = how many copies of value `v` are present, inside a Fenwick tree (07.02):

| Operation | Fenwick call |
|---|---|
| insert / erase `v` | `add(v, ±1)` |
| rank: elements `< v` | `prefix(v)` |
| elements in `[lo, hi)` | `prefix(hi) − prefix(lo)` |
| `k`-th smallest (0-based) | binary descent: smallest `v` with `prefix(v + 1) > k` |

![kth](images/kth-descent.svg)

Values must be small integers: compress them first (01.07) when they are large or not integers — this needs all values
in advance (**offline**). Fully online with arbitrary values: a balanced BST with subtree sizes (treap, Phase 8) or
`pbds`.

| Language | Ordered set | Rank / select |
|---|---|---|
| C++ | `std::set`, `std::multiset` | `__gnu_pbds::tree<…, tree_order_statistics_node_update>` (`order_of_key`, `find_by_order`) |
| Java | `TreeSet`, `TreeMap` (floor / ceiling) | Fenwick over compressed values |
| C# | `SortedSet<T>` (`GetViewBetween`) | Fenwick over compressed values |

```mermaid
flowchart TD
    A["dynamic multiset with rank / k-th queries"] --> B{"values known in advance?"}
    B -- yes --> C["compress (01.07) → Fenwick of counts"]
    B -- "no, but bounded small" --> C
    B -- "no, arbitrary" --> D["pbds tree (C++) or treap (Phase 8)"]
    A --> E{"only min / max / predecessor?"}
    E -- yes --> F["std::set / TreeSet / SortedSet, or a heap (02.06)"]
```

## 2. Complexity

| Operation | Fenwick of counts | Balanced BST |
|---|---|---|
| insert / erase | `O(log U)` | `O(log n)` |
| rank / count in range | `O(log U)` | `O(log n)` |
| `k`-th | `O(log U)` | `O(log n)` |
| memory | `O(U)` (universe) | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "median / k-th of a changing set" | order statistics |
| "how many earlier elements are smaller" | rank queries while scanning |
| Josephus-style removals by position | `k`-th with deletions |
| sliding window median | insert / erase + `k`-th |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only the minimum / maximum | rank is overkill | heap (02.06) or `std::set` |
| `k`-th smallest in an arbitrary **subarray** | the set has no position information | persistent segment tree / wavelet tree (next batch) |
| static array, single query | — | `nth_element` / quickselect |

## 5. Pitfalls

- Forgetting compression: values up to `10⁹` as Fenwick indices.
- 0-based vs 1-based `k`.
- Erasing a value that is not present (check the count first).
- Java `TreeSet` drops duplicates — use `TreeMap<value, count>` for multisets.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`ordered_set.hpp`](../../../cpp/include/range_queries/ordered_set.hpp) | [`ordered_set_test.cpp`](../../../cpp/tests/range_queries/ordered_set_test.cpp) |
| C# | [`OrderedMultiset.cs`](../../../csharp/src/Algorithms/RangeQueries/OrderedMultiset.cs) | [`OrderedMultisetTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/OrderedMultisetTests.cs) |
| Java | [`OrderedMultiset.java`](../../../java/src/main/java/algorithms/rangequeries/OrderedMultiset.java) | [`OrderedMultisetTest.java`](../../../java/src/test/java/algorithms/rangequeries/OrderedMultisetTest.java) |

Implemented: `OrderedMultiset(universe)` on the Fenwick tree of 07.02 (`insert`, `erase`, `count`, `count_less`,
`count_in`, `kth`, `size`). Tests run 20 000 random operations against `std::multiset` / a sorted list.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1749 · List Removals](https://cses.fi/problemset/task/1749) | Range Queries | remove the `k`-th remaining element |
| [CSES 2163 · Josephus Problem II](https://cses.fi/problemset/task/2163) | Sorting and Searching | `k`-th with wrap-around |
| [Library Checker predecessor_problem · Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem) | data_structure | next / previous present value |
| [LeetCode 1649 · Create Sorted Array through Instructions](https://leetcode.com/problems/create-sorted-array-through-instructions/) | Hard | rank of smaller and larger |
| [Codeforces 1354D · Multiset](https://codeforces.com/problemset/problem/1354/D) | 1900 | tight memory: counts + descent |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1076 · Sliding Window Median](https://cses.fi/problemset/task/1076) | Sliding Window Problems | [01.05](../../01-core-techniques/05-sliding-window/README.md), [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | window insert/erase, median by `k`-th |
| [LeetCode 480 · Sliding Window Median](https://leetcode.com/problems/sliding-window-median/) | Hard | [01.05](../../01-core-techniques/05-sliding-window/README.md), [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | the same with doubles |
| [CSES 1144 · Salary Queries](https://cses.fi/problemset/task/1144) | Range Queries | [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | compress values of all updates and queries |

## 8. Exercises

1. The multiset `{1, 1, 3, 4, 4, 4, 6, 7}`: what are `count_less(4)`, `count_in(2, 5)` and `kth(5)`?
2. Values up to `10⁹`, `2 · 10⁵` operations, all known in advance. How do you size the Fenwick tree?
3. Why does the binary descent find the `k`-th element in `O(log U)` instead of `O(log² U)`?

<details>
<summary>Answers</summary>

1. `count_less(4) = 3`, `count_in(2, 5) = 4` (3, 4, 4, 4), `kth(5) = 4` (0-based).
2. Collect every value that appears, sort and deduplicate (01.07): at most `2 · 10⁵` indices.
3. It reads each `tree[position + 2ʲ]` once while going down the powers of two, reusing the prefix accumulated so far,
   instead of binary searching on full prefix-sum queries.

</details>

## References

- [cp-algorithms · Fenwick Tree](https://cp-algorithms.com/data_structures/fenwick.html)
- [USACO Guide · Point Update Range Sum (order statistics section)](https://usaco.guide/gold/PURS)
- [Codeforces · C++ STL: Policy based data structures](https://codeforces.com/blog/entry/11080)
