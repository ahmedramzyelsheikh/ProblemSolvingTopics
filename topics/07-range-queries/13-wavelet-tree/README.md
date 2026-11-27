# 07.13 · Wavelet tree (wavelet matrix)

> A wavelet tree splits values by their bits, top bit first, and remembers for every position which side it went to.
> Counting how many elements of `[l, r)` went left is a prefix-count lookup, so `k`-th smallest, rank, count `< x`
> and access all run in `O(log V)` on a static array. The **wavelet matrix** is the same structure stored level by
> level in plain arrays — simpler and faster, and what is implemented here.

---

## 1. The idea

For bit `b` from high to low, stably partition the current order: elements with bit `0` first, bit `1` after. For each
level keep `zeros_before[i]` (how many of the first `i` positions have bit `0`) and `zero_count` (all zeros).

A range `[l, r)` maps through a level like this:

```
zeros part: [zeros_before[l], zeros_before[r])
ones part:  [zero_count + (l − zeros_before[l]), zero_count + (r − zeros_before[r]))
```

![levels](images/levels.svg)

```
kth_smallest(l, r, k):              count_less(l, r, x):
  for b from high to low:              for b from high to low:
    z = zeros in [l, r)                  if bit b of x is 1:
    if k < z: go to the zeros part           result += zeros in [l, r); go to ones part
    else: k −= z; answer |= 1 << b;        else: go to zeros part
          go to the ones part
```

`rank(x, r)` (occurrences of `x` in `[0, r)`) is `count_in(0, r, x, x + 1)`; `access(i)` follows one position down.

**Wavelet tree vs matrix.** The tree keeps one bitvector per node (value interval); the matrix keeps one per level,
with all zeros of a level before all ones. Both are `O(log V)` per query; the matrix needs no pointers and handles
large `V` without building empty nodes.

```mermaid
flowchart TD
    A["static array, value-based range queries"] --> B["compress values (01.07): V ≤ n"]
    B --> C["one stable 0/1 partition per bit"]
    C --> D["prefix counts of zeros per level"]
    D --> E["kth / count < x / rank / access in O(log V)"]
    D --> F["prefix sums per level → sum of values < x"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build | `O(n log V)` | `(n + 1) log V` integers (or `n log V` bits with succinct rank) |
| `kth_smallest`, `count_less`, `count_in`, `rank`, `access` | `O(log V)` | — |
| sum of values `< x` (with per-level prefix sums) | `O(log V)` | `n log V` sums |

## 3. When to use

| Signal | Use |
|---|---|
| `k`-th smallest / median of `[l, r)`, online, many queries | wavelet |
| frequency of `x` in `[l, r)` | `rank(x, r) − rank(x, l)` |
| points `(i, a[i])` counted in rectangles | `count_in` on `[l, r) × [y1, y2)` |
| previous / next value of `x` in a range | count + kth |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the array changes | the partitions are fixed | dynamic structures: sqrt blocks (07.05), offline Fenwick |
| older versions of a changing array are needed | — | persistent segment tree (07.08) |
| only counts `< x`, a few queries | more code than needed | merge sort tree (07.12) |
| values are negative or `≥ 2⁶²` | bits do not describe order | compress first (01.07) |

## 5. Pitfalls

- Negative values: compress (or shift) before building.
- The partition must be **stable**, otherwise positions do not map between levels.
- `count_less` for `x` beyond the top bit: return the whole range.
- Off-by-one in `zeros_before`: index `i` counts positions `[0, i)`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`wavelet_matrix.hpp`](../../../cpp/include/range_queries/wavelet_matrix.hpp) | [`wavelet_matrix_test.cpp`](../../../cpp/tests/range_queries/wavelet_matrix_test.cpp) |
| C# | [`WaveletMatrix.cs`](../../../csharp/src/Algorithms/RangeQueries/WaveletMatrix.cs) | [`WaveletMatrixTests.cs`](../../../csharp/tests/Algorithms.Tests/RangeQueries/WaveletMatrixTests.cs) |
| Java | [`WaveletMatrix.java`](../../../java/src/main/java/algorithms/rangequeries/WaveletMatrix.java) | [`WaveletMatrixTest.java`](../../../java/src/test/java/algorithms/rangequeries/WaveletMatrixTest.java) |

Implemented: `WaveletMatrix` over non-negative values with `access`, `kth_smallest`, `count_less`, `count_in` and
`rank`, using per-level prefix counts. Tests use small values and values up to `10¹²` and compare every query with
sorting and counting.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker range_kth_smallest · Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | data_structure | `kth_smallest` |
| [Library Checker static_range_frequency · Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) | data_structure | `rank` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker rectangle_sum · Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) | data_structure | [01.07](../../01-core-techniques/07-coordinate-compression/README.md) | points sorted by x, per-level prefix sums of weights |

## 8. Exercises

1. Using the diagram's array `[5, 2, 8, 1, 9, 3, 7, 4]`, what is `count_less(0, 8, 5)`?
2. Why must each level's partition be stable?
3. How do you get the median of `[l, r)`?
4. How would you return the sum of the `k` smallest values in `[l, r)`?

<details>
<summary>Answers</summary>

1. `4` (the values 2, 1, 3, 4).
2. A position's index at the next level is computed from how many zeros (or ones) precede it; only a stable
   partition keeps that count equal to the new index.
3. `kth_smallest(l, r, (r − l − 1) / 2)` (lower median).
4. Store prefix sums of values per level; during `kth_smallest`, whenever you go to the ones part, add the sum of the
   zeros part you skipped, and at the end add `k` copies of the answer value for the remaining ties.

</details>

## References

- [Wikipedia · Wavelet Tree](https://en.wikipedia.org/wiki/Wavelet_Tree)
- [Codeforces · Introduction to New Data Structure: Wavelet Trees](https://codeforces.com/blog/entry/52854)
- [Library Checker · Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest)
