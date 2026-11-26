# 04.01 · Tree representation and traversals

> A tree with `n` vertices has `n − 1` edges and no cycles. Almost every tree algorithm starts the same way: store the
> edges as adjacency lists, pick a root, and walk the tree once to get each vertex's parent, depth and subtree size.
> For binary trees the walk has three classic orders — pre, in and post — plus level order, and two of them are enough
> to rebuild the tree.

---

## 1. The idea

**Representation.** Read the `n − 1` edges into adjacency lists (`vector<vector<int>>`). Binary trees use two arrays
`left[v]`, `right[v]` (or node objects), with `−1` for a missing child. A parent array `parent[v]` is a third common
input format.

**Rooting.** Walk from the root; every neighbour except the parent is a child. Because a tree has no cycles,
"skip the parent" replaces a visited array. Doing it with an explicit stack avoids recursion depth problems on chains of
`2 · 10⁵` vertices, and processing the vertices in **reverse preorder** computes bottom-up values such as subtree sizes:
every child appears after its parent in preorder.

![rooting](images/rooting-with-a-stack.svg)

**Binary tree orders.**

| Order | Write the node … | Typical use |
|---|---|---|
| preorder | before its children | copy / serialise a tree, top-down values (depth, path sums) |
| inorder | between left and right | sorted order of a BST (04.02) |
| postorder | after its children | bottom-up values (heights, subtree sums), deleting a tree |
| level order | by depth, with a queue | widths, right-side view, shortest depth |

![orders](images/binary-tree-orders.svg)

**Rebuilding.** Preorder + inorder (or postorder + inorder) determine a tree with distinct labels: the first preorder
element is the root, and its position in the inorder splits the left and right subtrees. The implementation does this
iteratively with a stack in `O(n)`. Preorder + postorder do **not** determine it (a single child can be left or right).

```mermaid
flowchart TD
    A["edge list / parent array / left-right arrays"] --> B["adjacency lists"]
    B --> C["root at r: stack walk, skip the parent"]
    C --> D["preorder, parent, depth"]
    D --> E["reverse preorder: subtree sizes, bottom-up DP"]
    C --> F["queue instead of stack: level order"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| build adjacency lists | `O(n)` | `O(n)` |
| rooting, preorder, depths, subtree sizes | `O(n)` | `O(n)` |
| pre / in / post / level order of a binary tree | `O(n)` | `O(height)` stack, `O(width)` queue |
| rebuild from preorder + inorder | `O(n)` | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "a tree with `n` vertices and `n − 1` edges" | adjacency lists + one rooted walk |
| "for every vertex, how many vertices are below it" | subtree sizes in reverse preorder |
| "print the tree level by level", "right side view" | level order with a queue |
| a BST and "in sorted order" | inorder |
| "construct the tree from its traversals" | preorder + inorder split |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| the graph may contain cycles | "skip the parent" loops forever | visited array, general DFS/BFS (Phase 5) |
| queries about paths between two vertices | one walk is not enough | LCA and binary lifting (Phase 8) |
| values change and subtree queries repeat | recomputing is `O(n)` per query | Euler tour (04.04) + Fenwick / segment tree (Phase 7) |
| recursion on deep trees in C++/Java | stack overflow at depth ~`10⁵` | the explicit-stack versions here, or a bigger thread stack |

## 5. Pitfalls

- Recursion depth: a path of `2 · 10⁵` vertices crashes a recursive DFS with the default stack (especially Java and
  Windows).
- 1-based input labels: convert once when reading.
- Forgetting that a rooted tree's input may list edges in any direction (`u v` or `v u`).
- Level order: record the level when pushing, not when popping, or process the queue one level at a time.
- Rebuilding from traversals needs **distinct** labels.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`tree_traversal.hpp`](../../../cpp/include/trees/tree_traversal.hpp) | [`tree_traversal_test.cpp`](../../../cpp/tests/trees/tree_traversal_test.cpp) |
| C# | [`TreeTraversal.cs`](../../../csharp/src/Algorithms/Trees/TreeTraversal.cs) | [`TreeTraversalTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/TreeTraversalTests.cs) |
| Java | [`TreeTraversal.java`](../../../java/src/main/java/algorithms/trees/TreeTraversal.java) | [`TreeTraversalTest.java`](../../../java/src/test/java/algorithms/trees/TreeTraversalTest.java) |

Implemented: `adjacency_from_edges`, `root_tree` (parent, depth, subtree size, preorder; rejects cycles and
disconnected input), `level_order`, iterative `preorder` / `inorder` / `postorder` of a binary tree,
`build_from_preorder_inorder`. Tests compare depths and subtree sizes with all-pairs distances on 100 random trees, and
the three orders and the rebuild with a recursive walk on 200 random binary trees.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 144 · Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/) | Easy | iterative preorder |
| [LeetCode 94 · Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) | Easy | iterative inorder |
| [LeetCode 145 · Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/) | Easy | reversed modified preorder |
| [LeetCode 104 · Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/) | Easy | depth by a walk |
| [LeetCode 102 · Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) | Medium | queue, one level at a time |
| [LeetCode 199 · Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/) | Medium | last node of each level |
| [CSES 1674 · Subordinates](https://cses.fi/problemset/task/1674) | Tree Algorithms | subtree sizes from a parent array |
| [Codeforces 1676G · White-Black Balanced Subtrees](https://codeforces.com/problemset/problem/1676/G) | 1300 | bottom-up counts in reverse preorder |
| [Codeforces 580C · Kefa and Park](https://codeforces.com/problemset/problem/580/C) | 1500 | top-down state (consecutive cats) |
| [LeetCode 105 · Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | the root splits the inorder |
| [LeetCode 297 · Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) | Hard | preorder with null markers |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 437 · Path Sum III](https://leetcode.com/problems/path-sum-iii/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums along the root path + hash map |
| [LeetCode 987 · Vertical Order Traversal of a Binary Tree](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | record (column, row, value), sort |

## 8. Exercises

1. Preorder is `A B D E C` and inorder is `D B E A C`. What is the postorder?
2. Show two different binary trees with the same preorder and postorder.
3. Why does a recursive DFS crash on a path of `2 · 10⁵` vertices, and how do you avoid it?
4. A star has centre 0 and leaves `1 … n − 1`. Root it at leaf 1: what are the subtree sizes?

<details>
<summary>Answers</summary>

1. Root `A`; left subtree inorder `D B E` with root `B`, so `D E B` then `C`: **`D E B C A`**.
2. Root `A` with only child `B`: as a left child or as a right child, both give preorder `A B` and postorder `B A`.
3. Every recursive call uses a stack frame, and the default stack (1 MB on Windows, often 8 MB on Linux) runs out
   around depth `10⁵`. Use an explicit stack (as here), or run the solution in a thread with a larger stack.
4. `size[1] = n`, `size[0] = n − 1`, every other leaf `1`.

</details>

## References

- [cp-algorithms · Depth first search](https://cp-algorithms.com/graph/depth-first-search.html)
- [USACO Guide · Introduction to Tree Algorithms](https://usaco.guide/silver/intro-tree)
- [Wikipedia · Tree traversal](https://en.wikipedia.org/wiki/Tree_traversal)
