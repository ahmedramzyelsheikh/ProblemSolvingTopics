# 15.03 · LRU and LFU caches

> A cache keeps at most `capacity` entries and must decide which one to drop when a new key arrives. **LRU** drops the
> least *recently* used entry; **LFU** drops the least *frequently* used one, breaking ties by recency. Both must answer
> `get` and `put` in `O(1)`, which no single standard container does: the trick is to combine a **hash map** (find an
> entry by key) with **linked lists** (keep an order that can be changed in the middle in `O(1)`).

---

## 1. The idea

**LRU.** Keep the entries in a doubly linked list ordered from the most to the least recently used, and a hash map from
each key to its list node.

- `get(k)`: find the node through the map, move it to the front, return its value.
- `put(k, v)`: if `k` exists, update the value and move it to the front. Otherwise, if the cache is full, remove the
  back node **and its key from the map** (so each node stores its key), then add `k` at the front.

**LFU.** Keep one recency list per frequency — the *bucket* of `f` holds the keys used exactly `f` times, most recent
first — and remember `min`, the smallest non-empty frequency.

- A use of `k` (a `get`, or a `put` that updates it) moves it from bucket `f` to the front of bucket `f + 1`. If bucket
  `f` becomes empty and `f == min`, then `min = f + 1` (the key just moved there).
- A new key, when the cache is full, first evicts the back of bucket `min` (least frequent, and least recent among
  those), then enters bucket 1 and sets `min = 1`.

![structures](images/structures.svg)

| Structure | Finds an entry | Keeps the eviction order |
|---|---|---|
| LRU | hash map key → node | one doubly linked list by recency |
| LFU | hash map key → (value, frequency, node) | one list per frequency + `min` |

```mermaid
flowchart TD
    A["put(k, v)"] --> B{"k in the map?"}
    B -- yes --> C["update value, count a use (move node)"]
    B -- no --> D{"full?"}
    D -- yes --> E["evict: LRU back of the list / LFU back of bucket min"]
    D -- no --> F["insert at the front (LFU: bucket 1, min = 1)"]
    E --> F
```

## 2. Complexity

| Operation | LRU | LFU |
|---|---|---|
| `get` | `O(1)` average | `O(1)` average |
| `put` | `O(1)` average | `O(1)` average |
| memory | `O(capacity)` | `O(capacity)` |

"Average" comes from the hash map; the list operations are `O(1)` worst case. A heap of `(frequency, last use)` also
implements LFU, but in `O(log n)` per operation — a correct fallback in an interview if the bucket idea does not come.

## 3. When to use

| Signal | Use |
|---|---|
| "design a cache with capacity `c`, `get` / `put` in `O(1)`" | LRU or LFU as above |
| "evict the least recently used / accessed" | LRU |
| "evict the least frequently used; ties by recency" | LFU |
| "pop the most frequent element, ties by recency" (frequency stack) | the same buckets, popped from the top |
| any design question needing "find by key" **and** "reorder in the middle" | hash map + linked list |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| production code in Java | rewriting a tested library class | `LinkedHashMap(capacity, 0.75f, true)` with `removeEldestEntry` |
| ties broken by something other than recency | buckets keep only recency | a heap or an ordered set keyed by the tie-breaker |
| many threads | the structures are not thread-safe | a lock around each operation, or a concurrent cache library |
| eviction by expiry time | neither policy looks at time | a heap or ordered map by expiry, with lazy deletion |

## 5. Pitfalls

- Not storing the key in the list node: on eviction you then cannot remove the entry from the map.
- Updating an existing key without refreshing its recency (LRU) or its frequency (LFU).
- Capacity 0: `put` must store nothing — with the code above, eviction would otherwise read an empty list.
- LFU: evicting **after** inserting the new key, which may evict the new key itself (its frequency 1 is the minimum).
- LFU: forgetting to delete empty buckets, or to advance `min` when its bucket becomes empty during a use.
- Keeping iterators or node pointers after the node was erased (C++), or comparing boxed keys with `==` (Java).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`caches.hpp`](../../../cpp/include/interview/caches.hpp) | [`caches_test.cpp`](../../../cpp/tests/interview/caches_test.cpp) |
| C# | [`LruCache.cs`](../../../csharp/src/Algorithms/Interview/LruCache.cs), [`LfuCache.cs`](../../../csharp/src/Algorithms/Interview/LfuCache.cs) | [`CachesTests.cs`](../../../csharp/tests/Algorithms.Tests/Interview/CachesTests.cs) |
| Java | [`LruCache.java`](../../../java/src/main/java/algorithms/interview/LruCache.java), [`LfuCache.java`](../../../java/src/main/java/algorithms/interview/LfuCache.java) | [`CachesTest.java`](../../../java/src/test/java/algorithms/interview/CachesTest.java) |

Implemented: generic `LruCache` and `LfuCache` with `get`, `put` and `size` (`LfuCache` also reports a key's
`frequency`). C++ uses `std::list::splice`, C# `LinkedList<T>` nodes, and Java a hand-written doubly linked list with a
sentinel for LRU and `LinkedHashSet` buckets for LFU. Tests replay the LeetCode examples and compare both caches with
a brute-force simulation (a plain array with use counts and timestamps) on 1 000 random sequences of 300 operations
with capacities 0 to 5.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 146 · LRU Cache](https://leetcode.com/problems/lru-cache/) | Medium | hash map + doubly linked list |
| [LeetCode 460 · LFU Cache](https://leetcode.com/problems/lfu-cache/) | Hard | frequency buckets and `min` |
| [LeetCode 895 · Maximum Frequency Stack](https://leetcode.com/problems/maximum-frequency-stack/) | Hard | one stack per frequency, pop from the highest |
| [LeetCode 380 · Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/) | Medium | hash map + array, delete by swapping with the last |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1472 · Design Browser History](https://leetcode.com/problems/design-browser-history/) | Medium | [02.04](../../02-linear-data-structures/04-linked-lists/README.md) | a list with a cursor, truncated on visit |
| [LeetCode 1352 · Product of the Last K Numbers](https://leetcode.com/problems/product-of-the-last-k-numbers/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix products, reset on 0 |
| [LeetCode 1146 · Snapshot Array](https://leetcode.com/problems/snapshot-array/) | Medium | [01.02](../../01-core-techniques/02-binary-search/README.md) | per-index history, binary search by snapshot id |
| [LeetCode 2034 · Stock Price Fluctuation](https://leetcode.com/problems/stock-price-fluctuation/) | Medium | [02.06](../../02-linear-data-structures/06-heaps-and-priority-queues/README.md) | heaps with lazy deletion of stale prices |

## 8. Exercises

1. Why does LRU use a *doubly* linked list?
2. Run LFU with capacity 2: `put(1)`, `put(2)`, `get(2)`, `put(3)`, `get(1)`. Which key is evicted, and what is
   returned?
3. Why can `min` only stay the same, grow by exactly 1 during a use, or reset to 1?
4. Implement LRU with a single hash map and a timestamp per entry. What does eviction cost, and how would a heap help?

<details>
<summary>Answers</summary>

1. Moving or removing a node in the middle needs its predecessor; a singly linked list would have to find it by
   walking from the head (`O(n)`).
2. After `get(2)`, key 2 has frequency 2 and key 1 frequency 1, so `put(3)` evicts 1 (`min = 1`); `get(1)` misses
   (returns −1 / nothing). The cache holds 2 (frequency 2) and 3 (frequency 1).
3. A use moves one key from `f` to `f + 1`; if that empties the minimum bucket, the moved key is now the least
   frequent, at `min + 1`. Eviction only happens right before inserting a new key with frequency 1, which resets
   `min` to 1.
4. Eviction scans all entries: `O(capacity)`. A min-heap of `(timestamp, key)` gives `O(log n)` with lazy deletion of
   outdated pairs (skip a pair whose timestamp is not the key's current one) — still worse than the list's `O(1)`.

</details>

## References

- [Wikipedia · Cache replacement policies](https://en.wikipedia.org/wiki/Cache_replacement_policies)
- [Java SE 21 · LinkedHashMap](https://docs.oracle.com/en/java/javase/21/docs/api/java.base/java/util/LinkedHashMap.html)
