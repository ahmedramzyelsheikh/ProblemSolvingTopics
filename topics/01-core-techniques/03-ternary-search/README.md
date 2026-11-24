# 01.03 · Ternary search

> When a function first goes down and then goes up (or the reverse), its minimum (maximum) can be found without
> derivatives and without checking every point. Ternary search, its integer form "binary search on the slope", and
> golden-section search solve this in `O(log range)` evaluations — but only when the function is truly unimodal.

---

## 1. The idea

A function `f` is **unimodal** on `[lo, hi]` if it strictly decreases up to its minimum and strictly increases after it
(a flat region is allowed only at the minimum itself). Convex functions are the most common example.

Pick two interior points `m1 < m2`:

- if `f(m1) < f(m2)`, the minimum cannot be to the right of `m2` (the function is already increasing there) → keep
  `[lo, m2]`;
- otherwise the minimum cannot be to the left of `m1` → keep `[m1, hi]`.

With `m1`, `m2` at one third and two thirds of the range, each step keeps `2/3` of it: `(2/3)ᵏ` after `k` steps, so
about 100 steps reach `1e-17` of the original width and 200 steps are a safe default for doubles.

![ternary thirds](images/ternary-thirds.svg)

## 2. Integer ternary search = binary search on the slope

On integers, compare neighbours instead of thirds: the predicate `f(x) ≤ f(x + 1)` ("not going down anymore") is
`false … false, true … true` for a unimodal function. Its **first true** is the leftmost minimum. That is just
`first_true` from [binary search](../02-binary-search/README.md), `O(log range)` evaluations, with no off-by-one
corner cases.

![slope binary search](images/slope-binary-search.svg)

The classic "thirds" version on integers also works: shrink while `hi − lo > 2`, then check the last ≤ 3 points by hand.
Both are implemented.

```mermaid
flowchart TD
    A["need min (or max) of f on a range"] --> B{"is f unimodal?<br/>(convex, or a single peak)"}
    B -- no --> C["not applicable:<br/>scan, DP, or split into unimodal pieces"]
    B -- yes --> D{integer domain?}
    D -- yes --> E["first_true(lo, hi − 1, f(x) ≤ f(x + 1))"]
    D -- no --> F{"is f expensive to evaluate?"}
    F -- yes --> G["golden-section search:<br/>1 new evaluation per step"]
    F -- no --> H["ternary search with thirds:<br/>200 iterations"]
```

## 3. Golden-section search

Ternary search evaluates `f` twice per step. If the two inner points are placed at the **golden ratio**
(`m1 = hi − 0.618·(hi − lo)`, `m2 = lo + 0.618·(hi − lo)`), then after shrinking the range, one of the old points lands
exactly where a new inner point is needed. Every step costs **one** evaluation and keeps `0.618` of the range, versus two
evaluations for `0.667` in ternary search — about twice as efficient when `f` is expensive (for example, when each
evaluation runs a nested ternary search or a full simulation).

## 4. Complexity

| Variant | Evaluations | Shrink per step | Use when |
|---|---|---|---|
| integer, slope binary search | `≈ 2 log₂(range)` | `1/2` | integer domain |
| integer, thirds | `≈ 2 log₁.₅(range)` | `2/3` | same, classic form |
| real, thirds | `2 × iterations` | `2/3` | default for doubles |
| real, golden section | `iterations + 2` | `0.618` | expensive `f` |

Nested ternary searches (2D convex functions, `f(x, y)` minimised over `y` for each `x`) cost `O(log² range)`
evaluations of the inner function.

## 5. When to use

| Signal | Example |
|---|---|
| a cost that first falls and then rises with a parameter | "choose the speed / height / time that minimises total cost" |
| a convex function of one variable | sum of distances `Σ |x − aᵢ|`, `Σ (x − aᵢ)²`, max of linear functions |
| a mountain array, single peak | [LeetCode 852](https://leetcode.com/problems/peak-index-in-a-mountain-array/) |
| geometry: distance between two moving points over time, closest point on a segment | distance as a function of time is convex for linear motion |
| outer optimisation around an inner greedy or binary search | `max(f(x))` where `f` is computed by another algorithm and proven unimodal |

## 6. When not to (and what to do instead)

| Situation | What goes wrong | Instead |
|---|---|---|
| `f` has plateaus away from the extremum | `f(m1) == f(m2)` on a plateau says nothing about where the minimum is | find another formulation; check all candidate points |
| several local minima | ternary search converges to one of them, maybe not the global one | scan, DP, or split the domain into unimodal pieces |
| the function is monotone | ternary search works but binary search on a target value is simpler | binary search |
| the minimum of a convex function has a closed form | `Σ |x − aᵢ|` → any median; `Σ (x − aᵢ)²` → the mean | the formula, `O(n)` |
| the domain is small (≤ 10⁶ integer points) and `f` is cheap | not worth the risk | evaluate every point |
| `f` is only "roughly" unimodal because of floating-point noise | comparisons of nearly equal values become random | compare with integer arithmetic, or stop at a tolerance and scan around |

## 7. Pitfalls

- Using `f(m1) <= f(m2) → hi = m2` with plateaus not only at the minimum: can discard the answer.
- Thirds on integers: `m1 = lo + (hi − lo)/3`, `m2 = hi − (hi − lo)/3` can coincide when `hi − lo < 3`. Stop the loop at
  `hi − lo ≤ 2` and check the remaining points.
- Returning `m1` or `m2` instead of evaluating the final small range.
- Proving unimodality: "it looks like a U on the samples" is not a proof. Convex + convex is convex; `max` of convex is
  convex; the composition rules are worth knowing.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`ternary_search.hpp`](../../../cpp/include/core_techniques/ternary_search.hpp) | [`ternary_search_test.cpp`](../../../cpp/tests/core_techniques/ternary_search_test.cpp) |
| C# | [`TernarySearch.cs`](../../../csharp/src/Algorithms/CoreTechniques/TernarySearch.cs) | [`TernarySearchTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/TernarySearchTests.cs) |
| Java | [`TernarySearch.java`](../../../java/src/main/java/algorithms/coretechniques/TernarySearch.java) | [`TernarySearchTest.java`](../../../java/src/test/java/algorithms/coretechniques/TernarySearchTest.java) |

Implemented: `ternary_min_int` (slope binary search, returns the leftmost minimum), `ternary_min_int_thirds`,
`ternary_min_real`, `golden_section_min`. For a maximum, minimise `−f`. Tests check parabolas, flat minima, minima at
the range ends, 300 random sums of distances against brute force, and real functions with known minima
(`π`, `ln 2`).

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 852 · Peak Index in a Mountain Array](https://leetcode.com/problems/peak-index-in-a-mountain-array/) | Medium | binary search on the slope |
| [LeetCode 162 · Find Peak Element](https://leetcode.com/problems/find-peak-element/) | Medium | any local peak via the slope |
| [Codeforces 439D · Devu and his Brother](https://codeforces.com/problemset/problem/439/D) | 1700 | integer ternary search on a convex cost |
| [Codeforces 201B · Guess That Car!](https://codeforces.com/problemset/problem/201/B) | 1800 | separable convex cost in x and y |
| [Codeforces 1355E · Restorer Distance](https://codeforces.com/problemset/problem/1355/E) | 2100 | ternary search on the target height |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1095 · Find in Mountain Array](https://leetcode.com/problems/find-in-mountain-array/) | Hard | [01.02](../02-binary-search/README.md) | find the peak, then two binary searches |
| [Codeforces 2009E · Klee's SUPER DUPER LARGE Array!!!](https://codeforces.com/problemset/problem/2009/E) | 1400 | [01.02](../02-binary-search/README.md) | unimodal difference, closed-form sums |
| [Codeforces 578C · Weakness and Poorness](https://codeforces.com/problemset/problem/578/C) | 2000 | [00.01](../../00-foundations/01-complexity-analysis/README.md) | real ternary search with Kadane inside |

## 10. Exercises

1. Show that `f(x) = Σ |x − aᵢ|` is convex and that every median minimises it.
2. Two points move along straight lines with constant speeds. Find their minimum distance over `t ∈ [0, T]`.
3. `f(x) = max(|x − 10|, 3)` is flat on `[7, 13]`. Why do both integer versions still return a minimum?
4. Minimise `f(x, y)` convex in both variables with nested ternary searches. What is the number of evaluations?

<details>
<summary>Answers</summary>

1. Each `|x − aᵢ|` is convex, and a sum of convex functions is convex. The slope of `f` at `x` is
   `#{aᵢ < x} − #{aᵢ > x}`, which changes sign at a median.
2. The squared distance is a quadratic in `t` with a non-negative leading coefficient, so it is convex: ternary search
   on `[0, T]`, or take the vertex `t* = −b / 2a` clamped to `[0, T]`.
3. The only flat part is the minimum itself. For the slope version, `f(x) ≤ f(x + 1)` is still false … false, true … true
   and its first true is `7`, the first point of the plateau. For the thirds version, `f(m1) ≤ f(m2)` with `m1 < m2`
   means the function is not decreasing everywhere on `[m1, m2]`, so a minimum lies at or before `m2`; dropping `m2` is
   safe because equality with `m1 < m2` can only happen on the plateau or on both sides of it, and in both cases a minimum
   point other than `m2` remains in `[lo, m2 − 1]`.
4. With `k` iterations each, `(2k)²` evaluations of `f` (thirds), about `160 000` for `k = 200`; reduce `k` for the outer
   loop or use golden-section search to cut it to `≈ k²`.

</details>

## References

- [cp-algorithms · Ternary search](https://cp-algorithms.com/num_methods/ternary_search.html)
- [Wikipedia · Golden-section search](https://en.wikipedia.org/wiki/Golden-section_search)
