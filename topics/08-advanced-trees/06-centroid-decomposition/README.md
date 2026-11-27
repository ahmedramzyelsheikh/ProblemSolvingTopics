# 08.06 · Centroid decomposition

> A **centroid** is a vertex whose removal leaves pieces of at most half the size. Remove it, recurse into every
> piece, and you get a centroid tree of depth `⌊log₂ n⌋ + 1`. Every path `u – v` passes through exactly one "highest"
> centroid that separates them, so questions about **all paths** (count paths of length `k`, nearest marked vertex)
> are answered centroid by centroid in `O(n log n)`.

---

## 1. The idea

**Finding a centroid.** Compute subtree sizes in the current component; start anywhere and step into a child whose
subtree is larger than half the component until none is. The vertex where you stop is a centroid.

**Decomposition.**

```
decompose(component, parent_centroid):
    c = centroid(component)
    centroid_parent[c] = parent_centroid
    record dist(c, x) for every x in the component            O(size)
    remove c
    for each remaining piece P adjacent to c: decompose(P, c)
```

![levels](images/levels.svg)

Each vertex lies in `≤ log₂ n + 1` components, so all the BFS work totals `O(n log n)`, and every vertex stores its
list of `(centroid ancestor, distance)`.

**Counting paths of length `k`.** For centroid `c`, let `whole_c[d]` be the number of vertices of its component at
distance `d` from `c`. Pairs `(u, v)` with `dist(u, c) + dist(c, v) = k` include pairs inside the same piece, whose
real path does not pass through `c`; subtract them with `inner_p[d]` (vertices of piece `p` at distance `d` from `c`):

```
ordered pairs through c = Σ_d whole_c[d] · whole_c[k − d] − Σ_{piece p} Σ_d inner_p[d] · inner_p[k − d]
```

**Nearest marked vertex.** `mark(v)`: for every centroid ancestor `c` of `v`, `best[c] = min(best[c], dist(v, c))`.
`nearest(v) = min over ancestors c of dist(v, c) + best[c]` — both `O(log n)`.

```mermaid
flowchart TD
    A["question about all paths / distances"] --> B["find centroid of the component"]
    B --> C["handle paths through it: depths from the centroid"]
    C --> D["remove it, recurse into pieces"]
    D --> E["depth ≤ log2 n + 1: O(n log n) total"]
    E --> F["online: store (centroid ancestor, distance) per vertex"]
```

## 2. Complexity

| Part | Time | Memory |
|---|---|---|
| decomposition with distances | `O(n log n)` | `O(n log n)` pairs |
| count paths of length `k` | `O(n log n)` | `O(n log n)` |
| mark / nearest marked | `O(log n)` each | `O(n)` |
| path counting with a Fenwick tree per centroid | `O(n log² n)` | — |

## 3. When to use

| Signal | Use |
|---|---|
| count / sum over **all** pairs of vertices with a path condition | centroid by centroid |
| online "closest marked / coloured vertex" with updates | ancestors in the centroid tree |
| paths of length exactly `k` or in `[a, b]` | depth counts (+ Fenwick for ranges) |
| distribution of all pairwise distances | depth counts multiplied (with FFT for large `n`) |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a single path or pair per query | decomposition is overkill | LCA (08.01) |
| path aggregates with updates | centroids do not keep paths together | HLD (08.05), link-cut tree (08.10) |
| per-subtree statistics | — | small-to-large (08.04), Euler tour (04.04) |

## 5. Pitfalls

- Recomputing sizes for the whole tree instead of the current component: `O(n²)`.
- Forgetting to subtract same-piece pairs when counting through a centroid.
- Counting ordered pairs and forgetting to halve (or counting `(u, u)` for `k = 0`).
- Recursion on a path graph: depth is only `log n` in the centroid tree, but a recursive DFS inside a component of
  size `10⁵` still overflows; use BFS orders.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`centroid_decomposition.hpp`](../../../cpp/include/advanced_trees/centroid_decomposition.hpp) | [`centroid_decomposition_test.cpp`](../../../cpp/tests/advanced_trees/centroid_decomposition_test.cpp) |
| C# | [`CentroidDecomposition.cs`](../../../csharp/src/Algorithms/AdvancedTrees/CentroidDecomposition.cs) | [`CentroidDecompositionTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/CentroidDecompositionTests.cs) |
| Java | [`CentroidDecomposition.java`](../../../java/src/main/java/algorithms/advancedtrees/CentroidDecomposition.java), [`NearestMarked.java`](../../../java/src/main/java/algorithms/advancedtrees/NearestMarked.java) | [`CentroidDecompositionTest.java`](../../../java/src/test/java/algorithms/advancedtrees/CentroidDecompositionTest.java) |

Implemented: an iterative `CentroidDecomposition` (centroid parent, level, `(centroid, distance)` lists),
`count_paths_of_length` and `NearestMarked`. Tests check the depth bound, the halving of component sizes, every stored
distance against BFS, path counts against all pairs, and nearest-marked answers against brute force.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2079 · Finding a Centroid](https://cses.fi/problemset/task/2079) | Tree Algorithms | the centroid itself |
| [CSES 2080 · Fixed-Length Paths I](https://cses.fi/problemset/task/2080) | Tree Algorithms | depth counts through each centroid |
| [Codeforces 161D · Distance in Tree](https://codeforces.com/problemset/problem/161/D) | 1800 | the same with small `k` |
| [Codeforces 342E · Xenia and Tree](https://codeforces.com/problemset/problem/342/E) | 2400 | nearest marked vertex online |
| [Codeforces 321C · Ciel the Commander](https://codeforces.com/problemset/problem/321/C) | 2100 | ranks = levels in the centroid tree |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 2081 · Fixed-Length Paths II](https://cses.fi/problemset/task/2081) | Tree Algorithms | [07.02](../../07-range-queries/02-fenwick-tree/README.md) | lengths in `[k1, k2]` with prefix counts |
| [Codeforces 715C · Digit Tree](https://codeforces.com/problemset/problem/715/C) | 2700 | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | numbers along paths modulo `M`, inverses |
| [Library Checker frequency_table_of_tree_distance · Frequency Table of Tree Distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) | tree | [03.18](../../03-math/18-fft-and-ntt/README.md) | depth histograms multiplied with FFT |

## 8. Exercises

1. Why does a centroid always exist, and why does the walk "into the heavy child" find it?
2. How many levels can the centroid tree of a path with 15 vertices have?
3. In the path `0 – 1 – 2 – 3 – 4`, count pairs at distance 2 with the centroid formula at the root centroid.
4. How would you count paths with length in `[a, b]` instead of exactly `k`?

<details>
<summary>Answers</summary>

1. Walking into a child with more than half the component strictly shrinks the part below; it stops at a vertex whose
   children are all `≤ n/2`, and the part above it is `< n/2` because we entered it from a parent whose subtree there
   was `> n/2`.
2. Four: 15 → 7 → 3 → 1 (`⌊log₂ 15⌋ + 1`).
3. Centroid 2: `whole = [1, 2, 2]` (distances 0, 1, 2), so `Σ whole[d]·whole[2 − d] = 1·2 + 2·2 + 2·1 = 8` ordered pairs.
   Pieces `{0, 1}` and `{3, 4}` each have `inner = [0, 1, 1]`, giving `1·1 = 1` ordered pair at `d = 1` per piece:
   subtract 2. That leaves 6 ordered pairs = 3 unordered: `(0, 2), (2, 4), (1, 3)`. Deeper centroids add nothing.
4. Keep prefix sums (or a Fenwick tree) of `whole_c` and `inner_p`; for each depth `d` add the count in
   `[a − d, b − d]`.

</details>

## References

- [USACO Guide · Centroid Decomposition](https://usaco.guide/plat/centroid)
- [Codeforces · Hybrid Tutorial #-2: Centroid Decomposition](https://codeforces.com/blog/entry/81661)
- [CSES · Fixed-Length Paths I](https://cses.fi/problemset/task/2080)
