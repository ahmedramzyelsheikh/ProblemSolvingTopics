# Phase 14 · Advanced techniques

Not new data structures, but new ways of using the old ones. When all queries are known in advance, answering them in
a clever **order** (offline processing, CDQ divide and conquer, parallel binary search) removes a dimension or an
online requirement. Bitsets divide the work by 64; randomisation gives simple algorithms that are fast with high
probability and resistant to anti-tests. The phase ends with the two problem types that are about **thinking** rather
than templates: interactive and constructive problems.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Offline queries](01-offline-queries/README.md) | reorder queries (by right end, by threshold) to turn hard online problems into sweeps |
| 02 | [CDQ divide and conquer](02-cdq-divide-and-conquer/README.md) | count 3D dominance and process updates/queries over time in `O(n log² n)` |
| 03 | [Parallel binary search](03-parallel-binary-search/README.md) | binary search the answer of every query at once with one shared sweep per round |
| 04 | [Bitset optimisation](04-bitset-optimisation/README.md) | subset sums, reachability and pair counting 64 times faster |
| 05 | [Randomised algorithms](05-randomised-algorithms/README.md) | random hashing of multisets, Freivalds' check, quickselect, sampling and shuffling |
| 06 | [Interactive problems](06-interactive-problems/README.md) | query budgets, adaptive judges, binary and ternary search against an oracle |
| 07 | [Constructive problems](07-constructive-problems/README.md) | build an object with given properties: invariants, greedy constructions, Havel–Hakimi |

| You have | Try |
|---|---|
| all queries in advance, an update order that does not matter | offline sorting (14.01) |
| points with three ordered keys, or updates and queries interleaved in time | CDQ (14.02) |
| "earliest time when each query becomes true", monotone | parallel binary search (14.03) |
| `O(n²)` or `O(n · W)` boolean work with `n, W ≈ 10⁴ – 10⁵` | bitsets (14.04) |
| equality of multisets / matrices, or adversarial inputs | randomisation (14.05) |
| the judge answers questions | interactive techniques (14.06) |
| "print any … such that …" | constructive thinking (14.07) |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
