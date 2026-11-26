# 04.06 · DSU variants: rollback, weighted and parity

> Three small changes make the disjoint set union much more powerful. **Rollback** undoes the latest unions, which lets
> a DFS or divide and conquer explore "add these edges, then remove them". **Weighted** (potential) DSU stores
> `value[v] − value[root]` on each vertex, so it can check and answer relations like `x_b − x_a = w`. **Parity** DSU is
> the same idea modulo 2 — "same colour" / "different colour" — and detects odd cycles online.

---

## 1. Rollback DSU

Keep union by size but **drop path compression**: compression changes many parents, which would be expensive to undo.
Each `unite` pushes the root it attached (or a marker for "nothing changed") onto a history stack. `snapshot()` returns
the stack size; `rollback(s)` pops back to that size, detaching each recorded root and restoring the sizes.

![rollback](images/rollback.svg)

Without compression `find` costs `O(log n)` (union by size bounds the height), and each undo is `O(1)`.

Typical uses: DFS over a tree of versions (persistent union–find offline), dynamic connectivity offline (each edge lives
on a time interval, inserted into a segment tree over time — Phase 7), and "try each candidate, then undo".

## 2. Weighted (potential) DSU

Each vertex stores `offset[v] = value[v] − value[parent[v]]`. Along the path to the root the offsets add up to
`value[v] − value[root]`; path compression keeps that sum when it rewires `v` to the root.

`unite(a, b, w)` records `value[b] − value[a] = w`:

- same root: the relation is **consistent** iff `pot(b) − pot(a) = w`;
- different roots `ra`, `rb`: attach `rb` under `ra` with `offset[rb] = w + pot(a) − pot(b)` (or the opposite sign when
  `ra` goes under `rb`).

![weighted](images/weighted.svg)

The same works for any group: products instead of sums (LeetCode 399, ratios), XOR instead of sums (bit relations).

## 3. Parity DSU

The group modulo 2: `parity[v] = colour[v] ⊕ colour[parent[v]]`. `unite(a, b, different)` merges and checks
`colour(a) ⊕ colour(b) = different`. A failed check means an **odd cycle**: the graph built so far is not bipartite.
It answers "is the graph still bipartite after each added edge?" online, which a single BFS colouring cannot.

```mermaid
flowchart TD
    A["relation between a and b"] --> B{"kind"}
    B -- "only 'together'" --> C["plain DSU (04.05)"]
    B -- "value difference / ratio" --> D["weighted DSU: offsets to the parent"]
    B -- "same / different colour" --> E["parity DSU: XOR to the parent"]
    A --> F{"must undo unions?"}
    F -- yes --> G["rollback DSU: no compression, history stack"]
```

## 4. Complexity

| Variant | find | unite | undo |
|---|---|---|---|
| rollback (size, no compression) | `O(log n)` | `O(log n)` | `O(1)` per union |
| weighted / parity (size + compression) | `O(α(n))` amortised | `O(α(n))` | — |

## 5. When to use

| Signal | Use |
|---|---|
| "given `x_b − x_a = w` facts, detect a contradiction / answer differences" | weighted DSU |
| ratios `a / b = k` | weighted DSU with products (or logarithms) |
| "two teams / two colours", "liars and truth-tellers", "is it still bipartite?" | parity DSU |
| offline queries on versions, or add-then-remove edges in a recursion | rollback DSU |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| rollback DSU with path compression | undoing compression is not `O(1)` | union by size only |
| deletions in arbitrary order online | rollback undoes only the latest unions | offline segment tree over time (Phase 7) |
| a static graph, one bipartiteness check | DSU is unnecessary | BFS colouring (Phase 5) |
| inequality constraints (`x_b − x_a ≤ w`) | not an equality group | Bellman–Ford on difference constraints (Phase 6) |

## 7. Pitfalls

- In weighted DSU, read `pot(a)` and `pot(b)` **after** both finds (the finds compress and update offsets).
- Sign of the offset when attaching `ra` under `rb` instead of `rb` under `ra`.
- Overflow of summed offsets — use 64-bit.
- Rollback: record a marker even for failed unions if the caller pops "one entry per call".

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dsu_variants.hpp`](../../../cpp/include/trees/dsu_variants.hpp) | [`dsu_variants_test.cpp`](../../../cpp/tests/trees/dsu_variants_test.cpp) |
| C# | [`DsuVariants.cs`](../../../csharp/src/Algorithms/Trees/DsuVariants.cs) | [`DsuVariantsTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/DsuVariantsTests.cs) |
| Java | [`RollbackDsu.java`](../../../java/src/main/java/algorithms/trees/RollbackDsu.java), [`WeightedDsu.java`](../../../java/src/main/java/algorithms/trees/WeightedDsu.java), [`ParityDsu.java`](../../../java/src/main/java/algorithms/trees/ParityDsu.java) | [`DsuVariantsTest.java`](../../../java/src/test/java/algorithms/trees/DsuVariantsTest.java) |

Implemented: `RollbackDsu` (`unite`, `snapshot`, `rollback`, `same`, `size`, `components`), `WeightedDsu` (`unite` with a
difference, `difference`, `potential`), `ParityDsu` (`unite` with same/different, `different`). Tests use nested
snapshots against copied labellings, hidden random values with injected lies, and hidden random colourings.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 785 · Is Graph Bipartite?](https://leetcode.com/problems/is-graph-bipartite/) | Medium | parity DSU: every edge says "different" |
| [LeetCode 399 · Evaluate Division](https://leetcode.com/problems/evaluate-division/) | Medium | weighted DSU with ratios |
| [Codeforces 1702E · Split Into Two Sets](https://codeforces.com/problemset/problem/1702/E) | 1600 | parity: dominoes sharing a number differ |
| [Codeforces 1850H · The Third Letter](https://codeforces.com/problemset/problem/1850/H) | 1700 | weighted DSU consistency |
| [Codeforces 1594D · The Number of Imposters](https://codeforces.com/problemset/problem/1594/D) | 1700 | parity DSU + choose the larger colour per component |
| [Library Checker unionfind_with_potential · Unionfind with Potential](https://judge.yosupo.jp/problem/unionfind_with_potential) | data_structure | potentials modulo 998244353 |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker persistent_unionfind · Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | data_structure | [04.01](../01-tree-traversals/README.md) | versions form a tree; walk it with rollback |

## 10. Exercises

1. Why does path compression make rollback expensive?
2. Facts: `b − a = 3`, `c − b = 4`, `c − a = 8`. Which fact is the first contradiction, and how does the weighted DSU
   notice it?
3. A triangle where every edge says "different colour": what does the parity DSU report?
4. What is the cost of `find` in a rollback DSU, and why?

<details>
<summary>Answers</summary>

1. One `find` may rewire many parents; undoing it would need to log every change, and the amortised analysis of
   compression breaks when operations are undone and repeated.
2. `c − a = 8`: after the first two, `a`, `b`, `c` share a root and `pot(c) − pot(a) = 7 ≠ 8`, so `unite` returns false.
3. The first two edges merge; the third has `parity(a) ⊕ parity(c) = 0` but asks for 1 — an odd cycle, not bipartite.
4. `O(log n)`: union by size bounds the height by `log₂ n`, and without compression each find walks that height.

</details>

## References

- [cp-algorithms · DSU: support the parity of the path length, DSU with rollback ideas](https://cp-algorithms.com/data_structures/disjoint_set_union.html)
- [USACO Guide · Offline Deletion (DSU with rollback)](https://usaco.guide/adv/offline-del)
