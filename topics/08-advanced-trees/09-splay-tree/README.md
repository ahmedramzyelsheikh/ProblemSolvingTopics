# 08.09 · Splay tree

> A splay tree is a plain binary search tree that, after every access, rotates the accessed node to the root with
> "zig-zig" and "zig-zag" double rotations. No balance information is stored, yet any sequence of `m` operations costs
> `O(m log n)`: each operation is `O(log n)` **amortised**. Recently used keys stay near the root, and the same splay
> step is the engine of link-cut trees (08.10).

---

## 1. The idea

Nodes store key, children, parent and subtree size. `splay(x)` repeats until `x` is the root:

| Case | When | Do |
|---|---|---|
| zig | parent `p` is the root | rotate `x` |
| zig-zig | `x` and `p` are children on the same side | rotate `p`, then `x` |
| zig-zag | opposite sides | rotate `x` twice |

![rotations](images/rotations.svg)

Rotating `p` first in the zig-zig case is what makes the analysis work: it roughly halves the depth of every node on
the access path. Potential `Φ = Σ log₂ size(v)`; each splay costs `≤ 3 (log₂ n − log₂ size(x)) + 1` amortised.

**Operations.**

```
find(key): walk down; splay the last node reached (found or not)
insert(key): walk down, attach a leaf, splay it
erase(key): splay it; detach the two subtrees; splay the maximum of the left one; hang the right one under it
kth(k), count_less(key): walk with subtree sizes, then splay the last node
```

Always splay the deepest node you touched — otherwise a long walk is never paid for.

```mermaid
flowchart TD
    A["ordered set / sequence, no balance fields"] --> B["walk down like a BST"]
    B --> C["splay the last node touched"]
    C --> D{"p is root?"}
    D -- yes --> E["zig"]
    D -- "same side" --> F["zig-zig: rotate p, then x"]
    D -- "opposite" --> G["zig-zag: rotate x twice"]
    F --> H["amortised O(log n)"]
    G --> H
```

## 2. Complexity

| Operation | Time |
|---|---|
| find, insert, erase, kth, rank | `O(log n)` amortised |
| `m` operations | `O(m log n)` worst case in total |
| one operation | `O(n)` worst case (a long path before splaying) |
| memory | key, two children, parent, size per node |

## 3. When to use

| Signal | Use |
|---|---|
| ordered set with rank / select, no library tree available | splay tree |
| access patterns with locality (recent keys reused) | splay tree adapts |
| sequences with split / merge by position | splay by size (like an implicit treap) |
| link-cut trees | splay trees for the preferred paths |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| a library ordered set suffices | more code, slower constant | `std::set`, `TreeSet`, `SortedSet` |
| rank / select on a known value range | — | Fenwick of counts (07.06) |
| per-operation worst-case bounds needed (real time) | amortised only | red-black / AVL tree |
| persistence | splaying mutates on reads | persistent segment tree (07.08) or a persistent treap |

## 5. Pitfalls

- Not splaying after an unsuccessful search: the walk is then not amortised.
- Forgetting to update the root after splaying, or the grandparent's child pointer in `rotate`.
- Updating `size` of `x` before `p` in `rotate` (`p` is now below `x`).
- Recursion is never needed: splay bottom-up with parent pointers.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`splay_tree.hpp`](../../../cpp/include/advanced_trees/splay_tree.hpp) | [`splay_tree_test.cpp`](../../../cpp/tests/advanced_trees/splay_tree_test.cpp) |
| C# | [`SplayTree.cs`](../../../csharp/src/Algorithms/AdvancedTrees/SplayTree.cs) | [`SplayTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/SplayTreeTests.cs) |
| Java | [`SplayTree.java`](../../../java/src/main/java/algorithms/advancedtrees/SplayTree.java) | [`SplayTreeTest.java`](../../../java/src/test/java/algorithms/advancedtrees/SplayTreeTest.java) |

Implemented: `SplayTree` as an ordered set of 64-bit keys with `insert`, `erase`, `contains`, `count_less`, `kth` and
`lower_bound`, bottom-up splaying over a node pool. Tests compare random operations with the standard ordered set and
insert `10⁵` sorted keys (a worst case for a plain BST) to check the amortised bound in practice.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [Library Checker ordered_set · Ordered Set](https://judge.yosupo.jp/problem/ordered_set) | data_structure | insert, erase, kth, rank, neighbours |
| [CSES 1163 · Traffic Lights](https://cses.fi/problemset/task/1163) | Sorting and Searching | neighbours of a new key |
| [LeetCode 352 · Data Stream as Disjoint Intervals](https://leetcode.com/problems/data-stream-as-disjoint-intervals/) | Hard | lower bound and neighbours |
| [Codeforces 455D · Serega and Fun](https://codeforces.com/problemset/problem/455/D) | 2700 | splay by position: cyclic shifts and counts |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 220 · Contains Duplicate III](https://leetcode.com/problems/contains-duplicate-iii/) | Hard | [01.05](../../01-core-techniques/05-sliding-window/README.md) | lower bound inside a sliding window |

## 8. Exercises

1. Insert `1, 2, 3, 4, 5` into an empty splay tree. What does the tree look like, and what does `find(1)` do to it?
2. Why is "rotate `p` first" essential in the zig-zig case?
3. Where does the `O(n)` worst case of a single operation come from, and why is it harmless?
4. How do you implement `split(key)` (keys `< key` and `≥ key`)?

<details>
<summary>Answers</summary>

1. Each new key is the maximum and is splayed to the root, giving a left path `5 – 4 – 3 – 2 – 1`. `find(1)` walks the
   whole path and splays 1 with zig-zig steps, leaving `1` at the root and the rest roughly halved in depth.
2. Rotating `x` twice (as in a "move to root" heuristic) keeps the long path long; the sequence `p` then `x` folds it,
   which is what the potential argument needs.
3. A path can grow long after many inserts in order; walking it once costs `O(n)` but the splay that follows halves
   it, and the potential drop pays for the walk.
4. Find `lower_bound(key)` and splay it to the root; its left subtree is the `< key` part: detach it.

</details>

## References

- [Wikipedia · Splay tree](https://en.wikipedia.org/wiki/Splay_tree)
- [OI Wiki · Splay tree](https://oi-wiki.org/ds/splay/)
- [Sleator and Tarjan · Self-Adjusting Binary Search Trees (1985)](https://www.cs.cmu.edu/~sleator/papers/self-adjusting.pdf)
