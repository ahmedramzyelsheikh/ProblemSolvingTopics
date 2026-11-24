# 01.08 · Sweep line

> Turn a static picture (intervals, rectangles, buildings) into a sequence of **events** sorted along one axis, then move
> an imaginary line across them while maintaining a small state — a counter, a multiset of heights, a segment tree.
> Problems that look two-dimensional become one pass over sorted events.

---

## 1. The idea

1. Convert every object into events at the coordinates where something **changes**: an interval `[s, e)` becomes
   "+1 at `s`" and "−1 at `e`".
2. Sort the events by coordinate. **Ties matter**: decide whether an end and a start at the same point overlap.
3. Process the events in order, updating the state; between two consecutive event coordinates the state is constant,
   so answers can be accumulated over whole gaps.

![overlap timeline](images/overlap-timeline.svg)

The implementation treats intervals as **half-open** `[start, end)`. Sorting the pairs `(time, delta)` puts `−1` before
`+1` at the same time, so `[1, 3)` and `[3, 5)` never overlap. For closed intervals `[s, e]`, put the end event at
`e + 1` (integers) or sort starts before ends.

## 2. Three classic sweeps

| Problem | Events | State | Answer |
|---|---|---|---|
| maximum number of overlapping intervals (meeting rooms, restaurant customers) | `+1` start, `−1` end | counter | max of the counter |
| total length covered by a union of intervals | same | counter | add `x − previous` while counter > 0 |
| merge overlapping intervals | sort by start | the last merged interval | extend it while `start ≤ last.end` |
| skyline of buildings | `+h` at left, `−h` at right | multiset of active heights | max height, emitted when it changes |
| area of union of rectangles (fast) | vertical edges sorted by x | segment tree over compressed y (phase 7) | covered y-length × gap width |
| closest pair of points (phase 12) | points sorted by x | ordered set by y within distance d | minimal distance |

### Skyline

Each building adds its height when the line reaches its left edge and removes it at its right edge. The outline height
at position `x` is the maximum active height, so keep the active heights in a multiset (`std::multiset`, a C#
`SortedSet` of `(height, id)`, a Java `TreeMap` of counts). Process **all** events with the same `x` before reading the
maximum, and output a point only when the maximum changes — this avoids duplicate points for adjacent buildings of the
same height.

![skyline](images/skyline.svg)

```mermaid
flowchart TD
    A[objects] --> B["events (x, type, data)"]
    B --> C["sort by x, decide tie order"]
    C --> D["for each group of events with the same x"]
    D --> E["apply every event of the group to the state"]
    E --> F["read the answer from the state<br/>(counter, max of multiset, segment tree root)"]
    F --> D
```

## 3. Complexity

| Problem | Time | Memory |
|---|---|---|
| max overlap, covered length | `O(n log n)` (sorting) | `O(n)` |
| merge intervals | `O(n log n)` | `O(n)` |
| skyline | `O(n log n)` | `O(n)` |
| union area with a segment tree | `O(n log n)` | `O(n)` |

## 4. When to use

| Signal | Example |
|---|---|
| intervals / time ranges and a question about **all** points in time | busiest moment, total busy time, free slots |
| "for each x, the max/min/count of objects covering x" | skyline, painting segments |
| a 2D problem where one axis can be processed in order | rectangles, segments, points with x-ordered constraints |
| offline queries that can be sorted along with the data | "how many intervals contain point q" for many q |

## 5. When not to (and what to do instead)

| Situation | Why not | Instead |
|---|---|---|
| queries arrive online and must be answered immediately | the sweep needs all events sorted in advance | interval tree, segment tree with lazy updates, ordered set |
| the state needs arbitrary range queries (not just a counter or a max) | a counter is not enough | sweep + segment tree / Fenwick tree (phase 7) |
| very few intervals and a tiny coordinate range | sorting is unnecessary | difference array over the coordinates |
| the order of events with equal coordinates is ambiguous in the statement | wrong tie-breaking gives off-by-one answers | read the statement carefully and test touching intervals explicitly |

## 6. Pitfalls

- Tie order: `[1, 3)` and `[3, 5)` — overlap or not? Decide, then encode it in the sort key.
- Closed vs half-open intervals in the statement (`arrives at a, leaves at b` usually means `[a, b)` for counting
  customers, but "available on days a…b" means `[a, b]`).
- Skyline with equal heights: removing a height from a `set` instead of a `multiset` removes all copies.
- Reading the state in the middle of a group of events with the same coordinate.
- Overflow of the covered length when coordinates reach `10⁹` and there are many intervals — use 64-bit sums.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sweep_line.hpp`](../../../cpp/include/core_techniques/sweep_line.hpp) | [`sweep_line_test.cpp`](../../../cpp/tests/core_techniques/sweep_line_test.cpp) |
| C# | [`SweepLine.cs`](../../../csharp/src/Algorithms/CoreTechniques/SweepLine.cs) | [`SweepLineTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/SweepLineTests.cs) |
| Java | [`SweepLine.java`](../../../java/src/main/java/algorithms/coretechniques/SweepLine.java) | [`SweepLineTest.java`](../../../java/src/test/java/algorithms/coretechniques/SweepLineTest.java) |

Implemented: `max_overlap`, `covered_length` (half-open intervals), `merge_intervals` (merges touching intervals too),
`skyline`. Tests compare with point-by-point simulation on hundreds of random cases, including touching intervals and
adjacent buildings of equal height.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1619 · Restaurant Customers](https://cses.fi/problemset/task/1619) | Sorting and Searching | maximum overlap |
| [LeetCode 1854 · Maximum Population Year](https://leetcode.com/problems/maximum-population-year/) | Easy | events over years |
| [LeetCode 56 · Merge Intervals](https://leetcode.com/problems/merge-intervals/) | Medium | merge |
| [LeetCode 57 · Insert Interval](https://leetcode.com/problems/insert-interval/) | Medium | merge with one new interval |
| [LeetCode 2406 · Divide Intervals Into Minimum Number of Groups](https://leetcode.com/problems/divide-intervals-into-minimum-number-of-groups/) | Medium | maximum overlap of closed intervals |
| [LeetCode 218 · The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/) | Hard | multiset sweep |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 986 · Interval List Intersections](https://leetcode.com/problems/interval-list-intersections/) | Medium | [01.04](../04-two-pointers/README.md) | two sorted interval lists |
| [LeetCode 1288 · Remove Covered Intervals](https://leetcode.com/problems/remove-covered-intervals/) | Medium | [01.01](../01-sorting/README.md) | sort by start, then by end descending |
| [LeetCode 2251 · Number of Flowers in Full Bloom](https://leetcode.com/problems/number-of-flowers-in-full-bloom/) | Hard | [01.01](../01-sorting/README.md), [01.02](../02-binary-search/README.md) | sorted starts and ends + binary search per person |

## 9. Exercises

1. For every `k` from 1 to `n`, count integer points covered by exactly `k` closed segments (Codeforces 1000C).
2. Find all free time slots common to a list of employees' busy intervals.
3. Output one point that is covered by the maximum number of half-open intervals.

<details>
<summary>Answers</summary>

1. Events `+1` at `l`, `−1` at `r + 1`; between consecutive event points the count is constant, so add
   `next − current` to `answer[count]`.
2. Merge all busy intervals; the gaps between consecutive merged intervals are the free slots.
3. Run the `max_overlap` sweep and remember the time of the event that produced the new maximum; that point lies
   inside every interval active right after the event.

</details>

## References

- [USACO Guide · Sweep Line (Platinum)](https://usaco.guide/plat/sweep-line)
- [cp-algorithms · Search for a pair of intersecting segments](https://cp-algorithms.com/geometry/intersecting_segments.html)
