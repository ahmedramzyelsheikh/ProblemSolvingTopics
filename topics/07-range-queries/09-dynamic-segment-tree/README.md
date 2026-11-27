# 07.09 · Dynamic segment tree

> When positions range over `[0, 10⁹)` or `[−10¹⁸, 10¹⁸)` and the operations are not known in advance, you cannot
> allocate `4·range` nodes or compress coordinates. Create a node only the first time a path reaches it: memory is
> `O(updates · log range)` and every operation stays `O(log range)`.

---

## 1. The idea

Start with a single root covering `[low, high)`. Children are indices into a node pool, `-1` (or `0`) meaning "not
created yet"; a missing child behaves like an all-zero subtree.

```
add(p, d):     walk from the root; create a missing child before stepping into it; add d on the way
query(l, r):   ordinary recursion; a missing node contributes 0
mid = lo + (hi − lo) / 2       (safe for negatives and for 10¹⁸)
```

![created nodes](images/created-nodes.svg)

**Binary descent** works as in an ordinary segment tree: `lower_bound(t)` walks down using the left child's sum and
returns the first position whose prefix total reaches `t` — the `k`-th element of a multiset over a huge universe.

**Lazy tags.** For range assignments or additions, create both children inside `push`: a covered node keeps the tag,
and nodes are created only on the `O(log range)` boundary paths of each update.

```mermaid
flowchart TD
    A["huge coordinate range"] --> B{"all operations known in advance?"}
    B -- yes --> C["compress coordinates (01.07) + ordinary tree"]
    B -- no --> D["dynamic segment tree"]
    D --> E{"range updates?"}
    E -- no --> F["create children on point paths"]
    E -- yes --> G["create both children in push"]
```

## 2. Complexity

| Operation | Time | New nodes |
|---|---|---|
| point add | `O(log R)` | `≤ log₂ R` |
| range query | `O(log R)` | 0 |
| range update with lazy tags | `O(log R)` | `O(log R)` |
| `lower_bound` | `O(log R)` | 0 |

`R = high − low`. With `10⁵` updates over `10⁹` positions: about `3 · 10⁶` nodes; over `10¹⁸`: about `6 · 10⁶`.

## 3. When to use

| Signal | Use |
|---|---|
| coordinates up to `10⁹` / `10¹⁸`, online or interactive operations | dynamic tree |
| order statistics of a multiset of huge values | counts + `lower_bound` |
| interval sets (add / remove / query a range) on a huge line | dynamic tree with assignment tags |
| many small trees over the same value range | dynamic trees, ready for merging (07.10) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| all coordinates are known before answering | pointers and allocation are slower | compress (01.07) + Fenwick / segment tree |
| only a sorted set of disjoint intervals | a tree is overkill | an ordered map of intervals |
| memory limit is tight and `log R ≈ 60` | ~60 nodes per update | compress, or process offline |

## 5. Pitfalls

- `(lo + hi) / 2` with negative bounds truncates toward zero; for `lo = −3, hi = −2` it gives `mid = −2 = hi` and
  the left child equals the parent. Use `lo + (hi − lo) / 2`.
- Holding a reference into the node vector while creating a node: the vector may reallocate. Re-read by index.
- Recursion that creates children during a *query*: queries must treat missing nodes as zero, not create them.
- Underestimating memory: reserve `updates · (log₂ R + 1)` nodes.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dynamic_segment_tree.hpp`](../../../cpp/include/range_queries/dynamic_segment_tree.hpp) | [`dynamic_segment_tree_test.cpp`](../../../cpp/tests/range_queries/dynamic_segment_tree_test.cpp) |
| C# | [`DynamicSegmentTree.cs`](../../../csharp/src/Algorithms/RangeQueries/DynamicSegmentTree.cs) | [`DynamicSegmentTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/DynamicSegmentTreeTests.cs) |
| Java | [`DynamicSegmentTree.java`](../../../java/src/main/java/algorithms/rangequeries/DynamicSegmentTree.java) | [`DynamicSegmentTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/DynamicSegmentTreeTest.java) |

Implemented: `DynamicSegmentTree(low, high)` with `add`, `query` and `lower_bound`, iterative updates and a node pool.
Tests use coordinates up to `±10¹²` (checking the node count) and random negative ranges against an ordered map of
points.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1144 · Salary Queries](https://cses.fi/problemset/task/1144) | Range Queries | counts over salaries up to `10⁹`, no compression |
| [LeetCode 493 · Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | Hard | count earlier values `> 2x` in a huge range |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 327 · Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) | Hard | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums up to `±10¹⁵` |
| [LeetCode 732 · My Calendar III](https://leetcode.com/problems/my-calendar-iii/) | Hard | [07.04](../04-lazy-propagation/README.md) | range add, global maximum |
| [LeetCode 715 · Range Module](https://leetcode.com/problems/range-module/) | Hard | [07.04](../04-lazy-propagation/README.md) | range assign 0 / 1, "all ones" query |
| [LeetCode 699 · Falling Squares](https://leetcode.com/problems/falling-squares/) | Hard | [07.04](../04-lazy-propagation/README.md) | range assign max height |
| [Codeforces 915E · Physical Education Lessons](https://codeforces.com/problemset/problem/915/E) | 2300 | [07.04](../04-lazy-propagation/README.md) | range assign over `10⁹` days, tight memory |

## 8. Exercises

1. Coordinates `[0, 10⁹)`, `10⁵` point updates. Bound the number of nodes.
2. Why can a query create no nodes, while an update must?
3. With all queries known in advance, which approach is usually better, and why?
4. What does `lower_bound(t)` return when the total is below `t`?

<details>
<summary>Answers</summary>

1. Depth `⌈log₂ 10⁹⌉ = 30`; each update creates at most 30 nodes: `1 + 3 · 10⁶`.
2. A missing node is an all-zero subtree, so a query can return `0` for it. An update must store a non-zero value,
   so the nodes on its path have to exist.
3. Coordinate compression (01.07) + an array-based tree: `O(n)` memory, no allocation, better cache behaviour.
4. `high` — one past the last position — in this implementation; the caller checks it.

</details>

## References

- [cp-algorithms · Dynamic segment tree](https://cp-algorithms.com/data_structures/segment_tree.html#dynamic-segment-tree)
- [USACO Guide · Sparse Segment Trees](https://usaco.guide/plat/sparse-segtree)
- [Codeforces · Efficient and easy segment trees (Al.Cash)](https://codeforces.com/blog/entry/18051)
