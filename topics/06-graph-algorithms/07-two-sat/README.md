# 06.07 · 2-SAT

> 2-SAT asks whether boolean variables can be assigned so that every clause of the form `a ∨ b` holds, where `a` and
> `b` are variables or their negations. General SAT is NP-hard, but with two literals per clause it is linear: turn each
> clause into two implications, build the implication graph on `2n` literals, and run SCC (06.06). The formula is
> satisfiable iff no variable shares an SCC with its negation.

---

## 1. The idea

Each clause `a ∨ b` is equivalent to `¬a → b` and `¬b → a`. Build a directed graph with a vertex for every literal
`x` and `¬x`.

![implications](images/implications.svg)

- If `x` and `¬x` are in the same SCC, each implies the other: **unsatisfiable**.
- Otherwise, with SCC ids in topological order, set `x = true` iff `comp(x)` comes **after** `comp(¬x)`. Choosing the
  literal that is "later" (closer to the sinks) never forces a contradiction.

| Constraint | Clauses |
|---|---|
| `a ∨ b` | `a ∨ b` |
| `a` must be true | `a ∨ a` |
| `a → b` | `¬a ∨ b` |
| `a == b` | `a → b`, `b → a` |
| `a ≠ b` (xor) | `a ∨ b`, `¬a ∨ ¬b` |
| at most one of `a, b` | `¬a ∨ ¬b` |

```mermaid
flowchart TD
    A["constraints on boolean variables"] --> B["rewrite as clauses with ≤ 2 literals"]
    B --> C["each clause a ∨ b → edges ¬a → b and ¬b → a"]
    C --> D["SCC on 2n literals (06.06)"]
    D --> E{"x and ¬x in one SCC?"}
    E -- yes --> F["unsatisfiable"]
    E -- no --> G["x = comp(x) after comp(¬x)"]
```

## 2. Complexity

| Part | Time |
|---|---|
| building the graph | `O(n + m)` for `m` clauses |
| SCC and assignment | `O(n + m)` |

"At most one of `k` variables" naively needs `O(k²)` clauses; prefix variables reduce it to `O(k)` (Codeforces
1215F uses the same prefix idea).

## 3. When to use

| Signal | Use |
|---|---|
| every item has exactly two options (on/off, left/right, top/bottom) | one variable per item |
| constraints only between **pairs** of choices | 2-SAT |
| "no two conflicting choices together" | `¬a ∨ ¬b` per conflict |
| maximise a threshold so that constraints stay satisfiable | binary search (01.02) + 2-SAT |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| clauses with three or more literals | 3-SAT is NP-hard | backtracking (01.11) for tiny inputs |
| more than two options per item | not boolean | reformulate, or search |
| optimise a count of true variables | 2-SAT only decides feasibility | matching / flows (Phase 11) or DP |

## 5. Pitfalls

- Adding only one of the two implications of a clause.
- Mixing up the literal encoding (`2x` for `x`, `2x + 1` for `¬x` here).
- Choosing the assignment with the wrong comparison: it depends on whether SCC ids are in topological or reverse order.
- Forcing a variable needs the clause `a ∨ a`, i.e. the edge `¬a → a`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`two_sat.hpp`](../../../cpp/include/graph_algorithms/two_sat.hpp) | [`two_sat_test.cpp`](../../../cpp/tests/graph_algorithms/two_sat_test.cpp) |
| C# | [`TwoSat.cs`](../../../csharp/src/Algorithms/GraphAlgorithms/TwoSat.cs) | [`TwoSatTests.cs`](../../../csharp/tests/Algorithms.Tests/GraphAlgorithms/TwoSatTests.cs) |
| Java | [`TwoSat.java`](../../../java/src/main/java/algorithms/graphalgorithms/TwoSat.java) | [`TwoSatTest.java`](../../../java/src/test/java/algorithms/graphalgorithms/TwoSatTest.java) |

Implemented: `TwoSat` with `add_clause`, `force`, `add_implication`, `add_equal`, `add_different`, `solve` (on top of
`tarjan_scc`). Tests compare satisfiability with all `2ⁿ` assignments for 400 random formulas and verify every returned
assignment.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1684 · Giant Pizza](https://cses.fi/problemset/task/1684) | Graph Algorithms | textbook 2-SAT |
| [Library Checker two_sat · 2 Sat](https://judge.yosupo.jp/problem/two_sat) | other | DIMACS-style input |
| [Codeforces 1475F · Unusual Matrix](https://codeforces.com/problemset/problem/1475/F) | 1900 | flip a row or not, flip a column or not |
| [Codeforces 228E · The Road to Berland is Paved With Good Intentions](https://codeforces.com/problemset/problem/228/E) | 1900 | each city flipped or not, xor constraints |
| [Codeforces 776D · The Door Problem](https://codeforces.com/problemset/problem/776/D) | 2000 | each door has two switches: equal / different |
| [Codeforces 27D · Ring Road 2](https://codeforces.com/problemset/problem/27/D) | 2200 | inside or outside, crossing chords differ |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1215F · Radio Stations](https://codeforces.com/problemset/problem/1215/F) | 2700 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix variables for the power level |

## 8. Exercises

1. Write the implications for `(x ∨ y) ∧ (¬x ∨ y) ∧ (¬y ∨ z)`. Is it satisfiable?
2. How do you express "exactly one of `a, b`"?
3. Why does setting `x` to the literal whose SCC is later in topological order work?
4. Each of `n` items is placed left or right; certain pairs may not be on the same side. Which other topic solves it?

<details>
<summary>Answers</summary>

1. `¬x → y`, `¬y → x`, `x → y`, `¬y → ¬x`, `y → z`, `¬z → ¬y`. Satisfiable: `y = z = true`, `x` anything.
2. `a ∨ b` and `¬a ∨ ¬b` (that is, `a ≠ b`).
3. If `x` were true and its SCC earlier, a path `x → … → ¬x` could exist, forcing `¬x`. Picking the later SCC means
   no path leads from the chosen literal to its negation (that would put the negation later), so no contradiction.
4. Only "different" constraints between pairs: it is a bipartite check (05.08) — 2-SAT also works.

</details>

## References

- [cp-algorithms · 2-SAT](https://cp-algorithms.com/graph/2SAT.html)
- [Wikipedia · 2-satisfiability](https://en.wikipedia.org/wiki/2-satisfiability)
