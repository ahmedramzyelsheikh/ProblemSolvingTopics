# 14.06 · Interactive problems

> In an interactive problem the input is hidden: your program **asks questions** and the judge answers, under a strict
> budget of queries. The algorithms are usually familiar — binary search, ternary search, tournaments — but the
> constraints are different: every question counts, the judge may be **adaptive** (it chooses the hidden object as you
> ask), and the input/output protocol must be followed exactly, including flushing.

---

## 1. The idea

**Count information.** Each answer carries a few bits. To identify one of `N` possibilities with yes/no answers you
need at least `⌈log₂ N⌉` questions — compare that with the budget first; it often reveals the intended algorithm.

**Binary search against an oracle.** Guess-the-number, first bad version, `k`-th zero with sum queries: keep the
interval that must contain the answer and halve it with every question.

**Local structure.** A local minimum of a hidden permutation (with `+∞` borders) is found by binary search too: compare
`a[mid]` with `a[mid + 1]`; the half on the lower side must contain a local minimum. The invariant: the left end is lower
than its left neighbour and the right end lower than its right neighbour.

![local minimum](images/local-minimum.svg)

**Tournaments.** Minimum and maximum together: compare elements in pairs, then only the smaller of each pair can be the
minimum and only the larger the maximum — `⌈3n/2⌉ − 2` comparisons instead of `2n − 2`.

| Budget looks like | Think of |
|---|---|
| `⌈log₂ n⌉` | binary search |
| `2⌈log₂ n⌉` or `log₃` steps | binary search with two questions per step, ternary search |
| `3n/2` | pairing (tournament) |
| `n + ⌈log₂ n⌉` | tournament tree for the second best |
| `n − 1` | one comparison per element |

```mermaid
flowchart TD
    A["read the statement: budget, adaptive?"] --> B["information bound: log₂(possibilities) ≤ budget?"]
    B --> C["design: keep a set of candidates consistent with all answers"]
    C --> D["ask the question that splits the candidates best"]
    D --> E{"one candidate left?"}
    E -- no --> D
    E -- yes --> F["print the answer, flush, exit"]
```

## 2. Complexity

The measure is the **number of queries**, not time.

| Task | Queries |
|---|---|
| guess a number in `[1, n]` | `⌊log₂ n⌋ + 1` |
| local minimum of a permutation | `≈ 2 log₂ n` |
| minimum and maximum | `⌈3n/2⌉ − 2` |

## 3. When to use

| Signal | Use |
|---|---|
| "print `? x` … the judge answers …" | interactive protocol |
| "the judge is adaptive" | your strategy must work against every consistent hidden object |
| a query budget close to `log n` | binary search |
| a budget close to `3n/2` | pairwise comparisons |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| random guessing within the budget | an adaptive judge defeats it | deterministic strategies |
| assuming the hidden object is fixed in advance | adaptive judges change it consistently | keep the set of all consistent objects |

## 5. Pitfalls

- **Not flushing** after every question (`std::cout << std::flush` / `endl`, `Console.Out.Flush()`, `System.out.flush()`):
  the judge waits forever and you get "Idleness limit exceeded".
- Reading the judge's `-1` (wrong / too many queries) and continuing — exit immediately.
- Off-by-one budgets: count the final answer line if the statement does.
- Testing without a local interactor: write a small fake judge (exactly what the repo's tests do).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`interactive.hpp`](../../../cpp/include/advanced_techniques/interactive.hpp) | [`interactive_test.cpp`](../../../cpp/tests/advanced_techniques/interactive_test.cpp) |
| C# | [`Interactive.cs`](../../../csharp/src/Algorithms/AdvancedTechniques/Interactive.cs) | [`InteractiveTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTechniques/InteractiveTests.cs) |
| Java | [`Interactive.java`](../../../java/src/main/java/algorithms/advancedtechniques/Interactive.java) | [`InteractiveTest.java`](../../../java/src/test/java/algorithms/advancedtechniques/InteractiveTest.java) |

Implemented: `guess_number`, `find_local_minimum` and `min_and_max`, each taking the judge as a function. Tests run
them against simulated judges that count every question and check the budget: up to `10¹²` for guessing, random
permutations of up to 2 000 elements for the local minimum, and `⌈3n/2⌉ − 2` comparisons for minimum and maximum.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 374 · Guess Number Higher or Lower](https://leetcode.com/problems/guess-number-higher-or-lower/) | Easy | binary search against an API |
| [LeetCode 278 · First Bad Version](https://leetcode.com/problems/first-bad-version/) | Easy | first `true` of a monotone oracle |
| [Codeforces 1520F1 · Guess the K-th Zero (Easy version)](https://codeforces.com/problemset/problem/1520/F1) | 1600 | binary search with range-sum questions |
| [Codeforces 1479A · Searching Local Minimum](https://codeforces.com/problemset/problem/1479/A) | 1700 | the local-minimum search of the diagram |
| [Codeforces 730B · Minimum and Maximum](https://codeforces.com/problemset/problem/730/B) | 1800 | `⌈3n/2⌉ − 2` comparisons |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1807E · Interview](https://codeforces.com/problemset/problem/1807/E) | 1300 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | binary search with prefix sums of known weights |
| [Codeforces 679A · Bear and Prime 100](https://codeforces.com/problemset/problem/679/A) | 1400 | [03.02](../../03-math/02-primes-and-sieves/README.md) | ask small primes and their squares |

## 8. Exercises

1. Follow the diagram: why is the answer index 2 a local minimum even though the global minimum is at 10?
2. What is the minimum number of yes/no questions that identifies a permutation of 10 elements?
3. Why does the local-minimum search need the `+∞` borders?
4. Design a strategy to find the second largest of `n` values with `n + ⌈log₂ n⌉ − 2` comparisons.

<details>
<summary>Answers</summary>

1. A local minimum only needs smaller-than-neighbours: `3 < 7` and `3 < 9`. The search keeps an interval that must
   contain **some** local minimum, not the global one.
2. `⌈log₂ 10!⌉ = ⌈21.8⌉ = 22`.
3. They guarantee the invariant at the start: the left end is lower than its left neighbour and the right end lower
   than its right neighbour, so the interval `[1, n]` contains a local minimum.
4. A knockout tournament finds the maximum with `n − 1` comparisons; the second largest lost directly to the maximum,
   and the maximum played `⌈log₂ n⌉` games — the best of those losers needs `⌈log₂ n⌉ − 1` more comparisons.

</details>

## References

- [Codeforces · Interactive problems: guide for participants](https://codeforces.com/blog/entry/45307)
- [USACO Guide · Interactive and Communication Problems](https://usaco.guide/adv/interactive)
