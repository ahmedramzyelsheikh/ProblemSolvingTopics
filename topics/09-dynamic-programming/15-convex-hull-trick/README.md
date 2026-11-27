# 09.15 · Convex hull trick and Li Chao tree

> Many DPs read `dp[j] = c(j) + min over i of (m_i · x_j + b_i)`: each earlier state `i` is a **line**, each new state
> asks for the minimum of all lines at one point `x_j`. Only the lower envelope matters. With sorted slopes and sorted
> queries a deque keeps the envelope in amortised `O(1)`; a **Li Chao tree** accepts lines and queries in any order in
> `O(log C)`. Either way `O(n²)` becomes `O(n)` or `O(n log C)`.

---

## 1. The idea

**Spot the shape.** Expand the cost: `(h_j − h_i)² = h_j² − 2h_i·h_j + h_i²`. Terms in `j` only go outside the min;
terms in `i` only go into the intercept; the product is slope × query.

```
dp[j] = h_j² + C + min_i ( (−2h_i) · h_j + (dp[i] + h_i²) )
                          slope m_i     intercept b_i
```

![envelope](images/envelope.svg)

**Monotone hull (deque).** Slopes added in decreasing order, queries non-decreasing: when adding line `c` after
`a, b`, drop `b` if `c` overtakes `a` no later than `b` does (compare intersection points by cross-multiplying, in
128-bit). Queries move a pointer forward.

**Li Chao tree.** A segment tree over the `x` range; each node keeps the line that is best at its midpoint. Inserting
a line swaps it with the stored one if better at the midpoint and pushes the loser into the one half where it can
still win. Query walks root → leaf taking the minimum: `O(log C)` each, no ordering assumptions, segments allowed.

```mermaid
flowchart TD
    A["dp[j] = min_i (m_i · x_j + b_i) + c(j)"] --> B{"slopes and queries both sorted?"}
    B -- yes --> C["deque hull: O(1) amortised"]
    B -- "slopes sorted, queries not" --> D["hull + binary search: O(log n)"]
    B -- "neither" --> E["Li Chao tree: O(log C)"]
    A --> F{"maximum instead of minimum?"}
    F -- yes --> G["negate slopes and intercepts"]
```

## 2. Complexity

| Structure | Insert | Query | Assumptions |
|---|---|---|---|
| deque hull | `O(1)` amortised | `O(1)` amortised | slopes and queries monotone |
| hull + binary search | `O(1)` amortised | `O(log n)` | slopes monotone |
| Li Chao tree | `O(log C)` | `O(log C)` | none (integer `x` in a range) |
| Li Chao with segments | `O(log² C)` | `O(log C)` | line valid on `[l, r]` |

## 3. When to use

| Signal | Use |
|---|---|
| `dp[j] = min_i dp[i] + (something with x_i · y_j)` | convex hull trick |
| `(h_j − h_i)²`, `a_i · b_j`, `prefix_i · prefix_j` in the cost | expand into a line |
| lines added and queried online in any order | Li Chao tree |
| merging line sets of subtrees | Li Chao trees merged small-to-large (08.04) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the cost does not split into slope × query + terms | no lines | divide and conquer (09.16), Knuth (09.17) |
| a window of `j` instead of all earlier `i` | lines must be removed | monotonic queue (09.14) if separable, or Li Chao on a segment tree of time |
| real-valued `x` with no range | Li Chao needs a domain | compress the query points first |

## 5. Pitfalls

- Overflow in the "useless line" test: products of two differences need 128-bit (or long double with care).
- Equal slopes: keep only the smaller intercept (for minimum).
- Li Chao mid-point with negative ranges: use `lo + (hi − lo) / 2`.
- Maximum vs minimum: flip signs consistently, including the answer.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`convex_hull_trick.hpp`](../../../cpp/include/dynamic_programming/convex_hull_trick.hpp) | [`convex_hull_trick_test.cpp`](../../../cpp/tests/dynamic_programming/convex_hull_trick_test.cpp) |
| C# | [`ConvexHullTrick.cs`](../../../csharp/src/Algorithms/DynamicProgramming/ConvexHullTrick.cs) | [`ConvexHullTrickTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/ConvexHullTrickTests.cs) |
| Java | [`ConvexHullTrick.java`](../../../java/src/main/java/algorithms/dp/ConvexHullTrick.java) | [`ConvexHullTrickTest.java`](../../../java/src/test/java/algorithms/dp/ConvexHullTrickTest.java) |

Implemented: `LiChaoTree(low, high)` (dynamic nodes, iterative insert and query), `MonotoneCht` (deque with 128-bit
comparisons; Java uses `Math.multiplyHigh`) and `frog_min_cost` (the squared-height frog DP). Tests compare every
query with the minimum over all inserted lines and the frog DP with its `O(n²)` version.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker line_add_get_min · Line Add Get Min](https://judge.yosupo.jp/problem/line_add_get_min) | data_structure | Li Chao tree |
| [CSES 2084 · Monster Game I](https://cses.fi/problemset/task/2084) | Advanced Techniques | monotone slopes and queries |
| [CSES 2085 · Monster Game II](https://cses.fi/problemset/task/2085) | Advanced Techniques | queries in any order |
| [Codeforces 319C · Kalila and Dimna in the Logging Industry](https://codeforces.com/problemset/problem/319/C) | 2100 | `dp[i] = min dp[j] + b_j · a_i` |
| [Library Checker segment_add_get_min · Segment Add Get Min](https://judge.yosupo.jp/problem/segment_add_get_min) | data_structure | Li Chao with segments |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1083E · The Fair Nut and Rectangles](https://codeforces.com/problemset/problem/1083/E) | 2400 | [01.01](../../01-core-techniques/01-sorting/README.md) | sort rectangles, then CHT |
| [Codeforces 660F · Bear and Bowling 4](https://codeforces.com/problemset/problem/660/F) | 2500 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | weighted prefix sums as lines |
| [Codeforces 932F · Escape Through Leaf](https://codeforces.com/problemset/problem/932/F) | 2700 | [08.04](../../08-advanced-trees/04-small-to-large/README.md), [09.11](../11-tree-dp/README.md) | Li Chao trees merged small-to-large |

## 8. Exercises

1. Turn `dp[j] = min_{i<j} dp[i] + (p_j − p_i)² + C` into lines.
2. Why may a line be removed from the deque for ever?
3. In a Li Chao insert, why does the losing line go into only one half?
4. How do you handle maximum queries with a minimum structure?

<details>
<summary>Answers</summary>

1. Slope `−2p_i`, intercept `dp[i] + p_i²`; then `dp[j] = p_j² + C + min(line_i(p_j))`.
2. If the new line overtakes the line before it no later than the middle line does, the middle line is never strictly
   the minimum anywhere to the right; with monotone queries it will never be needed.
3. Two lines cross at most once. At the midpoint the winner is fixed; the loser can only be better on the side
   where the crossing lies, which the comparison at the left end reveals.
4. Insert `(−m, −b)` and negate the answer: `max(m·x + b) = −min(−m·x − b)`.

</details>

## References

- [cp-algorithms · Convex hull trick and Li Chao tree](https://cp-algorithms.com/geometry/convex_hull_trick.html)
- [USACO Guide · Convex Hull Trick](https://usaco.guide/plat/convex-hull-trick)
- [Codeforces · [Tutorial] Convex Hull Trick — Geometry being useful](https://codeforces.com/blog/entry/63823)
