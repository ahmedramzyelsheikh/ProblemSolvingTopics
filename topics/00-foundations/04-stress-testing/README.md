# 00.04 · Stress testing

> When the samples pass and the judge says Wrong Answer, stop staring at the code. Write a slow solution you trust, a
> generator of small random inputs, and let the computer find the failing case for you — usually within seconds.

---

## 1. The idea

You need three programs:

| Program | Role | Requirements |
|---|---|---|
| **generator** | prints a random input from a seed | small sizes and small values, so failures are readable |
| **brute** | the obviously correct solution | simple, slow is fine (`O(n³)`, `O(2ⁿ)`, try everything) |
| **candidate** | your fast solution | the one that failed on the judge |

Run them in a loop with seeds `1, 2, 3, …` and stop at the first input where the outputs differ. That input is a
**minimal-looking counterexample** you can trace by hand.

```mermaid
flowchart TD
    A[seed = 1] --> B[generator seed > input]
    B --> C[brute < input > expected]
    B --> D[candidate < input > actual]
    C --> E{expected == actual?}
    D --> E
    E -- yes --> F[seed + 1]
    F --> B
    E -- no --> G[print input, expected, actual]
    G --> H[debug the small case by hand]
```

![stress run](images/stress-run.svg)

The run above is real: the candidate starts Kadane's algorithm with `best = 0`, which is correct whenever at least one
element is non-negative and wrong when **all** elements are negative. Random tests find `[-1]` on the third try.

## 2. Two ways to stress test

### In-process (unit-test style)

Generator, brute and candidate are functions; a helper calls them in a loop. Used in this repo's tests for every
language.

| Language | Helper | Tests |
|---|---|---|
| C++ | [`stress.hpp`](../../../cpp/include/foundations/stress.hpp) → `find_counterexample` | [`stress_test.cpp`](../../../cpp/tests/foundations/stress_test.cpp) |
| C# | [`StressTester.cs`](../../../csharp/src/Algorithms/Foundations/StressTester.cs) → `TryFindCounterexample` | [`StressTesterTests.cs`](../../../csharp/tests/Algorithms.Tests/Foundations/StressTesterTests.cs) |
| Java | [`StressTester.java`](../../../java/src/main/java/algorithms/foundations/StressTester.java) → `findCounterexample` | [`StressTesterTest.java`](../../../java/src/test/java/algorithms/foundations/StressTesterTest.java) |

The generator receives the iteration number and grows the maximum size slowly, so the first counterexample found is
also one of the smallest.

### Out-of-process (contest style)

Three executables and a shell loop — works for any language, including solutions you did not write yourself.

- [`scripts/stress.sh`](../../../scripts/stress.sh) `<generator> <brute> <candidate> [iterations]`
- Example suite: [`cpp/stress/max_subarray`](../../../cpp/stress/max_subarray) with `gen.cpp`, `brute.cpp`, `fast.cpp`
  (correct) and `wrong.cpp` (the bug above). The C++ test script checks that `fast` survives 300 seeds **and** that
  `wrong` is caught.

```bash
bash scripts/test-cpp.sh
bash scripts/stress.sh cpp/build/stress/max_subarray/gen cpp/build/stress/max_subarray/brute cpp/build/stress/max_subarray/wrong 300
```

## 3. Writing a good generator

- **Small first**: `n` from 1 to 8, values from −10 to 10. Bugs almost always show on tiny inputs, and tiny inputs are
  the only ones you can debug by hand.
- **Seeded**: the same seed must give the same input, so a failure is reproducible.
- **Cover the edges on purpose**: `n = 1`, all equal values, all negative, sorted, reverse sorted, values at the limits.
  Random values rarely produce "all equal" for large ranges — bias the generator (e.g. pick values from `{0, 1}`).
- **Valid inputs only**: if the statement guarantees a connected graph or distinct values, generate exactly that,
  otherwise you debug cases that cannot happen.
- For structures: random tree = parent of vertex `i` is a random vertex in `[0, i)`; random permutation = shuffle.

## 4. When to use

- Wrong Answer on a hidden test and the samples pass.
- Before submitting a solution with tricky edge cases (greedy, off-by-one, two pointers, binary search).
- When optimising: keep the old, correct version as the brute force.
- When the problem has many valid answers: write a **checker** that validates the candidate's output instead of
  comparing strings.

## 5. When not to (and what to do instead)

| Situation | Why stress testing does not help | Instead |
|---|---|---|
| Time Limit Exceeded | outputs match, only speed differs | re-check complexity, test on a max-size generated input |
| bug appears only on large inputs (overflow, recursion depth) | small random cases never trigger it | targeted max tests: all values `10⁹`, `n = 2 · 10⁵`, a path graph |
| no brute force exists (the slow solution is as hard as the fast one) | no oracle to compare against | check invariants instead (output is sorted, sum is preserved, answer is feasible) |
| the misunderstanding is in reading the statement | brute and candidate share the same wrong assumption | re-read the statement, check the samples by hand |

## 6. Pitfalls

- A brute force that shares code with the candidate shares its bugs. Write it independently and as naively as
  possible.
- Comparing floating-point outputs as strings — compare with a tolerance in a checker.
- Generating inputs with a fixed seed from the clock inside a loop of fast iterations: all seeds are equal. Pass the
  seed as an argument.
- Forgetting to recompile after a fix and re-running the old binary.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one.

### Pure

Stress testing is a method, not an algorithm, so every exercise applies it to a problem from an earlier topic: write the brute force in the last column, generate small random inputs, and compare.

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1072 · Two Knights](https://cses.fi/problemset/task/1072) | Introductory Problems | [00.02](../02-integer-overflow-and-modular-basics/README.md) | brute force: try every pair of squares for `k ≤ 8` |
| [CSES 1071 · Number Spiral](https://cses.fi/problemset/task/1071) | Introductory Problems | [00.02](../02-integer-overflow-and-modular-basics/README.md), [00.03](../03-fast-io-and-contest-templates/README.md) | brute force: build the spiral for small `x, y` |
| [CSES 1618 · Trailing Zeros](https://cses.fi/problemset/task/1618) | Introductory Problems | [00.02](../02-integer-overflow-and-modular-basics/README.md) | brute force: compute `n!` exactly for `n ≤ 20` |
| [LeetCode 918 · Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/) | Medium | [00.01](../01-complexity-analysis/README.md) | brute force: every circular subarray in `O(n²)` |
| [LeetCode 7 · Reverse Integer](https://leetcode.com/problems/reverse-integer/) | Medium | [00.02](../02-integer-overflow-and-modular-basics/README.md) | brute force: reverse the decimal string, compare in 64 bits |

## 8. Exercises

1. Write a generator for random **connected** undirected graphs with `n ≤ 6` vertices.
2. Write a checker for a problem where any valid permutation is accepted.
3. Add a time limit to `stress.sh` so an infinite loop in the candidate is reported instead of hanging.

## References

- [USACO Guide · How to Debug](https://usaco.guide/general/debugging-checklist)
- [Codeforces EDU](https://codeforces.com/edu/courses)
