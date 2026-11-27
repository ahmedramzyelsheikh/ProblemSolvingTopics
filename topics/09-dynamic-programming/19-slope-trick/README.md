# 09.19 · Slope trick

> Some DPs keep a whole function `f(x)` per step: "the cheapest way so that the current element ends at value `x`".
> When `f` stays **convex and piecewise linear with integer slopes**, store only where the slope changes: the
> breakpoints left of the minimum in a max-heap `L`, right of it in a min-heap `R`, plus the minimum value. Adding
> `|x − a|`, taking prefix minima and shifting all become `O(log n)` heap operations.

---

## 1. The idea

`f(x) = min_f + Σ_{l ∈ L} max(0, l − x) + Σ_{r ∈ R} max(0, x − r)`, with every `l ≤` every `r`.

| Operation on `f` | Heaps |
|---|---|
| `+ max(0, x − a)` | `min_f += max(0, top(L) − a)`; push `a` to `L`; move `top(L)` to `R` |
| `+ max(0, a − x)` | `min_f += max(0, a − top(R))`; push `a` to `R`; move `top(R)` to `L` |
| `+ |x − a|` | both of the above |
| `f(x) ← min_{y ≤ x} f(y)` (prefix minimum) | clear `R` |
| `f(x) ← min_{y ≥ x} f(y)` | clear `L` |
| `f(x) ← f(x − d)` (shift) | lazy `+d` on both heaps |

![heaps](images/heaps.svg)

**Make an array non-decreasing with minimum total `|change|`.** `dp_i(x)` = cost of the first `i` elements with the
`i`-th set to `x`. Then `dp_i(x) = |x − a_i| + min_{y ≤ x} dp_{i−1}(y)`: add `|x − a_i|`, then clear `R`. The answer
is `min_f`. Strictly increasing: apply it to `a_i − i`.

```mermaid
flowchart TD
    A["dp over (index, value x) with a huge x range"] --> B{"dp(·) convex, piecewise linear, integer slopes?"}
    B -- no --> C["compress values: O(n · values)"]
    B -- yes --> D["keep breakpoints in two heaps + min value"]
    D --> E["each step: add |x − a|, prefix min, shift"]
    E --> F["O(n log n)"]
```

## 2. Complexity

| Version | Time | Memory |
|---|---|---|
| DP over compressed values | `O(n²)` | `O(n)` |
| slope trick | `O(n log n)` | `O(n)` breakpoints |

## 3. When to use

| Signal | Use |
|---|---|
| "minimum total change to make the array sorted / increasing" | add `|x − a|`, prefix min |
| costs `|x − a|` or `max(0, …)` per step, values up to `10⁹` | slope trick |
| a DP whose transition is "min over a window of x" | prefix/suffix minima + shifts |
| buy/sell with unlimited transactions and one unit per day | heap greedy = slope trick |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the cost is not convex in `x` (e.g. squares minus something) | breakpoints do not describe it | DP over compressed values |
| you need the whole optimal sequence, not just the cost | heaps lose positions | rebuild by a backward pass over stored tops |
| slopes are not integers | heaps store unit slope changes | keep (point, slope change) pairs in a map |

## 5. Pitfalls

- Forgetting the lazy shift when reading tops.
- Clearing the wrong heap (prefix minimum removes the **right** side).
- Using `int` for `min_f`: the total change reaches `n · 10⁹`.
- Strictly increasing sequences need the `a_i − i` shift first.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`slope_trick.hpp`](../../../cpp/include/dynamic_programming/slope_trick.hpp) | [`slope_trick_test.cpp`](../../../cpp/tests/dynamic_programming/slope_trick_test.cpp) |
| C# | [`SlopeTrick.cs`](../../../csharp/src/Algorithms/DynamicProgramming/SlopeTrick.cs) | [`SlopeTrickTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/SlopeTrickTests.cs) |
| Java | [`SlopeTrick.java`](../../../java/src/main/java/algorithms/dp/SlopeTrick.java) | [`SlopeTrickTest.java`](../../../java/src/test/java/algorithms/dp/SlopeTrickTest.java) |

Implemented: `SlopeTrick` (`add_x_minus_a`, `add_a_minus_x`, `add_abs`, `clear_right`, `clear_left`, `shift`,
`add_constant`, `evaluate`) and `min_cost_non_decreasing` / `min_cost_strictly_increasing`. Tests apply random
operations to an explicit table of `f(x)` and compare values and minima; the array problems are compared with the DP
over compressed values.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Codeforces 13C · Sequence](https://codeforces.com/problemset/problem/13/C) | 2200 | non-decreasing with minimum change |
| [CSES 2132 · Increasing Array II](https://cses.fi/problemset/task/2132) | Additional Problems II | the same with `n = 2 · 10⁵` |
| [Codeforces 713C · Sonya and Problem Wihtout a Legend](https://codeforces.com/problemset/problem/713/C) | 2300 | strictly increasing: `a_i − i` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 865D · Buy Low Sell High](https://codeforces.com/problemset/problem/865/D) | 2400 | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | heap greedy as a slope trick |
| [Codeforces 1534G · A New Beginning](https://codeforces.com/problemset/problem/1534/G) | 3300 | [01.01](../../01-core-techniques/01-sorting/README.md) | rotate coordinates, sort, slope trick |

## 8. Exercises

1. Follow the diagram for `3 1 2 5 4`: what is the minimum total change and one optimal array?
2. Why does a prefix minimum only clear `R`?
3. Why is `+ |x − a|` the same as adding `max(0, x − a)` and `max(0, a − x)`?
4. How do you make an array strictly increasing with this tool?

<details>
<summary>Answers</summary>

1. 3, e.g. `1 1 2 4 4` (changes `2 + 0 + 0 + 1 + 0 = 3`).
2. After `min_{y ≤ x}`, the function is non-increasing; everything to the right of the minimum becomes flat, which
   means "no right breakpoints"; the left side is unchanged.
3. For `x ≥ a` the first term is `x − a` and the second 0; for `x < a` the other way round: their sum is `|x − a|`.
4. Replace `a_i` by `a_i − i`; a non-decreasing `b` gives a strictly increasing `b_i + i` with the same total change.

</details>

## References

- [Codeforces · Slope trick explained](https://codeforces.com/blog/entry/77298)
- [USACO Guide · Slope Trick](https://usaco.guide/adv/slope-trick)
- [Codeforces · [Tutorial] Slope Trick](https://codeforces.com/blog/entry/47821)
