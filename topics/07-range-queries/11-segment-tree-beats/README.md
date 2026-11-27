# 07.11 · Segment tree beats

> Range `chmin` (`a[i] = min(a[i], x)`) cannot be a normal lazy tag: the change in the sum depends on how many
> elements exceed `x`. Segment tree beats stores the maximum, its count and the **strict second maximum**: when
> `x` lies between them only the maximums change and the node takes a tag; otherwise it recurses. An amortised
> argument shows the recursion is cheap — `O((n + q) log n)` for chmin + sum, `O(log² n)` amortised with additions.

---

## 1. The idea

Every node stores `sum`, `max1`, `max2` (largest value `< max1`, or `−∞`), `cnt_max`, the mirrored `min1`, `min2`,
`cnt_min`, and a pending `add`.

```
chmin(node, x):
    if max1 ≤ x: return                                  break condition
    if max2 < x and node inside the range:               tag condition
        sum −= (max1 − x) · cnt_max; max1 = x; return
    push; recurse into both children; pull               otherwise
```

![chmin cases](images/chmin-cases.svg)

**Why it is fast.** Count distinct values inside each node. A recursion that passes the tag condition stops; one that
fails it (`x ≤ max2`) merges at least `max1` and `max2` into one value, lowering the node's distinct count. Each
update can only increase these counts on the `O(log n)` boundary nodes, so the total recursion is bounded by
`O((n + q) log n)`.

**Push.** A child's maximum may exceed its parent's after a parent tag, so `push` applies the pending add first, then
`chmin(child, parent.max1)` and `chmax(child, parent.min1)` — both of which hit the tag condition immediately.

**Edge cases.** When a node holds one or two distinct values, `max1` and `min1` (or `max2` and `min1`) are the same
numbers: update them together (see `apply_chmin`).

**The general pattern ("beats").** For an update that is not a tag, find a *break* condition (nothing changes) and a
*tag* condition (the change is uniform enough to describe in the node), and prove that falling through both
decreases some potential. Range `mod` (prune when `max < m`, each element at least halves) and range `√` (prune when
`max ≤ 1`) follow the same shape.

```mermaid
flowchart TD
    A["range update that is not a simple tag"] --> B{"break: does nothing change here?"}
    B -- yes --> R["return"]
    B -- no --> C{"tag: uniform change describable in the node?"}
    C -- yes --> T["apply tag, return"]
    C -- no --> D["push, recurse, pull"]
    D --> E["prove a potential drops each time"]
```

## 2. Complexity

| Operations | Amortised time |
|---|---|
| chmin, chmax + sum / max / min queries | `O((n + q) log n)` |
| + range add | `O((n + q) log² n)` (fast in practice) |
| range mod with max pruning + point set | `O((n + q) log n log V)` |
| memory | about 9 values per node, `4n` nodes |

## 3. When to use

| Signal | Use |
|---|---|
| `a[i] = min(a[i], x)` / `max(a[i], x)` on ranges with sums | beats with max / second max |
| range `mod`, `√`, `÷`, gcd — values shrink quickly | pruning on max (or "all equal") |
| chmin and add mixed, sums queried | full beats with min and max sides |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only min / max queries after chmin (no sums) | chmin is then a plain tag | lazy propagation (07.04) |
| only assignments and additions | ordinary tags compose | lazy propagation (07.04) |
| operations are offline and simple | — | sort + sweep, or sqrt blocks (07.05) |

## 5. Pitfalls

- `max2` must be strictly smaller than `max1`; equal values belong to `cnt_max`.
- `−∞` / `+∞` sentinels must survive `+ add` without overflow: skip them when adding.
- Forgetting to update `min1` / `min2` inside `apply_chmin` when the node has one or two distinct values.
- Pushing the add *after* the chmin tags gives wrong children.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`segment_tree_beats.hpp`](../../../cpp/include/range_queries/segment_tree_beats.hpp) | [`segment_tree_beats_test.cpp`](../../../cpp/tests/range_queries/segment_tree_beats_test.cpp) |
| C# | [`SegmentTreeBeats.cs`](../../../csharp/src/Algorithms/RangeQueries/SegmentTreeBeats.cs) | [`SegmentTreeBeatsTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/SegmentTreeBeatsTests.cs) |
| Java | [`SegmentTreeBeats.java`](../../../java/src/main/java/algorithms/rangequeries/SegmentTreeBeats.java) | [`SegmentTreeBeatsTest.java`](../../../java/src/test/java/algorithms/rangequeries/SegmentTreeBeatsTest.java) |

Implemented: `SegmentTreeBeats` with range `chmin`, `chmax`, `add` and `sum`, `max`, `min` queries on half-open ranges.
Tests run random mixes of all six operations against a plain array.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 438D · The Child and Sequence](https://codeforces.com/problemset/problem/438/D) | 2300 | range mod, prune on max |
| [Library Checker range_chmin_chmax_add_range_sum · Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | data_structure | the full structure |
| [Codeforces 855F · Nagini](https://codeforces.com/problemset/problem/855/F) | 3100 | two chmin trees, sums over "both present" |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 920F · SUM and REPLACE](https://codeforces.com/problemset/problem/920/F) | 2000 | [03.02](../../03-math/02-primes-and-sieves/README.md), [03.03](../../03-math/03-factorization-and-divisors/README.md) | divisor counts by sieve, prune when max ≤ 2 |

## 8. Exercises

1. A node holds `[9, 9, 6, 3]`. What happens for `chmin(7)` and for `chmin(5)`?
2. Why must `max2` be the *strict* second maximum?
3. Why does range `mod m` touch each element only `O(log V)` times?
4. Why does `push` call `chmin(child, parent.max1)`?

<details>
<summary>Answers</summary>

1. `max1 = 9 (cnt 2), max2 = 6, sum = 27`. `chmin(7)`: `6 < 7 < 9` → tag, `sum = 27 − 2 · 2 = 23`, `max1 = 7`.
   `chmin(5)`: `5 ≤ max2` → recurse into the children.
2. The tag subtracts `(max1 − x) · cnt_max`; if `max2 = max1`, the elements equal to `max2` would change too but are
   not counted.
3. If `x ≥ m` then `x mod m < x / 2`; nodes with `max < m` are skipped, so each element is really changed at most
   `log₂ V` times.
4. A tag applied at the parent lowered its `max1` without visiting the children; their `max1` may still be larger,
   and `chmin(child, parent.max1)` hits the tag condition at once.

</details>

## References

- [Codeforces · A simple introduction to "Segment tree beats"](https://codeforces.com/blog/entry/57319)
- [USACO Guide · Segment Tree Beats](https://usaco.guide/adv/segtree-beats)
- [OI Wiki · Segment tree beats (吉司机线段树)](https://oi-wiki.org/ds/seg-beats/)
