# 02.03 · Queues and deques

> A queue serves elements in arrival order; a deque (double-ended queue) can push and pop at both ends. Both are `O(1)`
> per operation when built on a **ring buffer**. Queues drive BFS (phase 5), simulations and scheduling; deques power the
> sliding-window maximum (01.05) and 0-1 BFS. This topic builds both and shows two classic constructions: a queue from two
> stacks and a queue that reports its minimum.

---

## 1. The idea

| Structure | Insert | Remove | Library |
|---|---|---|---|
| queue (FIFO) | back | front | C++ `std::queue`, C# `Queue<T>`, Java `ArrayDeque` (`offer` / `poll`) |
| deque | front or back | front or back | C++ `std::deque`, C# — none built in, Java `ArrayDeque` |
| stack (LIFO) | top | top | see 02.02 |

### Ring buffer

Store elements in an array of capacity `C` and remember `head` and `size`. The element number `k` lives at
`(head + k) mod C`. Pushing at the back writes at `(head + size) mod C`; pushing at the front moves `head` one step back
modulo `C`. Nothing is ever shifted, so every operation is `O(1)`; when the buffer is full, copy into a buffer twice as
large (amortised `O(1)`, as in 02.01).

![ring buffer](images/ring-buffer.svg)

### A queue from two stacks

Push onto `in`. To pop, take from `out`; if `out` is empty, move **everything** from `in` to `out` first, which reverses
the order so the oldest element ends on top. Each element moves from `in` to `out` once, so `n` operations cost `O(n)`
in total: amortised `O(1)`.

![two stacks](images/two-stacks.svg)

### Minimum queue

Build the two stacks as **min stacks** (02.02): each entry stores the minimum of its stack below it. The minimum of the
queue is the smaller of the two stack minima. This gives `O(1)` amortised `push`, `pop` and `min` — an alternative to
the monotonic deque when elements leave in arbitrary-sized steps (e.g. two pointers with a "min of the window" check).

```mermaid
flowchart LR
    P["push x"] --> I["in.push(x, min(x, in.min))"]
    Q["pop"] --> E{"out empty?"}
    E -- yes --> M["move all of in → out<br/>(recompute minima)"]
    E -- no --> O["out.pop()"]
    M --> O
    MIN["min()"] --> R["min(in.min, out.min)"]
```

### Josephus

`n` people stand in a circle and every `k`-th is removed. A queue simulates it: rotate `k − 1` people from the front to
the back, then remove the front. `O(n · k)`; for large `k` the order needs an ordered set (phase 7), and the **last
survivor alone** has an `O(n)` recurrence `J(n) = (J(n − 1) + k) mod n`.

## 2. Complexity

| Operation | Ring buffer queue / deque | Two-stack queue |
|---|---|---|
| push back / front | `O(1)` amortised | `O(1)` |
| pop front / back | `O(1)` | `O(1)` amortised (front only) |
| random access `[i]` | `O(1)` | not supported |
| min of all elements | — | `O(1)` with min stacks |

## 3. When to use

| Signal | Use |
|---|---|
| process items in arrival order (simulations, tasks, BFS) | queue |
| need both ends: sliding windows, palindromes, 0-1 BFS | deque |
| a fixed-size buffer of recent items ("last N requests") | ring buffer |
| a queue must report its min / max and windows move unevenly | two min-stacks |
| a stack-only environment must behave like a queue (interviews, functional languages) | two stacks |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| always serve the smallest / most urgent element | a queue is FIFO, not by priority | heap / priority queue (02.06) |
| remove elements from the middle | `O(n)` | linked list (02.04) or an ordered set |
| min / max of a window that slides by exactly one | min queue works, but a deque is simpler | monotonic deque (01.05) |
| Josephus with `n, k` up to `2 · 10⁵` | `O(n · k)` simulation | ordered set / Fenwick tree to find the k-th remaining (phase 7) |
| need `O(1)` worst case (real-time systems) | two-stack queue has occasional `O(n)` transfers | ring buffer, or incremental transfer |

## 5. Pitfalls

- `head − 1` with unsigned indices: write `(head + C − 1) % C`.
- Distinguishing "full" from "empty" when only `head` and `tail` are stored — store `size` instead.
- Java `Queue.remove()` / `element()` throw on empty queues, `poll()` / `peek()` return `null` — and auto-unboxing that
  `null` into `int` throws `NullPointerException`.
- C# `Queue<T>` has no `PushFront`; use a `LinkedList<T>` or a custom deque.
- Using `std::deque` for huge numbers of tiny elements: it allocates blocks; a ring buffer over a `vector` is leaner.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`queue_deque.hpp`](../../../cpp/include/linear_ds/queue_deque.hpp) | [`queue_deque_test.cpp`](../../../cpp/tests/linear_ds/queue_deque_test.cpp) |
| C# | [`QueuesAndDeques.cs`](../../../csharp/src/Algorithms/LinearDataStructures/QueuesAndDeques.cs) | [`QueuesAndDequesTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/QueuesAndDequesTests.cs) |
| Java | [`QueuesAndDeques.java`](../../../java/src/main/java/algorithms/lineards/QueuesAndDeques.java) | [`QueuesAndDequesTest.java`](../../../java/src/test/java/algorithms/lineards/QueuesAndDequesTest.java) |

Implemented: `RingDeque` (growable ring buffer with push/pop at both ends and indexing), `QueueFromStacks` (with a
counter of transfers), `MinQueue`, `josephus_order`. Tests run 50 000 random deque operations against the library deque,
100 000 queue operations checking that transfers never exceed the number of pushes, and every Josephus order for
`n ≤ 20`, `k ≤ 7` against a list simulation.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 933 · Number of Recent Calls](https://leetcode.com/problems/number-of-recent-calls/) | Easy | drop old items from the front |
| [LeetCode 232 · Implement Queue using Stacks](https://leetcode.com/problems/implement-queue-using-stacks/) | Easy | two stacks |
| [LeetCode 225 · Implement Stack using Queues](https://leetcode.com/problems/implement-stack-using-queues/) | Easy | rotate after each push |
| [LeetCode 622 · Design Circular Queue](https://leetcode.com/problems/design-circular-queue/) | Medium | ring buffer |
| [LeetCode 641 · Design Circular Deque](https://leetcode.com/problems/design-circular-deque/) | Medium | ring buffer at both ends |
| [LeetCode 2073 · Time Needed to Buy Tickets](https://leetcode.com/problems/time-needed-to-buy-tickets/) | Easy | queue simulation, then a formula |
| [LeetCode 1823 · Find the Winner of the Circular Game](https://leetcode.com/problems/find-the-winner-of-the-circular-game/) | Medium | Josephus with a queue |
| [CSES 2162 · Josephus Problem I](https://cses.fi/problemset/task/2162) | Sorting and Searching | every second person, `n ≤ 2 · 10⁵` |
| [LeetCode 1670 · Design Front Middle Back Queue](https://leetcode.com/problems/design-front-middle-back-queue/) | Medium | two balanced deques |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 950 · Reveal Cards In Increasing Order](https://leetcode.com/problems/reveal-cards-in-increasing-order/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | simulate the reveal on a queue of indices |
| [LeetCode 649 · Dota2 Senate](https://leetcode.com/problems/dota2-senate/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | two queues, greedy ban of the next opponent |
| [LeetCode 1438 · Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) | Medium | [01.05](../../01-core-techniques/05-sliding-window/README.md) | redo it with two min/max queues |

## 8. Exercises

1. Implement a stack with a single queue so that `pop` is `O(1)`.
2. Prove that `n` mixed operations on a two-stack queue perform at most `2n` stack pushes in total.
3. Solve Josephus for the last survivor in `O(n)` and explain the recurrence.
4. A ring buffer stores `head` and `tail` but not `size`. How do you tell "full" from "empty"?

<details>
<summary>Answers</summary>

1. After pushing `x`, rotate the previous `size − 1` elements from the front to the back, so `x` is at the front; `push`
   is `O(n)`, `pop` is `O(1)`.
2. Every element is pushed onto `in` once and onto `out` at most once.
3. After the first removal the circle has `n − 1` people, renumbered starting just after the removed one, so
   `J(n) = (J(n − 1) + k) mod n` with `J(1) = 0`.
4. Keep one slot always empty (full when `(tail + 1) mod C == head`), or keep a separate flag / counter.

</details>

## References

- [cp-algorithms · Minimum queue](https://cp-algorithms.com/data_structures/stack_queue_modification.html)
- [cp-algorithms · Josephus problem](https://cp-algorithms.com/others/josephus_problem.html)
