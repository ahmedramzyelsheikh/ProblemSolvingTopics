# 14.02 · CDQ divide and conquer

> CDQ divide and conquer (named after Chen Danqi) handles problems where **elements from an earlier part affect a later
> part**: points ordered by one key, or updates and queries ordered by time. Split in the middle, solve both halves,
> then count only the contributions **from the left half to the right half** — a simpler, static problem. Each level of
> the recursion removes one dimension, so 3D dominance counting becomes a sort, a merge and a Fenwick tree:
> `O(n log² n)`.

---

## 1. The idea

**3D dominance.** For each point, count the points with `a_j ≤ a_i`, `b_j ≤ b_i`, `c_j ≤ c_i`.

1. Sort by `a`. In a split at the middle, only a left point can be dominated by a right point (its `a` is not larger) —
   left–right pairs are the only new work at this level.
2. Recurse into both halves first; let each return its points **sorted by `b`** (merge sort).
3. Sweep the right half by `b`; before handling a right point, insert into a Fenwick tree (indexed by `c`) every left
   point whose `b` is not larger. The number of inserted points with `c ≤ c_i` is what the right point dominates on
   this level.
4. Undo the Fenwick insertions, merge the halves by `b`, return.

Identical points are grouped first: a group of `w` equal points dominates each of its own members `w − 1` times.

![split](images/split.svg)

**Over time.** Replace `a` by time: updates in the left half are applied to the queries in the right half. Each query
receives the contribution of every earlier update exactly once (in the split where they are separated), turning a
dynamic problem into `log n` static ones.

| Problem | Dimension sorted / split / structure |
|---|---|
| 3D partial order | `a` sorted / split at mid / `b` merged / `c` Fenwick |
| point updates + rectangle sums, offline | time split / `x` merged / `y` Fenwick |
| count inversions | the plain merge-sort version (1D) |
| dynamic convex hull trick / LIS in 2D | split, solve left, transfer, solve right (order matters) |

```mermaid
flowchart TD
    A["elements sorted by the first key"] --> B["cdq(l, r): split at mid"]
    B --> C["cdq(l, mid), cdq(mid, r): each returns sorted by the second key"]
    C --> D["sweep right half by the second key; insert left elements into a Fenwick tree on the third key"]
    D --> E["each right element queries the Fenwick tree"]
    E --> F["undo insertions, merge the halves"]
```

## 2. Complexity

| Part | Time |
|---|---|
| recursion depth | `O(log n)` |
| work per level (merge + Fenwick) | `O(n log n)` |
| total | `O(n log² n)`, memory `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| count pairs `(i, j)` with three "≤" conditions | CDQ |
| updates and queries interleaved, queries ask for sums of earlier updates | CDQ over time |
| a 2D data structure (segment tree of Fenwick trees) would be needed online | CDQ offline uses `O(n)` memory |
| a DP whose transition comes from all earlier elements satisfying two orders | CDQ with "left, transfer, right" order |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| queries are forced online | CDQ is offline | 2D structures (Fenwick of sorted vectors, wavelet trees, 07.13) |
| only two dimensions | CDQ adds a log for nothing | sort + Fenwick |
| updates can be undone easily and queries are about connectivity | contributions are not additive | segment tree over time + rollback DSU (04.06) |

## 5. Pitfalls

- Equal keys: ties on `a` must not let a right point "dominate" a left one in the wrong direction — group identical
  points and sort completely (`a`, then `b`, then `c`).
- Forgetting to undo the Fenwick insertions before returning — the next split sees stale counts.
- Sorting the halves by `b` with a full sort at each level: `O(n log² n)` becomes `O(n log³ n)` (still often fine).
- Using recursion order "left, right, then merge" for DPs that need "left, transfer, right".

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`cdq.hpp`](../../../cpp/include/advanced_techniques/cdq.hpp) | [`cdq_test.cpp`](../../../cpp/tests/advanced_techniques/cdq_test.cpp) |
| C# | [`Cdq.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/Cdq.cs) | [`CdqTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/CdqTests.cs) |
| Java | [`Cdq.java`](../../../java/src/main/java/algorithms/advancedtechniques/Cdq.java) | [`CdqTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/CdqTest.java) |

Implemented: `count_dominated` (3D dominance with duplicates, `O(n log² n)`). Tests compare with all `O(n²)` pairs on
300 random point sets with small coordinates, so that equal keys and identical points are frequent.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

CDQ always works together with a Fenwick tree (07.02), so every problem below is a mix problem.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker point_add_rectangle_sum · Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | data_structure | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | CDQ over time, sweep `x`, Fenwick on `y` |
| [CSES 3356 · Distinct Values Queries II](https://cses.fi/problemset/task/3356) | Range Queries | [07.02](../../07-range-queries/02-fenwick-tree/README.md), [07.06](../../07-range-queries/06-ordered-sets/README.md) | "previous occurrence < l" as points that change over time |
| [Codeforces 641E · Little Artem and Time Machine](https://codeforces.com/problemset/problem/641/E) | 2000 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | per value: updates and queries ordered by time |
| [Codeforces 762E · Radio stations](https://codeforces.com/problemset/problem/762/E) | 2200 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | pairs with conditions on position, range and frequency |
| [Codeforces 1093E · Intersection of Permutations](https://codeforces.com/problemset/problem/1093/E) | 2400 | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | points (position in a, position in b) with swaps and rectangle counts |
| [Codeforces 848C · Goodbye Souvenir](https://codeforces.com/problemset/problem/848/C) | 2600 | [07.02](../../07-range-queries/02-fenwick-tree/README.md), [07.06](../../07-range-queries/06-ordered-sets/README.md) | contributions `i − prev(i)` as points over time |

## 8. Exercises

1. Check the diagram: how many points does `(8, 2, 2)` dominate overall (not only from the left half)?
2. Why can a right point never be dominated by a left point at the same split (after sorting by `(a, b, c)` and
   grouping duplicates)?
3. Rewrite "count inversions" as a CDQ with one dimension.
4. Point updates and rectangle-sum queries arrive in time order. What are the three dimensions?

<details>
<summary>Answers</summary>

1. From the left half none (`c ≤ 2` needs `b ≤ 2` too: only `(2, 1, 3)` and `(4, 2, 4)`, both with `c > 2`); in the
   right half it dominates `(6, 1, 1)`: total 1.
2. A right point is lexicographically larger; to be dominated by a left point it would need `a`, `b`, `c` all `≥` the
   right point's, which with lexicographic order forces equality — and equal points were merged into one group.
3. Split by index; the left half precedes the right; count pairs `left > right` while merging by value — merge sort.
4. Time (split), `x` (sorted / merged), `y` (Fenwick tree); a rectangle query is answered as four prefix queries.

</details>

## References

- [USACO Guide · Divide & Conquer - SRQ (the same left–right split idea for static queries)](https://usaco.guide/plat/DC-SRQ)
- [cp-algorithms · Fenwick Tree](https://cp-algorithms.com/data_structures/fenwick.html)
