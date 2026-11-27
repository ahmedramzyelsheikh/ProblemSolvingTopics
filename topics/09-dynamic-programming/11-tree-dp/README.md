# 09.11 · Tree DP

> On a rooted tree every subtree is an independent sub-problem: compute a small tuple per vertex from its
> children's tuples, children first. Independent sets keep `(take, skip)`, matchings `(free, matched)`, vertex covers
> `(in, out)`, counting keeps products. With "a value for every root" this becomes rerooting (08.03); with a
> knapsack inside each vertex, merging children costs `O(n²)` in total.

---

## 1. The idea

Root the tree (04.01) and visit vertices in reverse preorder, so children are done before their parent.

```
take[v] = w[v] + Σ skip[c]                          independent set
skip[v] = Σ max(take[c], skip[c])

free[v]    = Σ best[c]                              matching: v unmatched
matched[v] = free[v] + max over c of (free[c] + 1 − best[c])   v matched to one child c

in[v]  = 1 + Σ min(in[c], out[c])                   vertex cover
out[v] = Σ in[c]                                    v not in the cover → every child is
```

![independent set](images/independent-set.svg)

**Counting.** Replace `max` by `+` and sums by products: independent sets
`take[v] = Π skip[c]`, `skip[v] = Π (take[c] + skip[c])`.

**Tree knapsack.** `best[v][k]` = best value using `k` vertices of the subtree of `v`. Merging a child of size `s`
into a parent whose processed part has size `t` costs `t · s`; summed over the tree this is `O(n²)` (every pair of
vertices is combined once, at their LCA).

```mermaid
flowchart TD
    A["tree, optimise / count over choices per vertex"] --> B["tuple per vertex describing its subtree"]
    B --> C["children before parent: reverse preorder"]
    C --> D{"answer for one root or all roots?"}
    D -- one --> E["read the root's tuple"]
    D -- all --> F["rerooting (08.03)"]
    B --> G{"a size dimension (k vertices)?"}
    G -- yes --> H["merge sizes carefully: O(n²) total"]
```

## 2. Complexity

| Variant | Time | Memory |
|---|---|---|
| constant-size tuple | `O(n)` | `O(n)` |
| tuple indexed by a value up to `K` | `O(nK)` or `O(nK²)` | `O(nK)` |
| tree knapsack by subtree size | `O(n²)` | `O(n²)` (or `O(n)` with small-to-large reuse) |

## 3. When to use

| Signal | Use |
|---|---|
| "choose vertices with no two adjacent", "cover all edges" | `(take, skip)` / `(in, out)` |
| maximum matching on a tree | `(free, matched)` |
| longest / heaviest path through a vertex | best two child chains |
| "exactly `k` vertices in a connected part" | tree knapsack |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the same answer for every possible root | `n` runs | rerooting (08.03) |
| the graph has cycles | children are not independent | bitmask / general graph methods |
| per-subtree sets or modes | tuples are not enough | small-to-large (08.04), merging (07.10) |

## 5. Pitfalls

- Recursion depth `n` on a path: use the iterative preorder (04.01).
- Counting matchings vs vertex covers: a vertex with no children has `matched = −∞`, not 0 (here 0 works because the
  answer takes the maximum).
- Tree knapsack with arrays of size `n` per vertex instead of `size[v]`: `O(n³)` time and `O(n²)` memory.
- Modular products: reduce after every multiplication.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`tree_dp.hpp`](../../../cpp/include/dynamic_programming/tree_dp.hpp) | [`tree_dp_test.cpp`](../../../cpp/tests/dynamic_programming/tree_dp_test.cpp) |
| C# | [`TreeDp.cs`](../../../csharp/src/Algorithms/DynamicProgramming/TreeDp.cs) | [`TreeDpTests.cs`](../../../csharp/tests/Algorithms.Tests/DynamicProgramming/TreeDpTests.cs) |
| Java | [`TreeDp.java`](../../../java/src/main/java/algorithms/dp/TreeDp.java) | [`TreeDpTest.java`](../../../java/src/test/java/algorithms/dp/TreeDpTest.java) |

Implemented: `max_weight_independent_set`, `max_matching`, `min_vertex_cover` and `count_independent_sets`, all
iterative. Tests compare with enumerating every vertex subset and every edge subset of random trees.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1674 · Subordinates](https://cses.fi/problemset/task/1674) | Tree Algorithms | subtree sizes |
| [LeetCode 337 · House Robber III](https://leetcode.com/problems/house-robber-iii/) | Medium | take / skip |
| [CSES 1130 · Tree Matching](https://cses.fi/problemset/task/1130) | Tree Algorithms | free / matched |
| [LeetCode 968 · Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/) | Hard | three states per vertex |
| [LeetCode 124 · Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | Hard | best chain + path through v |
| [Codeforces 1083A · The Fair Nut and the Best Path](https://codeforces.com/problemset/problem/1083/A) | 1800 | two best chains |
| [Codeforces 1528A · Parsa's Humongous Tree](https://codeforces.com/problemset/problem/1528/A) | 1600 | each vertex at an end of its range |
| [Codeforces 461B · Appleman and Tree](https://codeforces.com/problemset/problem/461/B) | 2000 | count cuts: (no black, one black) |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1336A · Linova and Kingdom](https://codeforces.com/problemset/problem/1336/A) | 1600 | [01.01](../../01-core-techniques/01-sorting/README.md) | depth − subtree size, then sort |
| [Codeforces 815C · Karen and Supermarket](https://codeforces.com/problemset/problem/815/C) | 2400 | [09.02](../02-knapsack/README.md) | tree knapsack by subtree size |

## 8. Exercises

1. In the diagram, why is `take` of the root `3 + 5 + 8 = 16`?
2. Path `0 – 1 – 2 – 3 – 4`: list `(free, matched)` from the leaf upwards.
3. Why does merging subtree sizes in the tree knapsack cost `O(n²)` overall?
4. Count independent sets of a star with `k` leaves.

<details>
<summary>Answers</summary>

1. Taking the root (weight 3) forbids its children, so it adds their `skip` values: 5 (left) and 8 (right).
2. Rooted at 0, from vertex 4 up: `4: (0, 0)`, `3: (0, 1)`, `2: (1, 1)`, `1: (1, 2)`, `0: (2, 2)` → answer 2.
3. The product `t · s` counts pairs (one vertex already merged, one from the new child); every pair of vertices is
   counted once, at their lowest common ancestor.
4. `2ᵏ + 1`: centre not taken (each leaf free) or centre taken (no leaves).

</details>

## References

- [USACO Guide · DP on Trees](https://usaco.guide/gold/dp-trees)
- [Codeforces · DP on Trees Tutorial](https://codeforces.com/blog/entry/20935)
- [CSES · Tree Matching](https://cses.fi/problemset/task/1130)
