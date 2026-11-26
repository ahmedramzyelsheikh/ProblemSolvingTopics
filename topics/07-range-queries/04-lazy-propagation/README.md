# 07.04 · Lazy propagation

> Range updates would touch `O(n)` leaves. Lazy propagation applies an update to the `O(log n)` nodes that cover the
> range and leaves a **tag** on each, meaning "this change still has to reach my children". Tags are pushed down only
> when a later operation needs to go deeper. The art is in defining tags that **compose**: two pending updates must
> merge into one.

---

## 1. The idea

Every node stores its summary (here sum, min and max) and its pending tag (here "assign to `x`" and/or "add `d`").

| Step | What happens |
|---|---|
| update reaches a node fully inside the range | change the node's summary directly, store the tag, stop |
| update or query must go below a tagged node | **push**: apply the tag to both children, clear it |
| after updating children | recompute the node from its children (**pull**) |

![tags](images/tags.svg)

**Tag algebra.** A tag must act on a summary (`sum += d · len`, `min += d`) and compose with an older tag:

| New \ old | add `e` | assign `y` (then add `e`) |
|---|---|---|
| add `d` | add `e + d` | assign `y`, then add `e + d` |
| assign `x` | assign `x` | assign `x` |

General pattern: summaries form a monoid, tags form a monoid acting on it (AtCoder's `lazy_segtree`); affine maps
`x → ax + b` cover add, multiply and assign at once.

```mermaid
flowchart TD
    A["range update [l, r)"] --> B["recursive descent from the root"]
    B --> C{"node inside [l, r)?"}
    C -- yes --> D["apply tag to node summary, compose with its tag"]
    C -- "partially" --> E["push tag to children"]
    E --> F["recurse into both children"]
    F --> G["pull: node = merge(children)"]
    C -- "disjoint" --> H["return"]
```

## 2. Complexity

| Operation | Time |
|---|---|
| range update | `O(log n)` |
| range query | `O(log n)` |
| memory | `4n` nodes with summary + tag |

## 3. When to use

| Signal | Use |
|---|---|
| "add v to every element in [l, r]" plus range sums / minima | lazy segment tree |
| "set every element in [l, r] to v" | assign tag |
| flips of 0/1 ranges with counts | flip tag (count = len − count) |
| arithmetic progressions added to ranges | tag = (first term, difference) |
| affine updates `a·x + b` | affine tag (Library Checker range_affine_range_sum) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| range add with **point** queries only | heavy machinery | Fenwick on differences (07.02) |
| range add + range sum only | still heavy | two Fenwick trees (07.02) |
| `a[i] = min(a[i], x)` on ranges with sums | tags do not compose with sums | segment tree beats (next batch) |
| offline queries on a static array | updates absent | sparse table / prefix sums |

## 5. Pitfalls

- Forgetting to push before descending, or to pull after.
- Composing tags in the wrong order (assign must reset a pending add; a later add stacks on an assign).
- Sum updates need the node length: `sum += d · len`.
- Recursion with `4n` arrays: size them `4n`, not `2n`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`lazy_segment_tree.hpp`](../../../cpp/include/range_queries/lazy_segment_tree.hpp) | [`lazy_segment_tree_test.cpp`](../../../cpp/tests/range_queries/lazy_segment_tree_test.cpp) |
| C# | [`LazySegmentTree.cs`](../../../csharp/src/Algorithms/RangeQueries/LazySegmentTree.cs) | [`LazySegmentTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/LazySegmentTreeTests.cs) |
| Java | [`LazySegmentTree.java`](../../../java/src/main/java/algorithms/rangequeries/LazySegmentTree.java) | [`LazySegmentTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/LazySegmentTreeTest.java) |

Implemented: `LazySegmentTree` with `range_add`, `range_assign` and `query` returning `(sum, min, max)`. Tests mix
random adds and assigns with queries on 100 random arrays and compare with a plain array.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1735 · Range Updates and Sums](https://cses.fi/problemset/task/1735) | Range Queries | add and assign with sums |
| [LeetCode 2569 · Handling Sum Queries After Update](https://leetcode.com/problems/handling-sum-queries-after-update/) | Hard | flip tag on a 0/1 array |
| [Codeforces 52C · Circular RMQ](https://codeforces.com/problemset/problem/52/C) | 2200 | range add, range min on a circle |
| [CSES 1736 · Polynomial Queries](https://cses.fi/problemset/task/1736) | Range Queries | add an arithmetic progression |
| [Library Checker range_affine_range_sum · Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | data_structure | affine tags modulo 998244353 |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 242E · XOR on Segment](https://codeforces.com/problemset/problem/242/E) | 2000 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | one counter per bit, flip tag per bit |
| [Codeforces 558E · A Simple Task](https://codeforces.com/problemset/problem/558/E) | 2300 | [01.01](../../01-core-techniques/01-sorting/README.md) | counting sort of a substring with 26 assign trees |
| [Codeforces 1114F · Please, another Queries on Array?](https://codeforces.com/problemset/problem/1114/F) | 2400 | [03.05](../../03-math/05-euler-totient/README.md), [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | product and prime-mask tags, totient of a range product |

## 8. Exercises

1. A node of length 4 has sum 10, tag "add 2". It receives "assign 5" and then "add 1". What are its sum and tag?
2. Why must assign clear a pending add, but add must not clear a pending assign?
3. Design the tag for "flip bits in [l, r)" with "count ones in [l, r)".
4. How many nodes can a range update touch in the worst case?

<details>
<summary>Answers</summary>

1. After assign: sum 20, tag (assign 5, add 0); after add 1: sum 24, tag (assign 5, add 1).
2. Assign overwrites the values, so any earlier pending add is irrelevant; an add after an assign must still be applied
   on top of the assigned value.
3. Tag = flip flag (xor); applying it sets `count = len − count`; two flips cancel.
4. About `4 log₂ n`: at most two partially covered nodes per level plus their fully covered children.

</details>

## References

- [cp-algorithms · Segment Tree (range updates, lazy propagation)](https://cp-algorithms.com/data_structures/segment_tree.html)
- [USACO Guide · Range Update Range Query](https://usaco.guide/plat/RURQ)
- [AtCoder Library · lazy_segtree documentation](https://atcoder.github.io/ac-library/production/document_en/lazysegtree.html)
