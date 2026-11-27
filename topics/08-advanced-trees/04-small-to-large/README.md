# 08.04 · Small-to-large merging (DSU on tree)

> To build the set of values in every subtree, merge children's sets into their parent — always inserting the
> **smaller** set into the larger one. An element moves only into a set at least twice the size it came from, so it
> moves `O(log n)` times: `O(n log n)` insertions in total. The **sack** variant keeps the heavy child's data and
> re-adds the light subtrees, answering subtree questions with one global count array.

---

## 1. The idea

**Merging containers.** Process vertices children-first. Each vertex owns a container (set, map, vector); merge into
the parent by swapping the containers if the child's is bigger, then inserting the smaller one.

```
for v in reverse preorder:
    insert colour[v] into S[v]; answer[v] = f(S[v])
    if |S[parent]| < |S[v]|: swap(S[parent], S[v])           O(1) for std containers
    insert every element of S[v] into S[parent]; clear S[v]
```

![merges](images/merges.svg)

**Sack ("DSU on tree").** For questions answered by one global array (counts per colour, best count):

```
solve(v, keep):
    solve(light children, keep = false)       each clears its effect
    solve(heavy child, keep = true)           its counts stay
    add v and every vertex of the light subtrees
    answer[v] = current state
    if not keep: remove the whole subtree of v
```

A vertex is re-added once per light edge above it — `O(log n)` times (08.05 explains why) — so the total work is
`O(n log n)` additions. Light subtrees are ranges of the preorder (04.04), so "every vertex of the subtree" is a loop.

```mermaid
flowchart TD
    A["a statistic for every subtree"] --> B{"needs a container per subtree?"}
    B -- "set / map / sorted values" --> C["merge smaller into larger, swap containers"]
    B -- "global counts suffice" --> D["sack: keep heavy, re-add light"]
    C --> E["O(n log n) insertions (× container cost)"]
    D --> F["O(n log n) additions, O(1) each"]
```

## 2. Complexity

| Variant | Time | Memory |
|---|---|---|
| sets / maps, smaller into larger | `O(n log² n)` (`log n` moves × `log n` per insert) | `O(n)` live elements |
| hash sets | `O(n log n)` expected | `O(n)` |
| sack with arrays | `O(n log n)` | `O(n + C)` |

## 3. When to use

| Signal | Use |
|---|---|
| distinct values, mode, "count of values with frequency ≥ k" per subtree | sack or merging |
| per-subtree maps keyed by depth ("vertices at depth d in the subtree of v") | merge maps by depth |
| merging components while keeping their sorted contents | smaller into larger |
| any "union of sets" process where each union keeps one side | the same argument |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the statistic is a sum / min / max over the subtree | merges are overkill | Euler tour ranges (04.04) |
| order statistics or range counts inside the subtree | sets cannot count ranges cheaply | segment tree merging (07.10) |
| queries on paths, not subtrees | subtrees do not cover paths | Mo on trees (08.02), HLD (08.05) |

## 5. Pitfalls

- Copying a container instead of swapping it: `O(size)` per vertex, `O(n²)` on a path.
- Reading `S[v]` after it was merged into the parent.
- In the sack, resetting the "best" statistic is only valid because the structure is empty after a full removal.
- Recursion depth: the sack recurses along heavy paths of length `n`; use an explicit stack.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`small_to_large.hpp`](../../../cpp/include/advanced_trees/small_to_large.hpp) | [`small_to_large_test.cpp`](../../../cpp/tests/advanced_trees/small_to_large_test.cpp) |
| C# | [`SmallToLarge.cs`](../../../csharp/src/Algorithms/AdvancedTrees/SmallToLarge.cs) | [`SmallToLargeTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/SmallToLargeTests.cs) |
| Java | [`SmallToLarge.java`](../../../java/src/main/java/algorithms/advancedtrees/SmallToLarge.java) | [`SmallToLargeTest.java`](../../../java/src/test/java/algorithms/advancedtrees/SmallToLargeTest.java) |

Implemented: `subtree_distinct_counts` (sets merged smaller into larger with swaps) and `subtree_mode_sums` (the sack
with an explicit stack: sum of all most frequent colours per subtree). Tests compare both with brute-force counting on
random and path-like trees.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1139 · Distinct Colors](https://cses.fi/problemset/task/1139) | Tree Algorithms | sets merged smaller into larger |
| [Codeforces 600E · Lomsat gelral](https://codeforces.com/problemset/problem/600/E) | 2300 | sack: sum of dominating colours |
| [LeetCode 2003 · Smallest Missing Genetic Value in Each Subtree](https://leetcode.com/problems/smallest-missing-genetic-value-in-each-subtree/) | Hard | merged sets + a moving mex |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 208E · Blood Cousins](https://codeforces.com/problemset/problem/208/E) | 2100 | [08.01](../01-lca-and-binary-lifting/README.md) | `p`-th ancestor, count per depth |
| [Codeforces 246E · Blood Cousins Return](https://codeforces.com/problemset/problem/246/E) | 2400 | [08.01](../01-lca-and-binary-lifting/README.md) | distinct names per depth, maps merged |
| [Codeforces 1709E · XOR Tree](https://codeforces.com/problemset/problem/1709/E) | 2400 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | sets of root-path XORs |
| [Codeforces 741D · Arpa’s letter-marked tree and Mehrdad’s Dokhtar-kosh paths](https://codeforces.com/problemset/problem/741/D) | 2900 | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | sack over parity masks and depths |

## 8. Exercises

1. Why does an element move at most `log₂ n` times?
2. In the diagram, why does the last merge (`1 → 0`) swap?
3. What goes wrong if the sack keeps a light child instead of the heavy one?
4. Each vertex holds a map "depth → count". How do you merge, and what does a query "vertices at depth `d` in the
   subtree of `v`" cost?

<details>
<summary>Answers</summary>

1. When it moves, the set it lands in is at least as large as the one it left, so its set at least doubles; a set
   cannot exceed `n` elements.
2. Vertex 1's set has 6 elements and vertex 0's has 2: inserting the 2 into the 6 is cheaper, so the containers are
   swapped and 0 takes over 1's set.
3. The kept child is never re-added, every other child is. Re-adding the heavy child costs up to `n` per vertex on a
   path-like tree: `O(n²)`.
4. Merge the smaller map into the larger one by keys (depths are absolute, so no shifting); a query is one lookup in
   `v`'s map after its children are merged, `O(log n)`.

</details>

## References

- [Codeforces · [Tutorial] Sack (dsu on tree)](https://codeforces.com/blog/entry/44351)
- [USACO Guide · Small-To-Large Merging](https://usaco.guide/plat/merging)
- [CSES · Distinct Colors](https://cses.fi/problemset/task/1139)
