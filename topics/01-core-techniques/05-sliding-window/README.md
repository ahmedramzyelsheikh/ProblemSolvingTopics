# 01.05 · Sliding window and monotonic deque

> A sliding window is two pointers specialised for **contiguous** subarrays and substrings: keep a window
> `[left, right]` plus a small summary of it (a sum, character counts, a deque of candidates) and update the summary in
> `O(1)` amortised per step. With a monotonic deque the summary can even be the **maximum or minimum** of the window.

---

## 1. The idea

Every window problem fits one of two templates.

**Fixed size `k`** — slide by one: add `a[right]`, remove `a[right − k]`, read the answer.

**Variable size** — expand `right` every step; shrink `left` while the window breaks the rule (or while it still satisfies
it, for "shortest" questions):

| Question | Shrink while | Answer taken |
|---|---|---|
| **longest** window satisfying P | window violates P | after shrinking: `right − left + 1` |
| **shortest** window satisfying P | window satisfies P | inside the shrink loop, before removing `a[left]` |
| **count** windows satisfying P (P closed under shrinking) | window violates P | add `right − left + 1` (every window ending at `right` and starting in `[left, right]`) |

This works when P is **monotone**: if a window satisfies "at most k distinct", every sub-window does too. Without that
property, use another technique.

![longest unique substring](images/longest-unique-substring.svg)

## 2. Monotonic deque: window maximum in `O(1)` amortised

To know the maximum of each window of size `k`, keep a deque of **indices** whose values are strictly decreasing:

1. Before pushing `i`, pop from the back every index whose value is `≤ a[i]` — they are older **and** not bigger, so
   they can never be the maximum of any future window.
2. Push `i` at the back.
3. Pop from the front if that index left the window (`front ≤ i − k`).
4. The front is the maximum.

Each index is pushed once and popped at most once, so the whole pass is `O(n)`.

![window max deque](images/window-max-deque.svg)

```mermaid
flowchart LR
    A["new index i"] --> B{"a[back] ≤ a[i]?"}
    B -- yes --> C["pop back<br/>(dominated forever)"]
    C --> B
    B -- no --> D["push i"]
    D --> E{"front ≤ i − k?"}
    E -- yes --> F["pop front<br/>(left the window)"]
    E -- no --> G["answer = a[front]"]
    F --> G
```

Two deques (one decreasing, one increasing) give max and min at the same time — e.g. the longest subarray where
`max − min ≤ limit` ([LeetCode 1438](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)).
The same deque speeds up DP transitions `dp[i] = max(dp[j]) + c` over a sliding range of `j` (phase 9).

## 3. "Exactly k" = "at most k" − "at most k − 1"

"Exactly k distinct values" is not monotone (shrinking can drop below k), but "at most k" is. Count windows with at most
`k` and subtract those with at most `k − 1` ([LeetCode 992](https://leetcode.com/problems/subarrays-with-k-different-integers/)).
The same trick works for "exactly k odd numbers", "sum exactly S with non-negative values", and so on.

## 4. Complexity

| Operation | Cost |
|---|---|
| fixed window sum / count | `O(n)` total |
| variable window with counts in an array / hash map | `O(n)` total, `O(alphabet)` memory |
| window max / min with a monotonic deque | `O(n)` total, `O(k)` memory |
| window max with a multiset / heap instead | `O(n log k)` |
| window median | two heaps or an order-statistics tree, `O(n log k)` |

## 5. When to use

| Signal | Template |
|---|---|
| "subarray / substring of length k" | fixed window |
| "longest / shortest subarray such that …" with a property closed under shrinking | variable window |
| "number of subarrays with at most …" | variable window, add `right − left + 1` |
| "exactly k …" | at most k − at most (k − 1) |
| "maximum / minimum of every window" | monotonic deque |
| constraint `max − min ≤ d` on a subarray | two monotonic deques |
| anagram / permutation of a pattern inside a string | fixed window + character counts |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| negative numbers and a sum condition | the sum is not monotone in the window | prefix sums + hash map, or prefix sums + monotonic deque for "shortest with sum ≥ K" ([LeetCode 862](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/)) |
| subsequences (not contiguous) | windows do not apply | DP, greedy |
| arbitrary range queries `[l, r]` given in advance | windows move only forward | prefix sums, sparse table, segment tree (phase 7), Mo's algorithm |
| window median or k-th element | a deque cannot answer order statistics | two heaps, ordered multiset |
| the property is not monotone ("sum is a perfect square") | shrinking can make it valid again | check all windows, or a different decomposition |

## 7. Pitfalls

- Storing **values** instead of **indices** in the deque — you cannot tell when they leave the window.
- Using `<` instead of `≤` when popping from the back: correct, but keeps duplicates; mixing conventions between the max
  and min deques causes subtle bugs. Be consistent.
- Updating the answer before shrinking in a "longest" question → windows that violate the rule are counted.
- For "shortest", forgetting the "no window exists" case (return `0` or `−1` as the problem asks).
- `char` indexing with signed `char` in C++ (`s[i]` can be negative for non-ASCII) — cast to `unsigned char`.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`sliding_window.hpp`](../../../cpp/include/core_techniques/sliding_window.hpp) | [`sliding_window_test.cpp`](../../../cpp/tests/core_techniques/sliding_window_test.cpp) |
| C# | [`SlidingWindow.cs`](../../../csharp/src/Algorithms/CoreTechniques/SlidingWindow.cs) | [`SlidingWindowTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/SlidingWindowTests.cs) |
| Java | [`SlidingWindow.java`](../../../java/src/main/java/algorithms/coretechniques/SlidingWindow.java) | [`SlidingWindowTest.java`](../../../java/src/test/java/algorithms/coretechniques/SlidingWindowTest.java) |

Implemented: `sliding_window_max`, `sliding_window_min`, `longest_unique_substring`,
`shortest_subarray_with_sum_at_least` (positive values), `longest_subarray_with_range_at_most` (two deques),
`count_subarrays_with_at_most_k_distinct`, `count_subarrays_with_exactly_k_distinct`. All checked against brute force on
random inputs.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 643 · Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/) | Easy | fixed window |
| [Codeforces 1690D · Black and White Stripe](https://codeforces.com/problemset/problem/1690/D) | 1000 | fixed window count |
| [LeetCode 3 · Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | Medium | longest window, last position |
| [CSES 1141 · Playlist](https://cses.fi/problemset/task/1141) | Sorting and Searching | longest window without repeats |
| [LeetCode 209 · Minimum Size Subarray Sum](https://leetcode.com/problems/minimum-size-subarray-sum/) | Medium | shortest window |
| [LeetCode 1004 · Max Consecutive Ones III](https://leetcode.com/problems/max-consecutive-ones-iii/) | Medium | longest window with at most k zeros |
| [LeetCode 424 · Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/) | Medium | window with the most frequent letter |
| [LeetCode 438 · Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/) | Medium | fixed window with counts |
| [Codeforces 1225B2 · TV Subscriptions (Hard Version)](https://codeforces.com/problemset/problem/1225/B2) | 1300 | distinct values in every fixed window |
| [CSES 2428 · Distinct Values Subarrays II](https://cses.fi/problemset/task/2428) | Sorting and Searching | count windows with at most k distinct |
| [LeetCode 76 · Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) | Hard | shortest window with counts |
| [LeetCode 239 · Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) | Hard | monotonic deque |
| [LeetCode 1438 · Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) | Medium | two monotonic deques |
| [LeetCode 992 · Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/) | Hard | exactly k = at most k − at most (k − 1) |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1838 · Frequency of the Most Frequent Element](https://leetcode.com/problems/frequency-of-the-most-frequent-element/) | Medium | [01.01](../01-sorting/README.md) | sort, window whose cost to equalise is ≤ k |
| [LeetCode 2779 · Maximum Beauty of an Array After Applying Operation](https://leetcode.com/problems/maximum-beauty-of-an-array-after-applying-operation/) | Medium | [01.01](../01-sorting/README.md) | sort, longest window with `max − min ≤ 2k` |

## 10. Exercises

1. Longest substring with at most two distinct characters.
2. Count the subarrays whose `max − min ≤ d`.
3. Number of subarrays whose maximum is at most `X` — without a deque.
4. Longest substring in which every character appears at most twice.

<details>
<summary>Answers</summary>

1. Variable window with counts; shrink while more than two distinct; answer `right − left + 1`.
2. Two monotonic deques as in `longest_subarray_with_range_at_most`; after shrinking, add `right − left + 1` instead of
   taking the maximum.
3. Split the array at elements `> X`; a run of length `m` contributes `m(m+1)/2`.
4. Variable window with an array of 26 counts; after adding `s[right]`, shrink while its count exceeds 2.

</details>

## References

- [USACO Guide · Sliding Window](https://usaco.guide/gold/sliding-window)
- [cp-algorithms · Minimum stack / minimum queue](https://cp-algorithms.com/data_structures/stack_queue_modification.html)
