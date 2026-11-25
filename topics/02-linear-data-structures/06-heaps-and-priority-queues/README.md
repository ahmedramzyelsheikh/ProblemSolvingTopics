# 02.06 · Heaps and priority queues

> A priority queue always hands you the smallest (or largest) element: insert and extract-min in `O(log n)`, peek in
> `O(1)`. The binary heap implements it as a complete tree packed into an array. Heaps power top-k queries, merging
> sorted streams, running medians, Dijkstra (phase 6), event simulations, and greedy algorithms that repeatedly take
> the best remaining option.

---

## 1. The idea

A binary **min-heap** is a complete binary tree where every parent is `≤` its children. Being complete, it fits in an
array with no pointers: the children of index `i` are `2i + 1` and `2i + 2`, the parent is `(i − 1) / 2`. The minimum is
always at index 0.

![heap layout](images/heap-layout.svg)

| Operation | How | Cost |
|---|---|---|
| `top` | read `a[0]` | `O(1)` |
| `push` | append, then **sift up** while smaller than the parent | `O(log n)` |
| `pop` | move the last element to the root, then **sift down** to the smaller child while larger | `O(log n)` |
| `heapify` (build from `n` values) | sift down every internal node from the bottom up | `O(n)` |

![sift up](images/sift-up.svg)

### Why heapify is `O(n)`, not `O(n log n)`

Half of the nodes are leaves and need no work, a quarter sift down at most one level, an eighth at most two levels…
The total is `Σ (n / 2^(h+1)) · h = O(n)`. This is why building a heap from a known array beats pushing elements one by
one.

### Library heaps

| Language | Type | Top is | Notes |
|---|---|---|---|
| C++ | `std::priority_queue<T>` | the **largest** | min-heap: `priority_queue<T, vector<T>, greater<T>>` |
| C# | `PriorityQueue<TElement, TPriority>` | the **smallest** priority | no decrease-key, no iteration in order |
| Java | `PriorityQueue<T>` | the **smallest** | max-heap: `new PriorityQueue<>(Comparator.reverseOrder())` |

None of them supports "decrease key" or deleting an arbitrary element. The standard workaround is **lazy deletion**:
push the new version, and when popping, skip entries that are outdated (Dijkstra does exactly this).

## 2. Heap patterns

| Pattern | Heap holds | Cost |
|---|---|---|
| **top k largest** | a **min**-heap of size `k`; replace the top when a bigger element arrives | `O(n log k)` |
| **merge k sorted lists** | the current head of each list | `O(N log k)` |
| **running median** | a max-heap of the lower half, a min-heap of the upper half, sizes differing by ≤ 1 | `O(log n)` per insert, `O(1)` per median |
| **always combine the two smallest** (Huffman, rope merging) | all current sizes | `O(n log n)` |
| **schedule by deadline / end time** | the active jobs ordered by priority | `O(n log n)` |
| **k-th smallest pair / sum** | the frontier of candidates | `O(k log k)` |

```mermaid
flowchart LR
    X["new value x"] --> A{"x ≤ top of lower<br/>(max-heap)?"}
    A -- yes --> L["push into lower"]
    A -- no --> U["push into upper (min-heap)"]
    L --> R["rebalance: |lower| − |upper| ∈ {0, 1}"]
    U --> R
    R --> M["median = top of lower<br/>(or the mean of both tops)"]
```

**Minimum merge cost.** Merging piles of sizes `a` and `b` costs `a + b`; merging everything into one pile is cheapest
when you always merge the two smallest piles — the same exchange argument (01.09) that proves Huffman coding optimal.

## 3. When to use

| Signal | Use |
|---|---|
| repeatedly take the min / max while new elements keep arriving | heap |
| "k largest / smallest / closest / most frequent" | heap of size `k` |
| merge several sorted sources | heap of heads |
| median of a stream | two heaps |
| greedy: always process the cheapest / earliest available option | heap |
| simulation of events in time order | heap keyed by time |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| only one min / max query over a static array | heap building is unnecessary | one linear scan |
| the k-th element once | `O(n log k)` | quickselect `O(n)` (01.01) |
| delete arbitrary elements, find predecessors, iterate in order | heaps only expose the top | ordered set / multiset (`std::multiset`, `SortedSet`, `TreeMap`) |
| min / max of a sliding window that moves by one | heap needs lazy deletion | monotonic deque (01.05) |
| decrease-key is essential and lazy deletion would blow up memory | duplicates pile up | indexed heap or an ordered set |

## 5. Pitfalls

- C++ `priority_queue` is a **max**-heap by default; Java and C# are min-heaps. Mixing them up flips every answer.
- Comparators that overflow (`a − b` in Java/C#) — use `Integer.compare` / `CompareTo`.
- Modifying an element after inserting it: the heap order breaks silently.
- Running median with an off-by-one balance rule, so the median comes from the wrong heap.
- `O(n)` `contains` / `remove(Object)` on Java's `PriorityQueue` inside a loop.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`heap.hpp`](../../../cpp/include/linear_ds/heap.hpp) | [`heap_test.cpp`](../../../cpp/tests/linear_ds/heap_test.cpp) |
| C# | [`Heaps.cs`](../../../csharp/src/Algorithms/LinearDataStructures/Heaps.cs) | [`HeapsTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/HeapsTests.cs) |
| Java | [`Heaps.java`](../../../java/src/main/java/algorithms/lineards/Heaps.java) | [`HeapsTest.java`](../../../java/src/test/java/algorithms/lineards/HeapsTest.java) |

Implemented: a generic `BinaryHeap` with a comparator and an `O(n)` heapify constructor, `k_largest`, `merge_k_sorted`,
`RunningMedian` (two heaps), `min_merge_cost`. Tests compare 50 000 operations with the library priority queue, check the
heap property after heapify on 100 random arrays, verify the median after each of 2000 insertions, and compare the merge
cost with exhaustive search.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1046 · Last Stone Weight](https://leetcode.com/problems/last-stone-weight/) | Easy | max-heap simulation |
| [LeetCode 703 · Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/) | Easy | min-heap of size k |
| [LeetCode 973 · K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) | Medium | max-heap of size k |
| [LeetCode 347 · Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Medium | counts + heap |
| [LeetCode 378 · Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/) | Medium | frontier of row heads |
| [LeetCode 373 · Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/) | Medium | expand the frontier lazily |
| [LeetCode 295 · Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | Hard | two heaps |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 23 · Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) | Hard | [02.04](../04-linked-lists/README.md) | heap of list heads |
| [LeetCode 1834 · Single-Threaded CPU](https://leetcode.com/problems/single-threaded-cpu/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | sort by arrival, heap of available tasks |
| [CSES 1164 · Room Allocation](https://cses.fi/problemset/task/1164) | Sorting and Searching | [01.01](../../01-core-techniques/01-sorting/README.md), [01.08](../../01-core-techniques/08-sweep-line/README.md) | heap of rooms by end time |
| [LeetCode 621 · Task Scheduler](https://leetcode.com/problems/task-scheduler/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | greedy on the most frequent task |
| [LeetCode 767 · Reorganize String](https://leetcode.com/problems/reorganize-string/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | always place the most frequent letter |
| [LeetCode 1642 · Furthest Building You Can Reach](https://leetcode.com/problems/furthest-building-you-can-reach/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | ladders on the biggest climbs |
| [LeetCode 502 · IPO](https://leetcode.com/problems/ipo/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md), [01.09](../../01-core-techniques/09-greedy/README.md) | unlock projects by capital, take the best profit |
| [LeetCode 630 · Course Schedule III](https://leetcode.com/problems/course-schedule-iii/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md), [01.09](../../01-core-techniques/09-greedy/README.md) | drop the longest course when late |
| [Codeforces 1526C2 · Potions (Hard Version)](https://codeforces.com/problemset/problem/1526/C2) | 1600 | [01.09](../../01-core-techniques/09-greedy/README.md) | undo the worst potion when health drops below 0 |
| [CSES 1076 · Sliding Window Median](https://cses.fi/problemset/task/1076) | Sliding Window Problems | [01.05](../../01-core-techniques/05-sliding-window/README.md) | two heaps with lazy deletion |

## 8. Exercises

1. Prove the `O(n)` bound of heapify by summing the heights.
2. Find the k-th smallest element of `n` sorted lists without merging them all.
3. Maintain the **maximum** of a set with insertions and deletions of arbitrary values using two heaps (lazy deletion).
4. Why does "merge the two smallest piles" minimise the total cost?

<details>
<summary>Answers</summary>

1. At most `⌈n / 2^(h+1)⌉` nodes have height `h`, each costing `O(h)`; `Σ h / 2^h` converges (to 2), so the total is `O(n)`.
2. Push the head of every list; pop `k` times, pushing the successor of each popped element: `O(k log n)`.
3. Keep a max-heap of values and a min-heap (or max-heap) of "deleted" values; before reading the top, pop both while
   their tops are equal.
4. The total cost is `Σ size · depth` in the merge tree, so the two smallest piles should be deepest; exchanging any
   deeper pile with a smaller one never increases the cost (the Huffman argument).

</details>

## References

- CLRS, chapter 6 (heaps, heapsort, priority queues)
- [USACO Guide · Priority Queues](https://usaco.guide/bronze/intro-ds#priority-queues)
