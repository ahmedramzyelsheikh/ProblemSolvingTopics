# 07.08 · Persistent segment tree

> A point update changes only the `O(log n)` nodes on one root-to-leaf path. Instead of overwriting them, create new
> copies and keep the old ones: every update returns a **new root**, and every old root still describes its version.
> Versions cost `O(log n)` memory each, and the difference of two versions answers order-statistic questions on any
> subarray online.

---

## 1. The idea

Store nodes in a pool: `sum`, `left`, `right`. Node `0` is a shared "empty" node whose children are itself.

```
update(node, lo, hi, i, x):
    if leaf: return new node(value)
    copy children; recurse into the half that contains i
    return new node(sum(left') + sum(right'), left', right')
```

![path copy](images/path-copy.svg)

**Versions over prefixes.** Build version `i + 1` from version `i` by adding `1` at the (compressed) value of `a[i]`.
Version `r` minus version `l` is then the count tree of the subarray `[l, r)`, without ever storing it:

```
kth(l, r, k):            descend both roots together
    c = count(left of root_r) − count(left of root_l)
    if k < c: go left       else: k −= c; go right
```

The same idea answers `count < x in [l, r)`, "distinct values in `[l, r)`" (version `r` keeps a `1` only at the last
occurrence of each value), and "value occurring more than `t` times".

```mermaid
flowchart TD
    A["need old versions, or a range's value distribution?"] --> B["path copying: new nodes per update"]
    B --> C["roots[v] for every version"]
    C --> D["query one version: ordinary segment tree query"]
    C --> E["subtract two versions: kth / count on [l, r)"]
    E --> F["online — no sorting of queries needed"]
```

**Persistent lazy propagation.** `push` would modify children shared with older versions, so copy each child before
pushing a tag into it (or keep the tags in the node and never push, "permanent tags").

## 2. Complexity

| Operation | Time | New nodes |
|---|---|---|
| build | `O(n)` | `2n − 1` |
| update | `O(log n)` | `⌈log₂ n⌉ + 1` |
| query one version | `O(log n)` | 0 |
| kth / count between two versions | `O(log n)` | 0 |

Memory: `2n + q·(log₂ n + 1)` nodes — for `n = q = 2 · 10⁵` about `4 · 10⁶` nodes. Reserve it up front.

## 3. When to use

| Signal | Use |
|---|---|
| "answer on version `k`", "copy array `k`", undo to any earlier state | persistent tree |
| `k`-th smallest / count `< x` in `[l, r)` online | prefix versions + subtraction |
| distinct values in a range, forced online | version `r` with last occurrences |
| tree paths root → `v` (count tree per node built from its parent) | persistent over the DFS order (04.01) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries are offline | memory and constant factor | offline sweep with Fenwick (07.02), Mo (07.07) |
| only static kth / count | `log n` nodes per element | wavelet matrix (07.13): less memory, faster |
| only the latest version is ever needed | persistence is wasted | ordinary segment tree (07.03) |
| updates must change subarrays of old versions in place | versions are immutable | rebuild, or reconsider the model |

## 5. Pitfalls

- Allocating nodes with `new` one by one: use one pool (vector / arrays) and integer indices.
- Forgetting node `0` must be its own children, so subtraction works on empty parts.
- Recursion depth is only `log n`, but `kth` must walk both versions in lockstep, not query each separately.
- Lazy tags without copying children corrupt old versions.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`persistent_segment_tree.hpp`](../../../cpp/include/range_queries/persistent_segment_tree.hpp) | [`persistent_segment_tree_test.cpp`](../../../cpp/tests/range_queries/persistent_segment_tree_test.cpp) |
| C# | [`PersistentSegmentTree.cs`](../../../csharp/src/Algorithms/RangeQueries/PersistentSegmentTree.cs) | [`PersistentSegmentTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/PersistentSegmentTreeTests.cs) |
| Java | [`PersistentSegmentTree.java`](../../../java/src/main/java/algorithms/rangequeries/PersistentSegmentTree.java), [`RangeKthSmallest.java`](../../../java/src/main/java/algorithms/rangequeries/RangeKthSmallest.java) | [`PersistentSegmentTreeTest.java`](../../../java/src/test/java/algorithms/rangequeries/PersistentSegmentTreeTest.java) |

Implemented: `PersistentSegmentTree` (`build`, `add`, `set` returning new roots, `query`, `kth_difference`) and
`RangeKthSmallest` (`kth`, `count_less` on `[l, r)` from prefix versions). Tests branch new versions from random old
ones, check every version against its own array copy, bound the nodes created per update, and compare kth / counts
with sorting.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1737 · Range Queries and Copies](https://cses.fi/problemset/task/1737) | Range Queries | copy an array version, update, sum |
| [Library Checker static_range_count_distinct · Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | data_structure | last occurrences per prefix version |
| [Codeforces 840D · Destiny](https://codeforces.com/problemset/problem/840/D) | 2500 | descend into children with count `> t` |
| [Codeforces 707D · Persistent Bookcase](https://codeforces.com/problemset/problem/707/D) | 2200 | return to any earlier version |
| [Codeforces 786C · Till I Collapse](https://codeforces.com/problemset/problem/786/C) | 2400 | descent on versions of first occurrences |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1227D2 · Optimal Subsequences (Hard Version)](https://codeforces.com/problemset/problem/1227/D2) | 1800 | [01.01](../../01-core-techniques/01-sorting/README.md) | versions by sorted order, `k`-th position |
| [Codeforces 893F · Subtree Minimum Query](https://codeforces.com/problemset/problem/893/F) | 2300 | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [04.04](../../04-trees-dsu-tries/04-euler-tour/README.md) | versions by depth, Euler-tour ranges, online |

## 8. Exercises

1. `n = 8`: how many nodes exist after `build` and five updates (count the null node)?
2. How do you answer "how many values in `[l, r)` are `< x`" online?
3. How does version `r` of "distinct values" change from version `r − 1`?
4. Why does ordinary lazy propagation break persistence?

<details>
<summary>Answers</summary>

1. `1 + 15 + 5 · 4 = 36`.
2. Prefix versions over compressed values; `count(root_r, [0, id(x))) − count(root_l, [0, id(x)))`.
3. Let `p` be the previous occurrence of `a[r − 1]`. Set position `r − 1` to `1`, and if `p` exists set position `p` to
   `0`. Then the answer for `[l, r)` is the sum over positions `≥ l` in version `r`.
4. `push` writes tags into child nodes that older versions also point to, changing their answers. Copy the children
   first, or use permanent tags that are only added along the query path.

</details>

## References

- [cp-algorithms · Persistent Segment Tree](https://cp-algorithms.com/data_structures/segment_tree.html#preserving-the-history-of-its-values-persistent-segment-tree)
- [USACO Guide · Persistent Data Structures](https://usaco.guide/adv/persistent)
- [Wikipedia · Persistent data structure](https://en.wikipedia.org/wiki/Persistent_data_structure)
