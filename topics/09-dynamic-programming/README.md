# Phase 9 · Dynamic programming

Break a problem into states, describe each state through smaller ones, and evaluate every state once. This phase
starts with how to choose a state and the classic families — knapsack, subsequences, grids, intervals and DAGs — and
continues with states over subsets, digits, trees and probabilities, and the techniques that make large transitions
fast.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [DP state design](01-state-design/README.md) | find the state, transition, base and order; top-down vs bottom-up; counting vs optimising |
| 02 | [Knapsack family](02-knapsack/README.md) | 0/1, unbounded and bounded knapsack, subset sums, DP over value, rebuilding the choice |
| 03 | [Longest increasing subsequence](03-longest-increasing-subsequence/README.md) | LIS in `O(n log n)`, rebuild one, count them, chains of pairs |
| 04 | [LCS and edit distance](04-lcs-and-edit-distance/README.md) | align two sequences: LCS, edit distance, palindromic subsequences, rebuilding |
| 05 | [Grid DP](05-grid-dp/README.md) | paths, cheapest paths, squares, backwards and two-walker states on grids |
| 06 | [Interval DP](06-interval-dp/README.md) | split points, end-only games and "processed last" intervals in `O(n³)` / `O(n²)` |
| 07 | [DP on DAGs](07-dag-dp/README.md) | longest / shortest paths and path counts in topological order |
| 08 | [Bitmask DP](08-bitmask-dp/README.md) | states over subsets of `n ≤ 20` items: TSP, Hamiltonian paths, assignment, packing |
| 09 | [SOS DP](09-sos-dp/README.md) | sums over all subsets / supersets in `O(n 2ⁿ)`, AND / OR convolutions |
| 10 | [Digit DP](10-digit-dp/README.md) | count numbers up to `10¹⁸` with a digit property using a tight flag |
| 11 | [Tree DP](11-tree-dp/README.md) | independent sets, matchings, covers and counts on trees; tree knapsack |
| 12 | [Probability and expected value DP](12-probability-dp/README.md) | forward distributions, backward expectations, linearity of expectation |
| 13 | [Broken profile DP](13-broken-profile/README.md) | tilings and row-constrained grids with a profile mask |

| Shape of the state | Typical size | Topic |
|---|---|---|
| a prefix / an amount | `n`, `W` | 09.01, 09.02 |
| a position + the last value | `n` with binary search | 09.03 |
| two prefixes | `n · m` | 09.04 |
| a cell (+ a little history) | `rows · cols` | 09.05 |
| an interval | `n²` | 09.06 |
| a vertex of a DAG | `V + E` | 09.07 |
| a subset of `n ≤ 20` items | `2ⁿ` (× `n`) | 09.08, 09.09 |
| position + tight flag + digit memory | `19 × …` | 09.10 |
| a subtree | `n` tuples | 09.11 |
| a probability / expectation per state | as in the process | 09.12 |
| a cell + a profile mask | `n · m · 2^m` | 09.13 |

Coming next in this phase: the optimisations (monotonic queue, convex hull trick and Li Chao tree, divide and
conquer, Knuth, Aliens, slope trick).

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
