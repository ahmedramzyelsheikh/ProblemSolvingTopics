# 04.05 · Disjoint set union

> A disjoint set union (union–find) keeps a partition of `n` elements into groups and supports two operations: merge
> the groups of `a` and `b`, and ask whether `a` and `b` are in the same group. Each group is a tree whose root is its
> representative. With **union by size** and **path compression** both operations run in `O(α(n))` — effectively
> constant.

---

## 1. The idea

Store `parent[x]`; a root points to itself.

- **find(x):** follow parents to the root. **Path compression** then points every vertex on that path directly at the
  root, so the next find is one step.
- **unite(a, b):** find both roots; if they differ, attach the **smaller** tree under the larger one (**union by
  size**, or by rank) and add the sizes.

![trace](images/union-find-trace.svg)

![compression](images/path-compression.svg)

Union by size alone keeps every tree at height `≤ log₂ n` (a vertex's tree at least doubles each time its root changes).
Together with path compression the amortised cost is `O(α(n))`, where `α` is the inverse Ackermann function
(`α(n) ≤ 4` for any practical `n`).

| Quantity | How |
|---|---|
| number of groups | start at `n`, subtract 1 on every successful union |
| size of `x`'s group | `size[find(x)]` |
| does edge `(a, b)` close a cycle? | `unite(a, b)` returns false |
| edges needed to connect everything | `components − 1` |

```mermaid
flowchart TD
    A["unite(a, b)"] --> B["ra = find(a), rb = find(b)"]
    B --> C{"ra == rb?"}
    C -- yes --> D["already together (edge closes a cycle)"]
    C -- no --> E["attach the smaller root under the larger"]
    E --> F["size[larger] += size[smaller], components −= 1"]
    G["find(x)"] --> H["walk to the root"]
    H --> I["second pass: point every vertex on the path to the root"]
```

**Offline trick.** DSU only merges. When a problem deletes edges, process it **backwards** (add edges in reverse); when
queries ask "connected using edges of weight ≤ w", sort edges and queries by weight and add edges while answering.

## 2. Complexity

| Version | find / unite |
|---|---|
| no heuristics | `O(n)` worst case (a chain) |
| union by size only | `O(log n)` |
| path compression only | `O(log n)` amortised |
| both | `O(α(n))` amortised |

Memory: two integer arrays of size `n`.

## 3. When to use

| Signal | Use |
|---|---|
| "are `a` and `b` connected?" while edges are only added | DSU |
| count components / largest component after each addition | DSU with sizes |
| "which edge creates a cycle", "redundant connection" | first failed `unite` |
| equivalence relations (`a == b` constraints, merging accounts) | DSU over the items |
| edges are removed over time | reverse the process, then DSU |
| "connected using only edges with weight ≤ w" | sort edges and queries, sweep with DSU |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| need the actual path or distances | DSU forgets the structure | BFS / DFS (Phase 5) |
| edges are deleted online and queries are interleaved | no deletion | offline reverse, rollback DSU + divide and conquer (04.06, Phase 14) |
| directed reachability | union is symmetric | SCC / DFS (Phase 5, 6) |
| relations with values (differences, parity) | plain DSU only knows "same set" | weighted / parity DSU (04.06) |

## 5. Pitfalls

- Comparing `parent[a] == parent[b]` instead of `find(a) == find(b)`.
- Reading `size[x]` for a non-root `x` — always `size[find(x)]`.
- Recursive `find` on a long chain before compression overflows the stack; use the two-pass loop.
- Counting components: decrement only when the roots differ.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dsu.hpp`](../../../cpp/include/trees/dsu.hpp) | [`dsu_test.cpp`](../../../cpp/tests/trees/dsu_test.cpp) |
| C# | [`DisjointSetUnion.cs`](../../../csharp/src/Algorithms/Trees/DisjointSetUnion.cs) | [`DisjointSetUnionTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/DisjointSetUnionTests.cs) |
| Java | [`DisjointSetUnion.java`](../../../java/src/main/java/algorithms/trees/DisjointSetUnion.java) | [`DisjointSetUnionTest.java`](../../../java/src/test/java/algorithms/trees/DisjointSetUnionTest.java) |

Implemented: `DisjointSetUnion` with iterative two-pass path compression and union by size (`find`, `unite`, `same`,
`size`, `components`). Tests compare with a relabelling brute force on 100 random sequences of 200 operations and build a
chain of 10⁶ elements.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1971 · Find if Path Exists in Graph](https://leetcode.com/problems/find-if-path-exists-in-graph/) | Easy | one `same` query |
| [LeetCode 547 · Number of Provinces](https://leetcode.com/problems/number-of-provinces/) | Medium | count components |
| [Library Checker unionfind · Unionfind](https://judge.yosupo.jp/problem/unionfind) | data_structure | the raw operations, `5 · 10⁵` queries |
| [LeetCode 684 · Redundant Connection](https://leetcode.com/problems/redundant-connection/) | Medium | first edge whose `unite` fails |
| [LeetCode 990 · Satisfiability of Equality Equations](https://leetcode.com/problems/satisfiability-of-equality-equations/) | Medium | unite all `==`, then check `!=` |
| [CSES 1666 · Building Roads](https://cses.fi/problemset/task/1666) | Graph Algorithms | connect component representatives |
| [CSES 1676 · Road Construction](https://cses.fi/problemset/task/1676) | Graph Algorithms | components and the largest size after each road |
| [Codeforces 1167C · News Distribution](https://codeforces.com/problemset/problem/1167/C) | 1400 | size of each vertex's group |
| [LeetCode 128 · Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Medium | unite `x` with `x + 1` through a hash map |
| [LeetCode 721 · Accounts Merge](https://leetcode.com/problems/accounts-merge/) | Medium | unite accounts sharing an e-mail |
| [Codeforces 25D · Roads not only in Berland](https://codeforces.com/problemset/problem/25/D) | 1900 | redundant edges reused to join components |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1202 · Smallest String With Swaps](https://leetcode.com/problems/smallest-string-with-swaps/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | sort the letters inside each component |
| [Codeforces 1609D · Social Network](https://codeforces.com/problemset/problem/1609/D) | 1600 | [01.01](../../01-core-techniques/01-sorting/README.md) | sizes of the largest components after each step |
| [LeetCode 1579 · Remove Max Number of Edges to Keep Graph Fully Traversable](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) | Hard | [01.09](../../01-core-techniques/09-greedy/README.md) | two DSUs, shared edges first |
| [LeetCode 952 · Largest Component Size by Common Factor](https://leetcode.com/problems/largest-component-size-by-common-factor/) | Hard | [03.03](../../03-math/03-factorization-and-divisors/README.md) | unite each number with its prime factors |
| [Codeforces 1213G · Path Queries](https://codeforces.com/problemset/problem/1213/G) | 1800 | [01.01](../../01-core-techniques/01-sorting/README.md) | edges and queries sorted by weight, pairs `+= s₁ · s₂` |
| [LeetCode 1697 · Checking Existence of Edge Length Limited Paths](https://leetcode.com/problems/checking-existence-of-edge-length-limited-paths/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | offline sweep over sorted limits |

## 8. Exercises

1. Start with 5 singletons and run `unite(0, 1)`, `unite(2, 3)`, `unite(0, 2)`. How many groups remain?
2. Adding `m` edges to `n` vertices leaves `c` components. How many of the `unite` calls failed?
3. Why does union by size alone guarantee height `≤ log₂ n`?
4. Edges are deleted one by one and after each deletion you must report the number of components. How do you use a DSU?

<details>
<summary>Answers</summary>

1. 2 (`{0, 1, 2, 3}` and `{4}`).
2. Each successful union removes one component, so `n − c` succeeded and `m − (n − c)` failed.
3. A vertex's depth grows only when its root is attached under another root, which happens only if the other tree is at
   least as large — its tree size at least doubles, which can happen at most `log₂ n` times.
4. Read all deletions, start from the final graph, and add the deleted edges in reverse order; record the component
   count before each addition and print the records backwards.

</details>

## References

- [cp-algorithms · Disjoint Set Union](https://cp-algorithms.com/data_structures/disjoint_set_union.html)
- [USACO Guide · Disjoint Set Union](https://usaco.guide/gold/dsu)
- CLRS, chapter 19 (Data Structures for Disjoint Sets)
