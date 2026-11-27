# 08.03 · Rerooting

> Many tree questions ask for a value "with the tree rooted at `v`" for **every** `v`: sum of distances, farthest
> vertex, number of edges to reverse. Computing each from scratch is `O(n²)`. Rerooting does two passes: a bottom-up
> pass at one root, then a top-down pass that hands each child the answer of "everything except its own subtree".
> `O(n)` in total, for any combination that merges like a commutative monoid.

---

## 1. The idea

Describe the value of a rooted subtree with three operations:

| Operation | Meaning | Sum of distances |
|---|---|---|
| `identity` | nothing collected yet | `(count 0, sum 0)` |
| `add_edge(t, child, parent)` | a child's subtree value seen from its parent | `(c, s + c)` — every vertex is one edge further |
| `merge(a, b)` | combine contributions of different children | componentwise sum |
| `add_vertex(acc, v)` | finish the subtree by adding `v` itself | `(c + 1, s)` |

**Pass 1 (down).** Root at `0`; in reverse preorder,
`down[v] = add_vertex(merge over children c of add_edge(down[c], c, v), v)`.

**Pass 2 (up).** In preorder, `v` knows all neighbour contributions: children's from `down`, the parent's from
`up[v]`. Its answer is `add_vertex(merge(all), v)`. For each child `c`, the tree "without `c`'s subtree" is `v`
with every contribution except `c`'s — taken from prefix and suffix merges, so no inverse operation is needed:

```
up[c] = add_edge(add_vertex(prefix[i] ∘ suffix[i + 1], v), v, c)
```

![two passes](images/two-passes.svg)

For sums of distances there is also a closed form, `ans[c] = ans[v] + n − 2 · size[c]` (the table above): moving the
root across an edge brings `size[c]` vertices one step closer and the other `n − size[c]` one step further.

```mermaid
flowchart TD
    A["answer needed for every root"] --> B["define identity, add_edge, merge, add_vertex"]
    B --> C["pass 1: down[v] in reverse preorder"]
    C --> D["pass 2: prefix/suffix of neighbour contributions"]
    D --> E["answer[v] = add_vertex(all, v)"]
    D --> F["up[child] = everything except that child"]
```

## 2. Complexity

| Step | Time | Memory |
|---|---|---|
| pass 1 | `O(n)` merges | `O(n)` values |
| pass 2 | `O(Σ deg) = O(n)` merges | prefix/suffix per vertex |

With an invertible `merge` (sums), `up` can subtract instead of using prefix/suffix arrays.

## 3. When to use

| Signal | Use |
|---|---|
| "for each vertex as the root / as the capital / as the start" | rerooting |
| sum or maximum of distances from every vertex | `(count, sum)` or heights |
| minimum edge reversals for every root on a directed tree | contribution = reversals needed |
| the best root by some score | compute all, take the best |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only one root matters | the second pass is wasted | one bottom-up pass |
| the combination is not associative/commutative | prefix/suffix merges break | rethink the state, or keep order explicitly |
| queries are about pairs, not "per root" | — | LCA (08.01), centroid decomposition (phase 8, part 2) |

## 5. Pitfalls

- Recursion depth on a path of `2 · 10⁵` vertices: use preorder arrays (04.01).
- Recomputing the merge of all other children for every child: that is `O(deg²)` on a star.
- Mixing "value of a subtree" with "contribution through an edge": apply `add_edge` exactly once per edge.
- Overflow: sums of distances reach `n² / 2 ≈ 2 · 10¹⁰` for `n = 2 · 10⁵`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`rerooting.hpp`](../../../cpp/include/advanced_trees/rerooting.hpp) | [`rerooting_test.cpp`](../../../cpp/tests/advanced_trees/rerooting_test.cpp) |
| C# | [`Rerooting.cs`](../../../csharp/src/Algorithms/AdvancedTrees/Rerooting.cs) | [`RerootingTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/RerootingTests.cs) |
| Java | [`Rerooting.java`](../../../java/src/main/java/algorithms/advancedtrees/Rerooting.java) | [`RerootingTest.java`](../../../java/src/test/java/algorithms/advancedtrees/RerootingTest.java) |

Implemented: generic `reroot(adjacency, identity, merge, add_edge, add_vertex)` with prefix/suffix merges, and two
instances: `sum_of_distances` and `farthest_distances`. Tests compare both with a BFS from every vertex and check a
custom instance (subtree size from every root is `n`).

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1132 · Tree Distances I](https://cses.fi/problemset/task/1132) | Tree Algorithms | farthest vertex from every vertex |
| [CSES 1133 · Tree Distances II](https://cses.fi/problemset/task/1133) | Tree Algorithms | sum of distances |
| [LeetCode 834 · Sum of Distances in Tree](https://leetcode.com/problems/sum-of-distances-in-tree/) | Hard | `ans[c] = ans[v] + n − 2·size[c]` |
| [LeetCode 310 · Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/) | Medium | heights from every root |
| [Codeforces 219D · Choosing Capital for Treeland](https://codeforces.com/problemset/problem/219/D) | 1700 | reversals needed per root |
| [Codeforces 1092F · Tree with Maximum Cost](https://codeforces.com/problemset/problem/1092/F) | 1900 | weighted sum of distances |
| [Codeforces 1187E · Tree Painting](https://codeforces.com/problemset/problem/1187/E) | 2100 | sum of subtree sizes per root |
| [Codeforces 1324F · Maximum White Subtree](https://codeforces.com/problemset/problem/1324/F) | 1800 | take a child only if it helps |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 2858 · Minimum Edge Reversals So Every Node Is Reachable](https://leetcode.com/problems/minimum-edge-reversals-so-every-node-is-reachable/) | Hard | [05.01](../../05-graph-traversal/01-graph-representations/README.md) | directed edges stored with a direction flag |
| [Codeforces 543D · Road Improvement](https://codeforces.com/problemset/problem/543/D) | 2300 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | products modulo a prime, no division: prefix/suffix |

## 8. Exercises

1. From the diagram's table, check `ans[3]` by counting distances directly.
2. Why are prefix and suffix merges needed instead of "total minus child"?
3. Give `identity`, `add_edge`, `merge`, `add_vertex` for "height of the tree from every root".
4. What is the cost of computing `up` naively for a star with `n` leaves?

<details>
<summary>Answers</summary>

1. From 3: vertex 2 at 1; 4, 5, 0 at 2; 1 at 3. Total `1 + 2 + 2 + 2 + 3 = 10`.
2. `merge` need not have an inverse (maximum, products modulo a number that can be 0). Prefix/suffix gives "all but
   one" with only merges.
3. `identity = 0`, `add_edge(h) = h + 1`, `merge = max`, `add_vertex(acc) = acc`.
4. The centre merges `n − 1` contributions for each of its `n − 1` children: `Θ(n²)`.

</details>

## References

- [USACO Guide · DP on Trees – Solving For All Roots](https://usaco.guide/gold/all-roots)
- [Codeforces · The Ultimate Reroot Template](https://codeforces.com/blog/entry/124286)
- [CSES · Tree Distances II](https://cses.fi/problemset/task/1133)
