# 01.01 · Sorting

> Sorting is rarely the whole problem, but it is the first step of a huge number of solutions: once data is sorted,
> equal values sit together, binary search works, two pointers work, greedy choices become obvious. This topic covers
> how each classic sort works, which guarantees it gives (time, memory, stability), counting inversions with merge sort,
> selecting the k-th element in linear time, and the traps of library sorts in contests.

---

## 1. The idea

A sort rearranges elements so that `a[0] ≤ a[1] ≤ … ≤ a[n−1]`. Two families exist:

- **Comparison sorts** only ask "is `x < y`?". Any comparison sort needs `Ω(n log n)` comparisons in the worst case:
  there are `n!` possible orders and each comparison at most halves them, so you need `log₂(n!) ≈ n log₂ n` answers.
- **Distribution sorts** (counting, radix, bucket) look at the **values** themselves (digits, small ranges) and can beat
  `n log n` when values are small integers.

Properties that matter when choosing:

| Property | Meaning | Why you care |
|---|---|---|
| time (worst / average) | operations as `n` grows | worst case matters on judges with anti-tests |
| extra memory | memory beyond the input | `O(n)` buffers can exceed the limit for `10⁷` elements |
| **stable** | equal keys keep their input order | sort by key B, then *stably* by key A → sorted by (A, B) |
| in-place | `O(1)` or `O(log n)` extra memory | large arrays |
| adaptive | faster on nearly sorted input | insertion sort is `O(n + inversions)` |

## 2. The algorithms

| Algorithm | Best | Average | Worst | Extra memory | Stable | Notes |
|---|---|---|---|---|---|---|
| bubble sort | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | yes | early exit when a pass makes no swap |
| selection sort | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | no | at most `n − 1` swaps — useful when writes are expensive |
| insertion sort | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | yes | `O(n + inversions)`; the fastest for `n ≤ ~20` |
| merge sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | yes | counts inversions for free |
| quick sort (random pivot, 3-way) | `O(n)` all equal | `O(n log n)` | `O(n²)` with negligible probability | `O(log n)` stack | no | the fastest comparison sort in practice |
| heap sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | no | guaranteed bound, poor cache behaviour |
| counting sort | `O(n + k)` | `O(n + k)` | `O(n + k)` | `O(k)` | yes (in its stable variant) | `k` = value range |
| radix sort (LSD, base 256) | `O(n · w/8)` | same | same | `O(n)` | yes | `w` = bits per key; 8 passes for 64-bit keys |
| quickselect | `O(n)` | `O(n)` | `O(n²)` unlikely | `O(1)` | — | k-th smallest without sorting everything |

### Insertion sort

Keep the prefix `a[0..i−1]` sorted. Take `key = a[i]`, shift every bigger element of the prefix one step right, and drop
`key` into the gap. Each shift fixes exactly one inversion, so the cost is `O(n + inversions)`.

![insertion sort trace](images/insertion-sort-trace.svg)

### Merge sort and counting inversions

Split the array in halves, sort each half recursively, then **merge** two sorted runs with two pointers in `O(n)`.
`T(n) = 2T(n/2) + O(n) = O(n log n)` on every input.

An **inversion** is a pair `i < j` with `a[i] > a[j]`. During the merge, when the right run's element `a[j]` is taken
before the remaining left elements `a[i..mid−1]`, all `mid − i` of them are greater than `a[j]`: that is `mid − i`
inversions found at once. Summing over all merges counts every inversion exactly once.

![merge sort levels](images/merge-sort-levels.svg)

### Quick sort with a three-way partition

Pick a **random** pivot, split the range into `< pivot`, `== pivot`, `> pivot` (Dijkstra's Dutch national flag), and
sort only the first and last parts. The three-way split matters: with a two-way split an array of equal values
degenerates to `O(n²)`; with three ways, it finishes in one pass.

![three-way partition](images/three-way-partition.svg)

The implementation uses an explicit stack and processes the smaller part first, so the stack depth stays `O(log n)` —
no recursion-depth crash on `10⁶` elements.

```mermaid
flowchart TD
    A["range [lo, hi)"] --> B{size ≤ 1?}
    B -- yes --> Z[done]
    B -- no --> C[random pivot]
    C --> D["partition: [lo,lt) < p, [lt,gt) = p, [gt,hi) > p"]
    D --> E["push the bigger part, then the smaller one"]
    E --> F["pop: the smaller part is processed first"]
    F --> A
```

### Quickselect

Same partition, but recurse into **one** side only — the side that contains index `k`. Expected work
`n + n/2 + n/4 + … = O(n)`. This is `std::nth_element`. Use it for medians and "k-th largest" when you do not need the
rest sorted.

### Heap sort

Build a max-heap in `O(n)` (sift down every internal node from the bottom), then repeatedly swap the root to the end
and sift down the new root. `O(n log n)` guaranteed, `O(1)` extra memory. Introsort (`std::sort`) falls back to heap
sort when quick sort recursion becomes too deep.

### Counting sort and radix sort

Counting sort: count how many times each value occurs, then write values back in order. `O(n + k)` where `k` is the
value range — perfect for "values ≤ 10⁶", useless for values up to `10¹⁸`.

Radix sort runs a **stable** counting sort per digit, least significant digit first. After processing digit `d`, the
array is sorted by the last `d` digits, because stability preserves the order established by the previous passes.

![radix sort passes](images/radix-sort-passes.svg)

To sort signed 64-bit integers, the implementation flips the sign bit (`x ^ (1 << 63)`), which maps
`[−2⁶³, 2⁶³)` onto `[0, 2⁶⁴)` while preserving order, and then sorts 8 bytes in 8 passes of base 256.

## 3. Sorting in practice: library sorts

| Language | Primitive arrays | Objects | Stable? | Custom order |
|---|---|---|---|---|
| C++ | `std::sort` (introsort) | same | no — use `std::stable_sort` | `sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.x < b.x; })` |
| C# | `Array.Sort` (introsort) | same | no — use LINQ `OrderBy` (stable) | `Array.Sort(a, (x, y) => x.CompareTo(y))`, `list.Sort(...)` |
| Java | `Arrays.sort(int[])` (dual-pivot quicksort) | `Arrays.sort(T[])` / `Collections.sort` (TimSort) | primitives: no; objects: yes | `Arrays.sort(a, Comparator.comparingInt(x -> x.key))` |

Sort by several keys with a tuple or a chained comparator: C++ `tie(a.x, b.y) < tie(b.x, a.y)` (x ascending, y
descending), C# `OrderBy(p => p.X).ThenByDescending(p => p.Y)`, Java
`Comparator.comparing(P::x).thenComparing(P::y, Comparator.reverseOrder())`.

A comparator must be a **strict weak ordering**: irreflexive (`cmp(a, a)` is false) and transitive. `<=` instead of `<`
in a C++ comparator is undefined behaviour and can crash `std::sort`.

## 4. When to use

| Signal | Use |
|---|---|
| "order does not matter", pairs, closest values, duplicates | sort first, then scan |
| need several queries "how many ≤ x" | sort + binary search (next topic) |
| count pairs `i < j` with `a[i] > a[j]` | merge sort inversion count |
| k-th smallest, median | quickselect / `nth_element` |
| values are small integers (`≤ 10⁶`) and `n` is large | counting sort |
| huge `n` (`10⁷`) of 32/64-bit integers, time-critical | radix sort |
| stable multi-key ordering | stable sort per key from the least important key |
| nearly sorted data, tiny arrays | insertion sort |

## 5. When not to (and what to do instead)

| Do not | Because | Instead |
|---|---|---|
| sort when you only need the min/max or the top-k | `O(n log n)` for an `O(n)` / `O(n log k)` job | one scan, a heap of size `k`, quickselect |
| sort the whole array once per query | `O(q · n log n)` | sort once, or keep an ordered structure (`set`, `TreeMap`, `SortedSet`) |
| use `Arrays.sort(int[])` on Codeforces with adversarial tests | dual-pivot quicksort has known `O(n²)` anti-tests | shuffle first, or sort `Integer[]` / `long[]` boxed with `Arrays.sort(Object[])`, or radix sort |
| use counting sort when values reach `10⁹` | `O(k)` memory | coordinate compression, comparison sort, radix sort |
| use bubble/selection sort in a solution | `O(n²)` without benefits | library sort |
| rely on the order of equal elements after `std::sort` / `Array.Sort` | they are not stable | `stable_sort`, `OrderBy`, or add the index as a tie-breaker |

## 6. Pitfalls

- Comparators that overflow: `return a - b;` in Java/C# with values near `±2³¹`. Use `Integer.compare(a, b)` /
  `a.CompareTo(b)`.
- Sorting a copy by mistake (C++ passes `vector` by value; C# LINQ returns a new sequence and leaves the array untouched).
- Forgetting that sorting destroys the original indices — sort pairs `(value, index)` if you need them later.
- `std::sort` with `<=` → undefined behaviour; C# `Array.Sort` with an inconsistent comparer throws
  `InvalidOperationException`.

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sorting.hpp`](../../../cpp/include/core_techniques/sorting.hpp) | [`sorting_test.cpp`](../../../cpp/tests/core_techniques/sorting_test.cpp) |
| C# | [`Sorting.cs`](../../../csharp/src/Algorithms/CoreTechniques/Sorting.cs) | [`SortingTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/SortingTests.cs) |
| Java | [`Sorting.java`](../../../java/src/main/java/algorithms/coretechniques/Sorting.java) | [`SortingTest.java`](../../../java/src/test/java/algorithms/coretechniques/SortingTest.java) |

Implemented: bubble, selection, insertion, merge (returns the inversion count), quick (random pivot, three-way, explicit
stack), quickselect, heap, counting (rejects ranges above 5 · 10⁷), radix (full signed 64-bit range). Tests compare all
eight sorts with the library sort on 300 random arrays, run the fast sorts on 2 · 10⁵ sorted and all-equal elements,
and check inversions and quickselect against brute force.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1621 · Distinct Numbers](https://cses.fi/problemset/task/1621) | Sorting and Searching | sort, count value changes |
| [Codeforces 456A · Laptops](https://codeforces.com/problemset/problem/456/A) | 1100 | sort by one key, check the other |
| [Codeforces 977C · Less or Equal](https://codeforces.com/problemset/problem/977/C) | 1200 | sort, look at the k-th element and its neighbour |
| [Codeforces 451B · Sort the Array](https://codeforces.com/problemset/problem/451/B) | 1300 | compare with the sorted copy |
| [CSES 1074 · Stick Lengths](https://cses.fi/problemset/task/1074) | Sorting and Searching | the median minimises the total distance |
| [LeetCode 912 · Sort an Array](https://leetcode.com/problems/sort-an-array/) | Medium | implement an `O(n log n)` sort yourself |
| [LeetCode 75 · Sort Colors](https://leetcode.com/problems/sort-colors/) | Medium | Dutch national flag partition |
| [LeetCode 215 · Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) | Medium | quickselect |
| [LeetCode 179 · Largest Number](https://leetcode.com/problems/largest-number/) | Medium | custom comparator `a + b > b + a` |
| [LeetCode 164 · Maximum Gap](https://leetcode.com/problems/maximum-gap/) | Medium | linear-time sort (radix / buckets) |
| [LeetCode 493 · Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) | Hard | counting during merge sort |

### Mix (with earlier topics)

First topic of the phase — mixes start with the next topic.

## 9. Exercises

1. Prove that insertion sort performs exactly `inversions` shifts.
2. Modify merge sort to count pairs `i < j` with `a[i] > 2·a[j]` (LeetCode 493).
3. Sort `n = 10⁶` strings of length ≤ 10 over `a–z` — which algorithm, and what is its complexity?
4. Why is counting sort with prefix sums stable, and why is the "write values back" version used here not a stable sort
   of records?
5. Give an input on which quick sort with "pivot = first element" makes `n(n−1)/2` comparisons.

<details>
<summary>Answers</summary>

1. Each shift swaps an adjacent inverted pair, which removes exactly one inversion and creates none; the loop stops when
   the key has no bigger left neighbour, so all inversions involving the key on the left are removed.
2. Before merging the two sorted halves, for each `i` in the left half advance a pointer `j` in the right half while
   `a[i] > 2·a[j]` and add `j − mid`; then merge normally. Still `O(n log n)`.
3. LSD radix sort by character from the last position (pad shorter strings) — `O(10 · (n + 26))`; or a comparison sort
   in `O(n log n · 10)`.
4. With prefix sums each record is written to the next free slot of its key, scanning the input from right to left (or
   left to right into start positions), so equal keys keep their order. Writing back "count[v] copies of v" only works for
   plain values; it would lose the satellite data of records.
5. An already sorted array: each partition removes only the pivot.

</details>

## References

- CLRS, chapters 2 (insertion sort, merge sort), 6 (heapsort), 7 (quicksort), 8 (sorting in linear time, lower bound),
  9 (medians and order statistics)
- [USACO Guide · Sorting](https://usaco.guide/bronze/intro-sorting)
- [cp-algorithms · Finding the k-th order statistic](https://cp-algorithms.com/sequences/k-th.html)
