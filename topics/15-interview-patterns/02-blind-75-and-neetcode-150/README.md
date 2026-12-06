# 15.02 · Blind 75 and NeetCode 150

> **Blind 75** is a list of 75 LeetCode problems, published in 2018, that covers the patterns asked most often in
> coding interviews. **NeetCode 150** keeps those problems and adds about as many again, regrouped into finer
> categories. Both are good *practice orders*, not syllabuses: each problem here is mapped to the topic of this
> repository that teaches its idea, so a problem you cannot solve sends you to a lesson, not to a solution.

---

## 1. The idea

Work through a list **by category**, not by problem number: solving five sliding-window problems in a row trains the
pattern, solving them scattered trains only the problems. For each problem:

1. Try it for 20–30 minutes.
2. If stuck, open the linked topic (not the editorial) and read the idea and the template.
3. Solve it, then re-solve it a few days later from a blank file.

![categories](images/categories.svg)

```mermaid
flowchart LR
    A["pick a category"] --> B["try a problem (≤ 30 min)"]
    B -- "solved" --> C["note the pattern and the key idea"]
    B -- "stuck" --> D["read the linked topic, not the solution"]
    D --> B
    C --> E["re-solve from scratch after a few days"]
```

## 2. Complexity

| List | Problems | Realistic time |
|---|---|---|
| Blind 75 | 75 (6 of them premium) | 4–8 weeks at 2–3 problems a day |
| NeetCode 150 | the 75 above plus about 75 more | 8–12 weeks |

The intended complexities are the ones in [15.01 §2](../01-leetcode-pattern-map/README.md#2-complexity): read the
constraints of each problem and aim for the complexity they allow, not the first solution that passes.

## 3. When to use

| Situation | Use |
|---|---|
| a few weeks before interviews | Blind 75 by category |
| more time, or after Blind 75 | NeetCode 150 additions below |
| a category keeps failing | the linked topic, then more problems from its practice section |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| memorising solutions | interviewers change the details | write down the pattern and the key idea, not the code |
| contest preparation | interview lists stop before the techniques contests need | the phase READMEs of this repository |
| only premium problems are left | the free lists cover the same patterns | the practice sections of the linked topics |

## 5. Pitfalls

- Counting solved problems instead of patterns learned: an unsolved problem you understood afterwards is worth more
  than three you looked up.
- Skipping the "Easy" problems — they are where the templates (dummy heads, BFS by levels, Kadane) are learned.
- Not re-solving: a problem solved once with hints is not yet a problem you can solve in an interview.
- Ignoring edge cases that interviewers test: empty input, one element, duplicates, negative numbers, overflow.

## 6. Implementation

There is no new code in this topic: every problem uses ideas implemented (with tests) in the linked topics. The design
problem of the list, LRU Cache, is implemented in [15.03](../03-lru-and-lfu-caches/README.md).

## 7. Practice problems

Premium problems are listed without a link; the free problem next to them in the same category trains the same idea.
Levels are LeetCode's.

### Blind 75

The original list groups Merge k Sorted Lists under both linked lists and heaps; it is listed once, under linked lists.

#### Array

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 1 · Two Sum](https://leetcode.com/problems/two-sum/) | Easy | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | store each value's index; look up the complement |
| [LeetCode 121 · Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Easy | [01.09](../../01-core-techniques/09-greedy/README.md) | keep the minimum price so far |
| [LeetCode 217 · Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | Easy | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | hash set |
| [LeetCode 238 · Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix products times suffix products |
| [LeetCode 53 · Maximum Subarray](https://leetcode.com/problems/maximum-subarray/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | Kadane: best sum ending at `i` |
| [LeetCode 152 · Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | keep both the max and the min ending at `i` |
| [LeetCode 153 · Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | compare the middle with the last element |
| [LeetCode 33 · Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | one half is always sorted |
| [LeetCode 15 · 3Sum](https://leetcode.com/problems/3sum/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md), [01.04](../../01-core-techniques/04-two-pointers/README.md) | sort, fix one value, two pointers; skip duplicates |
| [LeetCode 11 · Container With Most Water](https://leetcode.com/problems/container-with-most-water/) | Medium | [01.04](../../01-core-techniques/04-two-pointers/README.md) | move the shorter side inwards |

#### Binary

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 371 · Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) | Medium | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | XOR is the sum without carries, AND shifted is the carry |
| [LeetCode 191 · Number of 1 Bits](https://leetcode.com/problems/number-of-1-bits/) | Easy | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | `x & (x − 1)` clears the lowest set bit |
| [LeetCode 338 · Counting Bits](https://leetcode.com/problems/counting-bits/) | Easy | [01.10](../../01-core-techniques/10-bit-manipulation/README.md), [09.01](../../09-dynamic-programming/01-state-design/README.md) | `bits[i] = bits[i >> 1] + (i & 1)` |
| [LeetCode 268 · Missing Number](https://leetcode.com/problems/missing-number/) | Easy | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | XOR all indices and values |
| [LeetCode 190 · Reverse Bits](https://leetcode.com/problems/reverse-bits/) | Easy | [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | shift out of one end, into the other |

#### Dynamic programming

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 70 · Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) | Easy | [09.01](../../09-dynamic-programming/01-state-design/README.md) | Fibonacci recurrence |
| [LeetCode 322 · Coin Change](https://leetcode.com/problems/coin-change/) | Medium | [09.02](../../09-dynamic-programming/02-knapsack/README.md) | unbounded knapsack, minimum count |
| [LeetCode 300 · Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/) | Medium | [09.03](../../09-dynamic-programming/03-longest-increasing-subsequence/README.md) | tails array with binary search, `O(n log n)` |
| [LeetCode 1143 · Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) | Medium | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) | two-sequence table |
| [LeetCode 139 · Word Break](https://leetcode.com/problems/word-break/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md), [04.07](../../04-trees-dsu-tries/07-tries/README.md) | `dp[i]`: prefix of length `i` can be split |
| [LeetCode 377 · Combination Sum IV](https://leetcode.com/problems/combination-sum-iv/) | Medium | [09.02](../../09-dynamic-programming/02-knapsack/README.md) | ordered counts: the sum loop goes outside |
| [LeetCode 198 · House Robber](https://leetcode.com/problems/house-robber/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | take `i` or skip it |
| [LeetCode 213 · House Robber II](https://leetcode.com/problems/house-robber-ii/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | run twice: without the first, without the last |
| [LeetCode 91 · Decode Ways](https://leetcode.com/problems/decode-ways/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | one or two digits per step |
| [LeetCode 62 · Unique Paths](https://leetcode.com/problems/unique-paths/) | Medium | [09.05](../../09-dynamic-programming/05-grid-dp/README.md), [03.12](../../03-math/12-binomial-coefficients-and-lucas/README.md) | grid paths, or `C(m + n − 2, m − 1)` |
| [LeetCode 55 · Jump Game](https://leetcode.com/problems/jump-game/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | furthest reachable index |

#### Graph

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 133 · Clone Graph](https://leetcode.com/problems/clone-graph/) | Medium | [05.03](../../05-graph-traversal/03-depth-first-search-and-components/README.md) | DFS with an old → new map |
| [LeetCode 207 · Course Schedule](https://leetcode.com/problems/course-schedule/) | Medium | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | Kahn's algorithm: a cycle leaves vertices unprocessed |
| [LeetCode 417 · Pacific Atlantic Water Flow](https://leetcode.com/problems/pacific-atlantic-water-flow/) | Medium | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | search uphill from each ocean, intersect |
| [LeetCode 200 · Number of Islands](https://leetcode.com/problems/number-of-islands/) | Medium | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | flood fill |
| [LeetCode 128 · Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Medium | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | start counting only at `x` without `x − 1` |
| LeetCode 269 · Alien Dictionary (premium) | Hard | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | edges from the first difference of adjacent words |
| LeetCode 261 · Graph Valid Tree (premium) | Medium | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | exactly `n − 1` edges and no cycle |
| LeetCode 323 · Number of Connected Components in an Undirected Graph (premium) | Medium | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md), [05.03](../../05-graph-traversal/03-depth-first-search-and-components/README.md) | union-find or DFS |

#### Interval

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 57 · Insert Interval](https://leetcode.com/problems/insert-interval/) | Medium | [01.08](../../01-core-techniques/08-sweep-line/README.md) | copy before, merge overlapping, copy after |
| [LeetCode 56 · Merge Intervals](https://leetcode.com/problems/merge-intervals/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md), [01.08](../../01-core-techniques/08-sweep-line/README.md) | sort by start, extend the last interval |
| [LeetCode 435 · Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | keep the earliest end (activity selection) |
| LeetCode 252 · Meeting Rooms (premium) | Easy | [01.01](../../01-core-techniques/01-sorting/README.md) | sort, compare neighbours |
| LeetCode 253 · Meeting Rooms II (premium) | Medium | [01.08](../../01-core-techniques/08-sweep-line/README.md), [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | maximum overlap: sweep the events or a min-heap of ends |

#### Linked list

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 206 · Reverse Linked List](https://leetcode.com/problems/reverse-linked-list/) | Easy | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | three pointers |
| [LeetCode 141 · Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | Easy | [02.04](../../02-linear-data-structures/04-linked-lists/README.md), [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | Floyd's tortoise and hare |
| [LeetCode 21 · Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) | Easy | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | dummy head |
| [LeetCode 23 · Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | Hard | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | heap of list heads (also in the Blind 75 heap group) |
| [LeetCode 19 · Remove Nth Node From End of List](https://leetcode.com/problems/remove-nth-node-from-end-of-list/) | Medium | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | two pointers `n` apart |
| [LeetCode 143 · Reorder List](https://leetcode.com/problems/reorder-list/) | Medium | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | middle, reverse the second half, interleave |

#### Matrix

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 73 · Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/) | Medium | [02.01](../../02-linear-data-structures/01-dynamic-arrays/README.md) | first row and column as markers |
| [LeetCode 54 · Spiral Matrix](https://leetcode.com/problems/spiral-matrix/) | Medium | [02.01](../../02-linear-data-structures/01-dynamic-arrays/README.md) | shrink four boundaries |
| [LeetCode 48 · Rotate Image](https://leetcode.com/problems/rotate-image/) | Medium | [02.01](../../02-linear-data-structures/01-dynamic-arrays/README.md) | transpose, then reverse each row |
| [LeetCode 79 · Word Search](https://leetcode.com/problems/word-search/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md), [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | DFS with backtracking on the grid |

#### String

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 3 · Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | Medium | [01.05](../../01-core-techniques/05-sliding-window/README.md) | last-seen index per character |
| [LeetCode 424 · Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/) | Medium | [01.05](../../01-core-techniques/05-sliding-window/README.md) | window length − max count ≤ `k` |
| [LeetCode 76 · Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) | Hard | [01.05](../../01-core-techniques/05-sliding-window/README.md) | counts still missing; shrink while valid |
| [LeetCode 242 · Valid Anagram](https://leetcode.com/problems/valid-anagram/) | Easy | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | count letters |
| [LeetCode 49 · Group Anagrams](https://leetcode.com/problems/group-anagrams/) | Medium | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | key = sorted word or letter counts |
| [LeetCode 20 · Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) | Easy | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | stack of open brackets |
| [LeetCode 125 · Valid Palindrome](https://leetcode.com/problems/valid-palindrome/) | Easy | [01.04](../../01-core-techniques/04-two-pointers/README.md) | two pointers skipping non-alphanumerics |
| [LeetCode 5 · Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) | Medium | [10.04](../../10-strings/04-manacher/README.md) | expand around centres, or Manacher |
| [LeetCode 647 · Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) | Medium | [10.04](../../10-strings/04-manacher/README.md) | sum of the palindrome radii |
| LeetCode 271 · Encode and Decode Strings (premium) | Medium | — | length prefix before each string |

#### Tree

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 104 · Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/) | Easy | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | `1 + max(left, right)` |
| [LeetCode 100 · Same Tree](https://leetcode.com/problems/same-tree/) | Easy | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | simultaneous recursion |
| [LeetCode 226 · Invert Binary Tree](https://leetcode.com/problems/invert-binary-tree/) | Easy | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | swap children recursively |
| [LeetCode 124 · Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | Hard | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [09.11](../../09-dynamic-programming/11-tree-dp/README.md) | return the best downward path, update with both sides |
| [LeetCode 102 · Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) | Medium | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | BFS one level at a time |
| [LeetCode 297 · Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) | Hard | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | preorder with null markers |
| [LeetCode 572 · Subtree of Another Tree](https://leetcode.com/problems/subtree-of-another-tree/) | Easy | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [10.01](../../10-strings/01-string-hashing/README.md) | compare at every node, or hash subtrees |
| [LeetCode 105 · Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | root from preorder, split at its inorder index |
| [LeetCode 98 · Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) | Medium | [04.02](../../04-trees-dsu-tries/02-binary-search-trees/README.md) | pass the allowed range down |
| [LeetCode 230 · Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) | Medium | [04.02](../../04-trees-dsu-tries/02-binary-search-trees/README.md) | inorder traversal, stop at `k` |
| [LeetCode 235 · Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) | Medium | [04.02](../../04-trees-dsu-tries/02-binary-search-trees/README.md) | first node between the two keys |
| [LeetCode 208 · Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) | Medium | [04.07](../../04-trees-dsu-tries/07-tries/README.md) | child array per node |
| [LeetCode 211 · Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | Medium | [04.07](../../04-trees-dsu-tries/07-tries/README.md) | DFS over all children on `.` |
| [LeetCode 212 · Word Search II](https://leetcode.com/problems/word-search-ii/) | Hard | [04.07](../../04-trees-dsu-tries/07-tries/README.md), [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | trie of the words, DFS on the grid, prune finished words |

#### Heap

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 347 · Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | count, then a heap of size `k` (or bucket sort) |
| [LeetCode 295 · Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | Hard | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | two heaps of balanced sizes |

### NeetCode 150 additions

NeetCode 150 contains every problem above plus the following, grouped by NeetCode's categories.

#### Arrays and hashing

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 36 · Valid Sudoku](https://leetcode.com/problems/valid-sudoku/) | Medium | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | one set per row, column and box |

#### Two pointers

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 167 · Two Sum II - Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) | Medium | [01.04](../../01-core-techniques/04-two-pointers/README.md) | move the pointer that fixes the sum |
| [LeetCode 42 · Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/) | Hard | [01.04](../../01-core-techniques/04-two-pointers/README.md), [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | two pointers with running maxima, or a monotonic stack |

#### Sliding window

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 567 · Permutation in String](https://leetcode.com/problems/permutation-in-string/) | Medium | [01.05](../../01-core-techniques/05-sliding-window/README.md) | fixed-size window of letter counts |
| [LeetCode 239 · Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | [02.03](../../02-linear-data-structures/03-queues-and-deques/README.md) | monotonic deque |

#### Stack

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 155 · Min Stack](https://leetcode.com/problems/min-stack/) | Medium | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | store the minimum with each element |
| [LeetCode 150 · Evaluate Reverse Polish Notation](https://leetcode.com/problems/evaluate-reverse-polish-notation/) | Medium | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | operand stack |
| [LeetCode 22 · Generate Parentheses](https://leetcode.com/problems/generate-parentheses/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | open while possible, close while balanced |
| [LeetCode 739 · Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) | Medium | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | monotonic stack of waiting days |
| [LeetCode 853 · Car Fleet](https://leetcode.com/problems/car-fleet/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md), [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | sort by position, count increasing arrival times |
| [LeetCode 84 · Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/) | Hard | [02.02](../../02-linear-data-structures/02-stacks-and-monotonic-stack/README.md) | previous and next smaller bar |

#### Binary search

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 704 · Binary Search](https://leetcode.com/problems/binary-search/) | Easy | [01.02](../../01-core-techniques/02-binary-search/README.md) | the invariant template |
| [LeetCode 74 · Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | treat the matrix as one sorted array |
| [LeetCode 875 · Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the speed |
| [LeetCode 981 · Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md), [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | map to a sorted list, upper bound |
| [LeetCode 4 · Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | Hard | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the partition of the shorter array |

#### Linked list

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 138 · Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/) | Medium | [02.04](../../02-linear-data-structures/04-linked-lists/README.md), [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | old → new map, or interleave copies |
| [LeetCode 2 · Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) | Medium | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | digit by digit with a carry |
| [LeetCode 287 · Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | Medium | [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | Floyd's cycle on `i → a[i]` |
| [LeetCode 146 · LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | [15.03](../03-lru-and-lfu-caches/README.md) | hash map + doubly linked list |
| [LeetCode 25 · Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/) | Hard | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | reverse each full block, reconnect |

#### Trees

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 543 · Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/) | Easy | [04.03](../../04-trees-dsu-tries/03-tree-diameter-and-centre/README.md) | sum of the two deepest child heights |
| [LeetCode 110 · Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/) | Easy | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | return the height or a failure marker |
| [LeetCode 199 · Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/) | Medium | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md), [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | last node of each BFS level |
| [LeetCode 1448 · Count Good Nodes in Binary Tree](https://leetcode.com/problems/count-good-nodes-in-binary-tree/) | Medium | [04.01](../../04-trees-dsu-tries/01-tree-traversals/README.md) | pass the path maximum down |

#### Heap / priority queue

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 703 · Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/) | Easy | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | min-heap of size `k` |
| [LeetCode 1046 · Last Stone Weight](https://leetcode.com/problems/last-stone-weight/) | Easy | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | max-heap simulation |
| [LeetCode 973 · K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) | Medium | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | max-heap of size `k` by squared distance |
| [LeetCode 215 · Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) | Medium | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md), [14.05](../../14-advanced-techniques/05-randomised-algorithms/README.md) | heap of size `k`, or randomised quickselect |
| [LeetCode 621 · Task Scheduler](https://leetcode.com/problems/task-scheduler/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | frame formula from the most frequent task |
| [LeetCode 355 · Design Twitter](https://leetcode.com/problems/design-twitter/) | Medium | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | k-way merge of the followees' feeds |

#### Backtracking

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 78 · Subsets](https://leetcode.com/problems/subsets/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | take or skip each element |
| [LeetCode 39 · Combination Sum](https://leetcode.com/problems/combination-sum/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | reuse allowed: stay on the same index |
| [LeetCode 46 · Permutations](https://leetcode.com/problems/permutations/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | used flags or swaps |
| [LeetCode 90 · Subsets II](https://leetcode.com/problems/subsets-ii/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | sort, skip equal siblings |
| [LeetCode 40 · Combination Sum II](https://leetcode.com/problems/combination-sum-ii/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | sort, skip equal siblings, no reuse |
| [LeetCode 131 · Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md), [09.06](../../09-dynamic-programming/06-interval-dp/README.md) | cut at every palindromic prefix |
| [LeetCode 17 · Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) | Medium | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md) | one choice per digit |
| [LeetCode 51 · N-Queens](https://leetcode.com/problems/n-queens/) | Hard | [01.11](../../01-core-techniques/11-recursion-and-backtracking/README.md), [01.10](../../01-core-techniques/10-bit-manipulation/README.md) | columns and diagonals as sets or masks |

#### Graphs

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 695 · Max Area of Island](https://leetcode.com/problems/max-area-of-island/) | Medium | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | flood fill returning the size |
| [LeetCode 130 · Surrounded Regions](https://leetcode.com/problems/surrounded-regions/) | Medium | [05.04](../../05-graph-traversal/04-grid-graphs/README.md) | mark the cells reachable from the border |
| [LeetCode 994 · Rotting Oranges](https://leetcode.com/problems/rotting-oranges/) | Medium | [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | multi-source BFS |
| LeetCode 286 · Walls and Gates (premium) | Medium | [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | multi-source BFS from the gates |
| [LeetCode 210 · Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) | Medium | [05.06](../../05-graph-traversal/06-topological-sort/README.md) | Kahn's order |
| [LeetCode 684 · Redundant Connection](https://leetcode.com/problems/redundant-connection/) | Medium | [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | first edge joining an existing component |
| [LeetCode 127 · Word Ladder](https://leetcode.com/problems/word-ladder/) | Hard | [05.02](../../05-graph-traversal/02-breadth-first-search/README.md) | BFS over words, wildcard buckets as neighbours |

#### Advanced graphs

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 332 · Reconstruct Itinerary](https://leetcode.com/problems/reconstruct-itinerary/) | Hard | [06.10](../../06-graph-algorithms/10-euler-paths/README.md) | Hierholzer with lexicographic order |
| [LeetCode 1584 · Min Cost to Connect All Points](https://leetcode.com/problems/min-cost-to-connect-all-points/) | Medium | [06.05](../../06-graph-algorithms/05-minimum-spanning-trees/README.md) | Prim on the complete graph, `O(n²)` |
| [LeetCode 743 · Network Delay Time](https://leetcode.com/problems/network-delay-time/) | Medium | [06.01](../../06-graph-algorithms/01-dijkstra/README.md) | Dijkstra, answer is the maximum distance |
| [LeetCode 778 · Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/) | Hard | [06.01](../../06-graph-algorithms/01-dijkstra/README.md), [04.05](../../04-trees-dsu-tries/05-disjoint-set-union/README.md) | minimax path: Dijkstra on the maximum, or union-find by height |
| [LeetCode 787 · Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | Medium | [06.02](../../06-graph-algorithms/02-bellman-ford-and-negative-cycles/README.md) | `k + 1` Bellman–Ford rounds on a copy |

#### 1-D dynamic programming

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 746 · Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/) | Easy | [09.01](../../09-dynamic-programming/01-state-design/README.md) | cost to reach step `i` |
| [LeetCode 416 · Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) | Medium | [09.02](../../09-dynamic-programming/02-knapsack/README.md), [14.04](../../14-advanced-techniques/04-bitset-optimisation/README.md) | 0/1 subset sum (a bitset is a one-liner) |

#### 2-D dynamic programming

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 309 · Best Time to Buy and Sell Stock with Cooldown](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/) | Medium | [09.01](../../09-dynamic-programming/01-state-design/README.md) | three states: holding, sold, resting |
| [LeetCode 518 · Coin Change II](https://leetcode.com/problems/coin-change-ii/) | Medium | [09.02](../../09-dynamic-programming/02-knapsack/README.md) | unordered counts: the coin loop goes outside |
| [LeetCode 494 · Target Sum](https://leetcode.com/problems/target-sum/) | Medium | [09.02](../../09-dynamic-programming/02-knapsack/README.md) | reduce to counting subsets with sum `(S + target) / 2` |
| [LeetCode 97 · Interleaving String](https://leetcode.com/problems/interleaving-string/) | Medium | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) | `dp[i][j]`: prefixes of both strings used |
| [LeetCode 329 · Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) | Hard | [09.07](../../09-dynamic-programming/07-dag-dp/README.md) | memoised DFS on the implicit DAG |
| [LeetCode 115 · Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) | Hard | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) | count matchings of prefixes |
| [LeetCode 72 · Edit Distance](https://leetcode.com/problems/edit-distance/) | Medium | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) | insert, delete, replace |
| [LeetCode 312 · Burst Balloons](https://leetcode.com/problems/burst-balloons/) | Hard | [09.06](../../09-dynamic-programming/06-interval-dp/README.md) | choose the last balloon in each interval |
| [LeetCode 10 · Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) | Hard | [09.04](../../09-dynamic-programming/04-lcs-and-edit-distance/README.md) | `*` means zero copies or one more |

#### Greedy

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 45 · Jump Game II](https://leetcode.com/problems/jump-game-ii/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | BFS-like layers of reach |
| [LeetCode 134 · Gas Station](https://leetcode.com/problems/gas-station/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | restart after every negative prefix |
| [LeetCode 846 · Hand of Straights](https://leetcode.com/problems/hand-of-straights/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md), [07.06](../../07-range-queries/06-ordered-sets/README.md) | always start a group at the smallest card |
| [LeetCode 1899 · Merge Triplets to Form Target Triplet](https://leetcode.com/problems/merge-triplets-to-form-target-triplet/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | use only triplets that do not exceed the target |
| [LeetCode 763 · Partition Labels](https://leetcode.com/problems/partition-labels/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | extend to the last occurrence of every letter |
| [LeetCode 678 · Valid Parenthesis String](https://leetcode.com/problems/valid-parenthesis-string/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | keep the range of possible open counts |

#### Intervals

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 1851 · Minimum Interval to Include Each Query](https://leetcode.com/problems/minimum-interval-to-include-each-query/) | Hard | [14.01](../../14-advanced-techniques/01-offline-queries/README.md), [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | sort the queries, heap of active intervals by length |

#### Math and geometry

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 202 · Happy Number](https://leetcode.com/problems/happy-number/) | Easy | [06.11](../../06-graph-algorithms/11-functional-graphs/README.md) | cycle detection on the digit-square map |
| [LeetCode 66 · Plus One](https://leetcode.com/problems/plus-one/) | Easy | — | carry from the last digit |
| [LeetCode 50 · Pow(x, n)](https://leetcode.com/problems/powx-n/) | Medium | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md) | binary exponentiation; careful with `n = INT_MIN` |
| [LeetCode 43 · Multiply Strings](https://leetcode.com/problems/multiply-strings/) | Medium | — | schoolbook multiplication into an array of digits |
| [LeetCode 2013 · Detect Squares](https://leetcode.com/problems/detect-squares/) | Medium | [02.05](../../02-linear-data-structures/05-hashing-and-hash-tables/README.md) | count points; enumerate the diagonal corner |

#### Bit manipulation

| Problem | Level | Topics | Key idea |
|---|---|---|---|
| [LeetCode 7 · Reverse Integer](https://leetcode.com/problems/reverse-integer/) | Medium | [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md) | check overflow before each step |

## 8. Exercises

1. Which two Blind 75 problems are solved by the same "expand around the centre" idea?
2. Coin Change II and Combination Sum IV both count ways to reach a sum. Why does one put the coin loop outside and
   the other the sum loop outside?
3. Find the Duplicate Number is in the linked-list category, but the input is an array. Why?
4. Cheapest Flights Within K Stops: why does plain Dijkstra on cost give a wrong answer?

<details>
<summary>Answers</summary>

1. Longest Palindromic Substring (5) and Palindromic Substrings (647); Manacher (10.04) solves both in `O(n)`.
2. Coin outside counts **combinations** (each multiset once, coins in a fixed order); sum outside counts
   **sequences** (every order separately), which is what Combination Sum IV asks.
3. `i → a[i]` is a function on `0 … n`; a repeated value means two arrows enter one vertex, which is the entry of the
   cycle that Floyd's algorithm finds from 0 (06.11).
4. The cheapest route to a vertex may use too many stops, while a more expensive one with fewer stops is the one that
   can still be extended. The state must include the number of edges used — `k + 1` Bellman–Ford rounds do exactly
   that.

</details>

## References

- [Tech Interview Handbook · Grind 75](https://www.techinterviewhandbook.org/grind75/)
- [NeetCode · Practice](https://neetcode.io/practice)
