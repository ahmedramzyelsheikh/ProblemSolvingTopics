# 15.01 · The LeetCode pattern map

> Most interview problems are one of about thirty patterns in disguise. Recognising the pattern is half of the solution:
> the **constraints** tell you which complexity you can afford, and the **wording** — "contiguous", "sorted", "k
> largest", "all combinations", "dependencies" — tells you which tool fits. This topic is the index from those signals
> to the topics of this repository, with one representative problem per pattern.

---

## 1. The idea

Read the problem twice: once for the **constraints** (what complexity is allowed), once for the **shape** (what kind of
object and question). Then match against the table below.

![signals](images/signals.svg)

| Pattern | Signals | Topic |
|---|---|---|
| hash map lookups | "find a pair / complement", "have I seen this?" | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) |
| two pointers | sorted array, pairs / triples with a target, palindromes | [01.04](../../01-core-techniques/04-two-pointers/README.md) |
| fast and slow pointers | cycle in a linked list or a function, middle element | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) |
| sliding window | longest / shortest **contiguous** subarray or substring with a property | [01.05](../../01-core-techniques/05-sliding-window/README.md) |
| prefix sums + hash map | subarray sums equal to `k`, divisible by `k` | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) |
| binary search (index) | sorted / rotated arrays, first or last position | [01.02](../../01-core-techniques/02-binary-search/README.md) |
| binary search (answer) | "minimum capacity / speed / largest minimum" with a monotone check | [01.02](../../01-core-techniques/02-binary-search/README.md) |
| monotonic stack | next greater / smaller element, histograms, spans | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) |
| monotonic deque | maximum of every window | [02.03](../../02-linear-data-structures/03-queues-and-deques/README.md) |
| heap (top-k, two heaps, k-way merge) | "k largest / closest", running median, merging sorted lists | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) |
| intervals | merge, insert, overlap, meeting rooms | [01.08](../../01-core-techniques/08-sweep-line/README.md) |
| linked-list manipulation | reverse, reorder, merge in place | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) |
| tree DFS / BFS | depth, paths, level order, views | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) |
| binary search trees | validate, k-th smallest, LCA in a BST | [04.02](../../04-trees-dsu-tries/02-binary-search-trees/README.md) |
| grid traversal | islands, flood fill, regions | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) |
| BFS shortest steps | fewest moves, rotting / spreading, word ladders | [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) |
| topological sort | prerequisites, build orders, alien alphabets | [05.06](../../05-graph-traversal/06-topological-sort/README.md) |
| union-find | dynamic connectivity, redundant edges, accounts merge | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) |
| weighted shortest paths | delays, cheapest flights, effort | [06.01](../../06-graph-algorithms/01-dijkstra/README.md) |
| backtracking | all subsets / permutations / combinations, N-queens, word search | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) |
| trie | prefixes, word search in a board, autocomplete | [04.07](../../04-trees-dsu-tries/07-tries/README.md) |
| 1D DP | climbing stairs, house robber, decode ways | [09.01](../../09-dynamic-programming/01-state-design/README.md) |
| knapsack DP | coin change, partition equal subset sum, target sum | [09.02](../../09-dynamic-programming/02-knapsack/README.md) |
| two-sequence DP | LCS, edit distance, interleaving strings | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) |
| grid / path DP | unique paths, minimum path sum | [09.05](../../09-dynamic-programming/05-grid-dp/README.md) |
| interval DP | burst balloons, palindrome partitioning | [09.06](../../09-dynamic-programming/06-interval-dp/README.md) |
| greedy | jump game, gas station, task scheduling | [01.09](../../01-core-techniques/09-greedy/README.md) |
| bit manipulation | single number, counting bits, subsets as masks | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) |
| design | LRU / LFU caches, iterators, time-based stores | [15.03](../03-lru-and-lfu-caches/README.md) |

```mermaid
flowchart TD
    A["read constraints"] --> B["target complexity (n ≤ 20 → 2ⁿ, n ≤ 10⁵ → n log n, …)"]
    B --> C["read the shape: array / string / tree / graph / grid / design"]
    C --> D{"keyword?"}
    D -- "contiguous" --> E["sliding window / prefix sums"]
    D -- "sorted" --> F["two pointers / binary search"]
    D -- "k largest" --> G["heap"]
    D -- "all ways / combinations" --> H["backtracking / DP"]
    D -- "dependencies" --> I["topological sort"]
    D -- "min / max over choices" --> J["DP or greedy"]
```

## 2. Complexity

| `n` up to | Affordable | Typical patterns |
|---|---|---|
| 10–20 | `O(2ⁿ)`, `O(n!)` small | backtracking, bitmask DP |
| 500 | `O(n³)` | interval DP |
| 5 000 | `O(n²)` | two-sequence DP |
| `10⁵` – `2 · 10⁵` | `O(n log n)` | sorting, heaps, binary search |
| `10⁶` and more | `O(n)` | two pointers, sliding window, hashing, monotonic stack |

## 3. When to use

Use this map when you have read a problem and do not yet see the approach: go through the signals column, then open the
linked topic for the details and the template.

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| matching patterns by keyword alone | statements are often disguised | check the constraints and a small example first |
| the first pattern does not give the required complexity | forcing it wastes time | step back to the brute force and ask what work it repeats |

## 5. Pitfalls

- Jumping to code after recognising a pattern without checking the edge cases (empty input, duplicates, negatives).
- Treating "subsequence" as "subarray" (contiguous) or the other way round.
- Choosing DP when a greedy argument exists (or the reverse) without a proof or a counterexample.
- Ignoring the constraints: the same question with `n ≤ 20` and `n ≤ 10⁵` has different intended solutions.

## 6. Implementation

This topic is an index; the implementations live in the linked topics. Every representative problem below is solved by
code that is already in the repository (C++, C# and Java, with tests).

## 7. Practice problems

One representative problem per pattern, in the order of the table above.

| Problem | Level | Pattern |
|---|---|---|
| [LeetCode 1 · Two Sum](https://leetcode.com/problems/two-sum/) | Easy | hash map lookups |
| [LeetCode 15 · 3Sum](https://leetcode.com/problems/3sum/) | Medium | two pointers |
| [LeetCode 141 · Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | Easy | fast and slow pointers |
| [LeetCode 3 · Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | Medium | sliding window |
| [LeetCode 560 · Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) | Medium | prefix sums + hash map |
| [LeetCode 33 · Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | Medium | binary search (index) |
| [LeetCode 875 · Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) | Medium | binary search (answer) |
| [LeetCode 739 · Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) | Medium | monotonic stack |
| [LeetCode 239 · Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | monotonic deque |
| [LeetCode 347 · Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | heap (top-k) |
| [LeetCode 295 · Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | Hard | two heaps |
| [LeetCode 23 · Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | Hard | k-way merge |
| [LeetCode 56 · Merge Intervals](https://leetcode.com/problems/merge-intervals/) | Medium | intervals |
| [LeetCode 206 · Reverse Linked List](https://leetcode.com/problems/reverse-linked-list/) | Easy | linked-list manipulation |
| [LeetCode 102 · Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) | Medium | tree BFS |
| [LeetCode 124 · Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | Hard | tree DFS |
| [LeetCode 98 · Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) | Medium | binary search trees |
| [LeetCode 200 · Number of Islands](https://leetcode.com/problems/number-of-islands/) | Medium | grid traversal |
| [LeetCode 994 · Rotting Oranges](https://leetcode.com/problems/rotting-oranges/) | Medium | BFS shortest steps |
| [LeetCode 207 · Course Schedule](https://leetcode.com/problems/course-schedule/) | Medium | topological sort |
| [LeetCode 684 · Redundant Connection](https://leetcode.com/problems/redundant-connection/) | Medium | union-find |
| [LeetCode 743 · Network Delay Time](https://leetcode.com/problems/network-delay-time/) | Medium | weighted shortest paths |
| [LeetCode 78 · Subsets](https://leetcode.com/problems/subsets/) | Medium | backtracking |
| [LeetCode 208 · Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | Medium | trie |
| [LeetCode 198 · House Robber](https://leetcode.com/problems/house-robber/) | Medium | 1D DP |
| [LeetCode 322 · Coin Change](https://leetcode.com/problems/coin-change/) | Medium | knapsack DP |
| [LeetCode 1143 · Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) | Medium | two-sequence DP |
| [LeetCode 62 · Unique Paths](https://leetcode.com/problems/unique-paths/) | Medium | grid / path DP |
| [LeetCode 312 · Burst Balloons](https://leetcode.com/problems/burst-balloons/) | Hard | interval DP |
| [LeetCode 55 · Jump Game](https://leetcode.com/problems/jump-game/) | Medium | greedy |
| [LeetCode 136 · Single Number](https://leetcode.com/problems/single-number/) | Easy | bit manipulation |
| [LeetCode 146 · LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | design |

## 8. Exercises

1. "Given `n ≤ 10⁵` positive integers, find the length of the shortest subarray with sum at least `S`." Which pattern?
2. "Given `n ≤ 15` tasks and their dependencies, count the valid orders." Which pattern?
3. "Return the `k` points closest to the origin, `n ≤ 10⁴`." Two patterns fit — which ones and which is simpler?
4. Which word in a statement most often separates "sliding window" from "dynamic programming"?

<details>
<summary>Answers</summary>

1. Sliding window: positive numbers make the window sum monotone, `O(n)`.
2. Bitmask DP over the set of finished tasks (`n ≤ 15` → `2ⁿ` states); topological sort alone only checks existence.
3. A max-heap of size `k` (`O(n log k)`) or quickselect (`O(n)` expected); the heap is simpler to get right.
4. "Contiguous" (subarray / substring) points to windows; "subsequence" (any subset in order) points to DP.

</details>

## References

- [Tech Interview Handbook · Algorithms study cheatsheet](https://www.techinterviewhandbook.org/algorithms/study-cheatsheet/)
- [USACO Guide · Time Complexity](https://usaco.guide/bronze/time-comp)
