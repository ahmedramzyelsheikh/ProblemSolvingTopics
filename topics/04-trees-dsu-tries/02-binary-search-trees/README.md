# 04.02 · Binary search trees

> A binary search tree keeps every key of the left subtree smaller than the node and every key of the right subtree
> larger. Search, insert, delete and "smallest key ≥ x" all walk one root-to-leaf path, so they cost `O(height)`. The
> inorder walk lists the keys sorted. The catch: a plain BST can degenerate into a list, which is why libraries use
> balanced trees.

---

## 1. The idea

**Invariant:** for every node `v`, all keys in `left(v)` are `< key(v)` and all keys in `right(v)` are `> key(v)` (for
distinct keys). Consequences:

- **search / insert:** compare and go left or right until the key or an empty slot is found;
- **lower bound:** while walking, remember the last node whose key is `≥ x`;
- **inorder = sorted order**, so the `k`-th smallest is the `k`-th node of the inorder walk;
- **delete:** a leaf or a node with one child is unlinked directly; a node with **two** children takes the key of its
  in-order successor (the leftmost node of its right subtree), and that successor — which has no left child — is
  unlinked instead.

![delete](images/bst-delete.svg)

```mermaid
flowchart TD
    A["delete key"] --> B["walk down, remember the parent"]
    B --> C{"children of the node"}
    C -- "0 or 1" --> D["link the parent to the only child (or nothing)"]
    C -- "2" --> E["find the successor: right once, then left to the end"]
    E --> F["copy the successor's key into the node"]
    F --> G["unlink the successor (it has at most a right child)"]
```

**Height decides everything.** Random insertions give expected height `~2.99 ln n`; sorted insertions give height `n`.
Self-balancing trees (AVL, red–black, treaps, splay trees) keep `O(log n)`; in contests you use the library ordered set
(`std::set`, `SortedSet`, `TreeSet`) or a treap (Phase 8) instead of writing one.

**Validating a BST.** Checking only `left < node < right` for each node is wrong — a key deep in the left subtree can
still exceed an ancestor. Check that the inorder walk is strictly increasing, or pass `(low, high)` bounds down.

## 2. Complexity

| Operation | Plain BST | Balanced BST |
|---|---|---|
| search, insert, delete, lower bound | `O(height)`, worst `O(n)` | `O(log n)` |
| inorder walk | `O(n)` | `O(n)` |
| build from a sorted array (middle as root) | `O(n)`, height `⌈log₂(n+1)⌉` | — |

## 3. When to use

| Signal | Use |
|---|---|
| a problem gives a BST (LeetCode style) | the invariant: prune whole subtrees, inorder = sorted |
| need to understand ordered sets / maps | this topic is how they work inside |
| "k-th smallest in a BST", "closest value", "range sum of a BST" | walk with pruning |
| "convert sorted data to a balanced tree" | middle element as root, recursively |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| adversarial or sorted insertions | height `n`, `O(n²)` total | `std::set` / `TreeSet` / `SortedSet`, or a treap (Phase 8) |
| only membership is needed | ordering wasted | hash set (02.05) |
| order statistics on a dynamic set | plain BST lacks subtree sizes | order-statistics tree / Fenwick on compressed values (Phase 7) |
| static sorted data | a tree is overhead | sorted array + binary search (01.02) |

## 5. Pitfalls

- Duplicates: decide a rule (reject, count, or always go right) and apply it everywhere.
- Validation with `int` bounds fails for `INT_MIN` / `INT_MAX` keys — use `long` bounds or the inorder check.
- In deletion, forgetting to update the **parent's** pointer (or the root when the root is removed).
- Recursion on a degenerate tree overflows the stack; the implementation is iterative.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`binary_search_tree.hpp`](../../../cpp/include/trees/binary_search_tree.hpp) | [`binary_search_tree_test.cpp`](../../../cpp/tests/trees/binary_search_tree_test.cpp) |
| C# | [`BinarySearchTree.cs`](../../../csharp/src/Algorithms/Trees/BinarySearchTree.cs) | [`BinarySearchTreeTests.cs`](../../../csharp/tests/Algorithms.Tests/Trees/BinarySearchTreeTests.cs) |
| Java | [`BinarySearchTree.java`](../../../java/src/main/java/algorithms/trees/BinarySearchTree.java) | [`BinarySearchTreeTest.java`](../../../java/src/test/java/algorithms/trees/BinarySearchTreeTest.java) |

Implemented: an iterative `BinarySearchTree` over a node pool (`insert`, `contains`, `erase`, `lower_bound`,
`sorted_keys`, `height`, `size`) and `is_valid_bst`. Tests run 20 000 random operations against the library ordered set
and show the height of 1000 sorted insertions is 1000.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 700 · Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/) | Easy | one path |
| [LeetCode 701 · Insert into a Binary Search Tree](https://leetcode.com/problems/insert-into-a-binary-search-tree/) | Medium | find the empty slot |
| [LeetCode 108 · Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/) | Easy | middle as root |
| [LeetCode 530 · Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/) | Easy | adjacent keys in inorder |
| [LeetCode 98 · Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) | Medium | bounds or strictly increasing inorder |
| [LeetCode 230 · Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) | Medium | stop the inorder walk at `k` |
| [LeetCode 235 · Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) | Medium | split point of the two keys |
| [LeetCode 450 · Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/) | Medium | the successor case |
| [LeetCode 99 · Recover Binary Search Tree](https://leetcode.com/problems/recover-binary-search-tree/) | Medium | two inversions in the inorder |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 173 · Binary Search Tree Iterator](https://leetcode.com/problems/binary-search-tree-iterator/) | Medium | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | inorder with a stack, amortised `O(1)` |
| [LeetCode 653 · Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/) | Easy | [01.04](../../01-core-techniques/04-two-pointers/README.md) | two pointers over the inorder sequence |

## 8. Exercises

1. Insert `5, 3, 8, 1, 4, 7, 9, 2` into an empty BST. What is its height (in nodes)?
2. Delete `5` from that tree. Which key becomes the root, and what changes below it?
3. What happens when you insert `1, 2, …, n` in order, and what do you use instead in a contest?
4. Give a tree where every node satisfies `left < node < right` but which is not a BST.

<details>
<summary>Answers</summary>

1. `5` → `3, 8` → `1, 4, 7, 9` → `2` (right child of `1`): height **4**.
2. The successor of `5` is `7` (right once, then left): `7` becomes the root and `8` loses its left child.
3. Every key goes right, the tree is a path of height `n`, and every operation is `O(n)` (`O(n²)` in total). Use the
   library ordered set or a balanced tree.
4. Root `10`, left child `5`, and `5`'s right child `12`: each local check passes, but `12 > 10` lies in the left
   subtree of `10`.

</details>

## References

- [Wikipedia · Binary search tree](https://en.wikipedia.org/wiki/Binary_search_tree)
- [USACO Guide · More Operations on Sorted Sets](https://usaco.guide/silver/intro-sorted-sets)
- CLRS, chapter 12 (Binary Search Trees)
