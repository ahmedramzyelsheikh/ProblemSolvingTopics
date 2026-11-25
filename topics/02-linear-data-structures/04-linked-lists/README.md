# 02.04 · Linked lists and Floyd's cycle detection

> A linked list trades `O(1)` random access for `O(1)` insertion and removal at a known position. In contests it is
> rare, but in interviews it is everywhere: reversing, merging, finding the middle, detecting cycles. The two-pointer
> tricks behind those questions — fast/slow pointers and Floyd's tortoise and hare — also solve problems on arrays and
> functional graphs that contain no list at all.

---

## 1. The idea

| Kind | Node | Strength |
|---|---|---|
| singly linked | `value, next` | minimal memory; insert after a known node in `O(1)` |
| doubly linked | `value, prev, next` | remove a known node in `O(1)`; walk both ways |
| with a **sentinel** | a dummy node before the first and after the last | no special cases for empty lists or the ends |

Library types: C++ `std::list` (doubly) and `std::forward_list`; C# `LinkedList<T>` (doubly); Java `LinkedList` (doubly).
They are rarely the fastest choice — every node is a separate allocation, which ruins cache locality. Use them when you
hold **handles** to nodes and need `O(1)` removal (LRU caches, adjacency structures that change).

## 2. Core operations

**Reverse in place** with three pointers: save `next = cur.next`, flip `cur.next = prev`, advance `prev = cur`,
`cur = next`.

![reverse](images/reverse.svg)

**Dummy head.** Many list algorithms (merge, remove the n-th from the end, partition) become shorter when they start from
a dummy node whose `next` is the real head: the first node is no longer a special case.

**Fast / slow pointers.** Move `slow` one step and `fast` two steps:

- when `fast` reaches the end, `slow` is at the **middle**;
- to remove the n-th node from the end, move `fast` `n` steps first, then both until `fast` is last;
- if the list has a cycle, `fast` eventually catches `slow` inside it.

## 3. Floyd's cycle detection

Let the tail before the cycle have length `μ` and the cycle length `λ`. When `slow` and `fast` meet, `slow` has walked
`d` steps and `fast` `2d`, so `d` is a multiple of `λ`. Restart one pointer at the head and move both one step at a
time: after `μ` steps the restarted pointer enters the cycle, and the other one, being `d ≡ 0 (mod λ)` steps ahead, is at
the same node. The meeting point of phase 2 is the **start of the cycle**. `O(μ + λ)` time, `O(1)` memory.

![floyd](images/floyd.svg)

```mermaid
flowchart TD
    A["slow = fast = head"] --> B["slow += 1, fast += 2"]
    B --> C{"fast reached null?"}
    C -- yes --> D["no cycle"]
    C -- no --> E{"slow == fast?"}
    E -- no --> B
    E -- yes --> F["p = head; move p and slow by 1"]
    F --> G{"p == slow?"}
    G -- no --> F
    G -- yes --> H["p is the start of the cycle"]
```

**Without a list.** Any function `f` on a finite set defines a **functional graph** where every value points to `f(x)`;
iterating from any start must eventually cycle. Floyd finds the cycle with `O(1)` memory: the duplicate in an array of
`n + 1` values from `1 … n` (treat `i → a[i]`), "happy numbers", cycles of pseudo-random generators (Pollard's rho in
phase 3 uses exactly this).

## 4. Complexity

| Operation | Singly | Doubly | Dynamic array |
|---|---|---|---|
| access the k-th element | `O(k)` | `O(k)` | `O(1)` |
| insert / remove at a known node | `O(1)` after the previous node | `O(1)` | `O(n)` |
| insert at the front | `O(1)` | `O(1)` | `O(n)` |
| reverse | `O(n)`, `O(1)` memory | `O(n)` | `O(n)` |
| middle, cycle detection | `O(n)`, `O(1)` memory | same | — |

## 5. When to use

| Signal | Use |
|---|---|
| the input **is** a linked list (interviews) | dummy head, fast/slow pointers, in-place reversal |
| `O(1)` removal of an element you hold a handle to | doubly linked list (LRU cache, O(1) "delete this order") |
| splice whole sequences in `O(1)` | linked lists (`std::list::splice`) |
| detect a cycle or a repeated state with `O(1)` memory | Floyd |
| iterating a function `x → f(x)` until it repeats | Floyd on the functional graph |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| random access by index | `O(n)` walk | dynamic array (02.01) |
| iteration speed on large data | pointer chasing, cache misses | arrays |
| need the k-th element after many inserts / deletes | `O(n)` | balanced tree / implicit treap (phase 8) |
| cycle detection when memory is not a concern and you also need all visited nodes | Floyd is harder to extend | a hash set of visited nodes |
| sorting a linked list fast | quick sort needs random access | merge sort on the list (`O(n log n)`, `O(1)` extra memory bottom-up) |

## 7. Pitfalls

- Losing the rest of the list by overwriting `next` before saving it.
- Off-by-one in "n-th from the end": move `fast` exactly `n` steps from the dummy, then advance both while
  `fast.next != null`.
- Cycles created by mistake (forgetting to set the new tail's `next` to `null` after splitting) → infinite loops.
- In C++, deleting nodes you still reference; in this repo a `NodePool` owns every node so tests never leak.
- `fast.next.next` without checking `fast.next` first.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`linked_list.hpp`](../../../cpp/include/linear_ds/linked_list.hpp) | [`linked_list_test.cpp`](../../../cpp/tests/linear_ds/linked_list_test.cpp) |
| C# | [`LinkedLists.cs`](../../../csharp/src/Algorithms/LinearDataStructures/LinkedLists.cs) | [`LinkedListsTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/LinkedListsTests.cs) |
| Java | [`LinkedLists.java`](../../../java/src/main/java/algorithms/lineards/LinkedLists.java) | [`LinkedListsTest.java`](../../../java/src/test/java/algorithms/lineards/LinkedListsTest.java) |

Implemented: `reverse`, `middle`, `merge_sorted`, `remove_nth_from_end`, `cycle_start` / `has_cycle` (Floyd),
`find_duplicate` (Floyd on indices), and a `DoublyLinkedList` with a sentinel (`push_front`, `push_back`, `erase`,
`move_to_front`). Tests build every list of length ≤ 12 with every possible cycle entry and check that Floyd returns
exactly that node.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 206 · Reverse Linked List](https://leetcode.com/problems/reverse-linked-list/) | Easy | three pointers |
| [LeetCode 21 · Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) | Easy | dummy head |
| [LeetCode 876 · Middle of the Linked List](https://leetcode.com/problems/middle-of-the-linked-list/) | Easy | fast / slow |
| [LeetCode 141 · Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | Easy | Floyd, phase 1 |
| [LeetCode 142 · Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/) | Medium | Floyd, phase 2 |
| [LeetCode 19 · Remove Nth Node From End of List](https://leetcode.com/problems/remove-nth-node-from-end-of-list/) | Medium | gap of n between pointers |
| [LeetCode 160 · Intersection of Two Linked Lists](https://leetcode.com/problems/intersection-of-two-linked-lists/) | Easy | switch heads after the end |
| [LeetCode 234 · Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/) | Easy | middle + reverse the second half |
| [LeetCode 2 · Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) | Medium | carry while walking two lists |
| [LeetCode 92 · Reverse Linked List II](https://leetcode.com/problems/reverse-linked-list-ii/) | Medium | reverse a sublist |
| [LeetCode 143 · Reorder List](https://leetcode.com/problems/reorder-list/) | Medium | middle + reverse + interleave |
| [LeetCode 202 · Happy Number](https://leetcode.com/problems/happy-number/) | Easy | Floyd on a function |
| [LeetCode 287 · Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | Medium | Floyd on indices |
| [LeetCode 138 · Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/) | Medium | hash map, or interleaved copies |
| [LeetCode 146 · LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | doubly linked list + hash map |
| [LeetCode 25 · Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/) | Hard | reverse blocks, reconnect |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 148 · Sort List](https://leetcode.com/problems/sort-list/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | merge sort on a list |
| [LeetCode 1019 · Next Greater Node In Linked List](https://leetcode.com/problems/next-greater-node-in-linked-list/) | Medium | [02.02](../02-stacks-and-monotonic-stack/README.md) | monotonic stack over list values |
| [LeetCode 61 · Rotate List](https://leetcode.com/problems/rotate-list/) | Medium | [02.01](../01-dynamic-arrays/README.md) | rotation by `k mod n`, close the ring and cut |

## 10. Exercises

1. Prove that if `fast` moves 2 steps and `slow` 1 step, they meet within `μ + λ` iterations.
2. Find the length of the cycle once Floyd detects it.
3. Merge sort a singly linked list with `O(1)` extra memory (bottom-up).
4. Design an LRU cache with `get` and `put` in `O(1)`.

<details>
<summary>Answers</summary>

1. After `μ` steps `slow` enters the cycle; from then on the gap between `fast` and `slow` (measured along the cycle)
   decreases by 1 per step, so they meet after at most `λ` more steps.
2. From the meeting point, move one pointer until it returns: the number of steps is `λ`.
3. Merge runs of length 1, 2, 4, … by walking the list and splicing: each pass is `O(n)`, `log n` passes.
4. Hash map from key to a node of a doubly linked list ordered by recency: `get` moves the node to the front, `put`
   inserts at the front and removes the last node when over capacity (`move_to_front` and `erase` in this repo).

</details>

## References

- [cp-algorithms · Floyd's cycle-finding algorithm](https://cp-algorithms.com/others/tortoise_and_hare.html)
- Donald Knuth, *The Art of Computer Programming*, Vol. 2, §3.1 exercise 6 (cycle detection)
