# 01.11 · Recursion and backtracking

> Backtracking explores a tree of partial solutions: extend the current choice, recurse, then **undo** the choice and
> try the next one. It is the systematic way to generate every subset, permutation, combination or placement — and
> with good pruning it solves puzzles like N-queens and Sudoku far faster than the raw count of possibilities suggests.

---

## 1. Recursion in one minute

A recursive function needs a **base case** that stops, and a **recursive case** that moves towards it. Each call has its
own stack frame; the depth of the recursion is the maximum number of frames alive at once.

| Language | Default stack | Safe recursion depth (rule of thumb) |
|---|---|---|
| C++ (Linux judges) | 8 MB, often raised to 256 MB | `10⁵ – 10⁶` simple frames |
| Java | 512 KB – 1 MB per thread | `~10⁴`; run in a `new Thread(null, task, "", 1 << 26)` for more |
| C# | 1 MB | `~10⁴`; run in a `new Thread(task, 256 << 20)` for more |

Backtracking depth equals the number of decisions (`n ≤ 20` usually), so stack size is rarely a problem here — it
becomes one for recursive DFS on graphs (phase 5).

## 2. The backtracking template

```
solve(state):
    if state is complete: record it; return
    for each choice allowed in state:
        apply(choice)
        solve(state)
        undo(choice)
```

The **undo** step is what makes it backtracking: the same `path`, `used[]` and mask variables are shared by the whole
search, so memory stays `O(depth)` instead of copying the state at every call.

![subsets tree](images/subsets-tree.svg)

| Generate | Choices at each level | Count | Cost to output all |
|---|---|---|---|
| subsets | skip / take element `i` | `2ⁿ` | `O(2ⁿ · n)` |
| permutations | any unused element | `n!` | `O(n! · n)` |
| combinations `C(n, k)` | the next value larger than the last one | `C(n, k)` | `O(C(n, k) · k)` |
| combination sum (reuse allowed) | any candidate `≥` the last one | output-sensitive | prune when the candidate exceeds the remainder |
| N-queens | a safe column in the next row | 92 for `n = 8` | far fewer than `8⁸` thanks to pruning |

### Duplicates

To generate **unique** permutations of a multiset, sort first and skip a value equal to its left neighbour when that
neighbour is **not** used in the current path. This rule picks equal values only in left-to-right order, so each
distinct arrangement appears exactly once — no hash set needed.

## 3. Pruning

Backtracking is exponential; pruning decides whether it finishes in time.

| Technique | Example |
|---|---|
| **feasibility** — stop when the partial state can never be completed | queens attacking each other; sum already above the target |
| **ordering** — try the most constrained choice first | Sudoku: fill the cell with the fewest candidates (MRV) |
| **bound** — stop when even the best completion cannot beat the best answer | branch and bound for optimisation |
| **symmetry** — explore only one of several equivalent branches | first queen only in the left half, then double |
| **constant-time checks with bitmasks** | columns and diagonals as masks in N-queens and Sudoku (01.10) |

![four queens](images/four-queens.svg)

For N-queens the masks `columns`, `diagonals` (`row + col`) and `anti-diagonals` (`row − col + n − 1`) make each safety
check `O(1)`, and `options & −options` (01.10) enumerates the free columns directly.

```mermaid
flowchart TD
    A["solve(state)"] --> B{"complete?"}
    B -- yes --> C["record answer"]
    B -- no --> D{"can it still lead<br/>to an answer?"}
    D -- no --> E["prune: return"]
    D -- yes --> F["choose the next choice<br/>(most constrained first)"]
    F --> G["apply → solve → undo"]
    G --> H{"more choices?"}
    H -- yes --> F
    H -- no --> I["return to the caller"]
```

## 4. Complexity

The worst case is the size of the search tree: `O(2ⁿ)`, `O(n!)`, `O(kⁿ)`. Real running time depends on pruning and is
hard to predict — measure on worst-case inputs. Rough limits for one second: `2ⁿ` with `n ≤ 25`, `n!` with `n ≤ 10–11`,
`3ⁿ` with `n ≤ 15–16`.

## 5. When to use

| Signal | Example |
|---|---|
| "generate / print all …" | subsets, permutations, partitions, parentheses |
| constraints are small (`n ≤ 10–20`) and there is no structure to exploit | assignment, placement, puzzles |
| a constraint satisfaction puzzle | N-queens, Sudoku, word search |
| you need a brute-force oracle for stress testing (00.04) | small inputs only |
| the answer must satisfy many interacting constraints that DP cannot summarise | exact cover style problems |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only the **count** or the **best value** is needed and subproblems repeat | the same state is explored many times | memoisation / DP (phase 9) |
| `n` around 40 with sums | `2⁴⁰` | meet in the middle (01.12) |
| the problem has a greedy or exchange structure | exponential search is unnecessary | greedy (01.09) |
| deep linear recursion (`n = 10⁶`) | stack overflow | iteration or an explicit stack |
| permutations of `n ≥ 12` | `12! ≈ 4.8 · 10⁸` | DP over subsets, combinatorics |

## 7. Pitfalls

- Forgetting to undo a change (`used[i] = false`, `path.pop_back()`), so later branches see a corrupted state.
- Storing `path` itself in the result instead of a copy — every stored answer ends up equal.
- Duplicate answers when the input has equal values: sort and skip, or generate combinations in non-decreasing order.
- Pruning that is too aggressive (skipping valid branches) — compare with an unpruned version on small inputs.
- Global state left dirty between test cases.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`backtracking.hpp`](../../../cpp/include/core_techniques/backtracking.hpp) | [`backtracking_test.cpp`](../../../cpp/tests/core_techniques/backtracking_test.cpp) |
| C# | [`Backtracking.cs`](../../../csharp/src/Algorithms/CoreTechniques/Backtracking.cs) | [`BacktrackingTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/BacktrackingTests.cs) |
| Java | [`Backtracking.java`](../../../java/src/main/java/algorithms/coretechniques/Backtracking.java) | [`BacktrackingTest.java`](../../../java/src/test/java/algorithms/coretechniques/BacktrackingTest.java) |

Implemented: `subsets`, `unique_permutations` (sorted, duplicates skipped), `combinations(n, k)` with the "enough values
left" bound, `combination_sum` (reuse allowed), `count_queens(board)` with blocked squares and bitmasks,
`solve_sudoku` (bitmask candidates + most-constrained cell first), `tower_of_hanoi`. Tests check counts (`C(20, 10)`,
queens for `n = 1 … 10`, the CSES 8 × 8 board with blocked squares), compare unique permutations with
`next_permutation`, validate the Sudoku solution, and replay every Hanoi move.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 78 · Subsets](https://leetcode.com/problems/subsets/) | Medium | skip / take |
| [LeetCode 46 · Permutations](https://leetcode.com/problems/permutations/) | Medium | `used[]` array |
| [LeetCode 77 · Combinations](https://leetcode.com/problems/combinations/) | Medium | increasing choices, bound on what is left |
| [LeetCode 17 · Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) | Medium | one level per digit |
| [LeetCode 22 · Generate Parentheses](https://leetcode.com/problems/generate-parentheses/) | Medium | prune with open / close counts |
| [LeetCode 39 · Combination Sum](https://leetcode.com/problems/combination-sum/) | Medium | reuse allowed, non-decreasing order |
| [CSES 2165 · Tower of Hanoi](https://cses.fi/problemset/task/2165) | Introductory Problems | pure recursion |
| [LeetCode 79 · Word Search](https://leetcode.com/problems/word-search/) | Medium | grid search, mark and unmark |
| [LeetCode 131 · Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/) | Medium | cut positions |
| [LeetCode 93 · Restore IP Addresses](https://leetcode.com/problems/restore-ip-addresses/) | Medium | four levels with validity pruning |
| [LeetCode 51 · N-Queens](https://leetcode.com/problems/n-queens/) | Hard | column and diagonal checks |
| [CSES 1624 · Chessboard and Queens](https://cses.fi/problemset/task/1624) | Introductory Problems | queens with blocked squares |
| [LeetCode 37 · Sudoku Solver](https://leetcode.com/problems/sudoku-solver/) | Hard | most constrained cell first |
| [CSES 1625 · Grid Path Description](https://cses.fi/problemset/task/1625) | Introductory Problems | heavy pruning on a 7 × 7 grid |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1622 · Creating Strings](https://cses.fi/problemset/task/1622) | Introductory Problems | [01.01](../01-sorting/README.md) | sort, unique permutations |
| [LeetCode 47 · Permutations II](https://leetcode.com/problems/permutations-ii/) | Medium | [01.01](../01-sorting/README.md) | skip equal neighbours |
| [LeetCode 90 · Subsets II](https://leetcode.com/problems/subsets-ii/) | Medium | [01.01](../01-sorting/README.md) | skip duplicates on the same level |
| [LeetCode 40 · Combination Sum II](https://leetcode.com/problems/combination-sum-ii/) | Medium | [01.01](../01-sorting/README.md) | each value once, duplicates in the input |
| [LeetCode 473 · Matchsticks to Square](https://leetcode.com/problems/matchsticks-to-square/) | Medium | [01.01](../01-sorting/README.md) | longest sticks first for pruning |
| [LeetCode 1239 · Maximum Length of a Concatenated String with Unique Characters](https://leetcode.com/problems/maximum-length-of-a-concatenated-string-with-unique-characters/) | Medium | [01.10](../10-bit-manipulation/README.md) | each string as a letter mask |
| [LeetCode 698 · Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) | Medium | [01.01](../01-sorting/README.md), [01.10](../10-bit-manipulation/README.md) | sorted search with a used-mask |

## 10. Exercises

1. Generate all strings of `n` balanced parentheses and prove that the pruning "open < n, close < open" never cuts a
   valid string.
2. Print all subsets of size exactly `k` of `{1 … n}` whose sum is `S`, pruning with the smallest and largest possible
   remaining sums.
3. How many calls does the subsets recursion make for `n` elements?
4. Count the solutions of 8-queens using symmetry: place the first queen only in columns 0–3.

<details>
<summary>Answers</summary>

1. Any prefix of a balanced string has `open ≤ n` and `close ≤ open`; the rules only forbid prefixes that violate those,
   so every valid string is still reachable.
2. Choose values in increasing order; with `r` values still to pick from `[v, n]`, the remaining sum lies between the
   sum of the `r` smallest and the `r` largest available values — stop if `S` is outside that range.
3. `2ⁿ⁺¹ − 1` calls: a full binary tree of depth `n`.
4. Solutions are symmetric under the vertical mirror, so count the first-row columns `0 … 3` and double the result
   (`n` even; for odd `n` add the middle column once).

</details>

## References

- [USACO Guide · Complete Search with Recursion](https://usaco.guide/bronze/complete-rec)
- [cp-algorithms · Generating all K-combinations](https://cp-algorithms.com/combinatorics/generating_combinations.html)
- Donald Knuth, *Dancing Links* (exact cover, for the curious)
