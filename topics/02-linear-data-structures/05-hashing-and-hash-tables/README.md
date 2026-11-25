# 02.05 · Hashing and hash tables

> A hash table turns "have I seen this key?" into an `O(1)` average operation by computing where the key should live.
> This topic opens the box: hash functions, collisions, separate chaining versus open addressing, load factors and
> tombstones — and the part that matters on Codeforces: **anti-hash tests** that make a library hash map run in `O(n)`
> per operation, and how a randomised hash defeats them.

---

## 1. The idea

A hash function `h` maps a key to an integer; the table stores the key in bucket `h(key) mod m`. If keys spread evenly
over the `m` buckets and the table is kept at most a constant fraction full (the **load factor** `α = n / m`), each
bucket holds `O(1)` keys on average, so insert, find and erase are `O(1)` on average.

Two keys landing in the same bucket is a **collision**. Two ways to handle it:

| Strategy | How | Used by |
|---|---|---|
| separate chaining | each bucket holds a list (or tree) of keys | C++ `std::unordered_map`, Java `HashMap` (list, then a red-black tree when a bucket exceeds 8 entries) |
| open addressing | all keys live in one array; on a collision probe the next slots | .NET `Dictionary` (chaining through an index array), Python `dict`, Google SwissTable, the map in this repo |

### Linear probing, step by step

![linear probing](images/linear-probing.svg)

**Lookup** walks from the home slot until it finds the key or an **empty** slot. **Deletion** cannot simply empty the
slot — that would break the probe chain for keys inserted after it — so it leaves a **tombstone**: a slot that lookups
skip over but inserts may reuse. Tombstones count towards the load, and rehashing removes them.

**Load factor.** The expected probe count for linear probing grows like `1 / (1 − α)²`; keeping `α ≤ 1/2` keeps probes
short. The implementation doubles the capacity (a power of two, so `mod` is a bit mask) when live keys plus tombstones
would exceed half of the slots.

```mermaid
flowchart TD
    A["put(key, value)"] --> B{"(used + 1) > capacity / 2?"}
    B -- yes --> C["rehash: double if many live keys,<br/>else same size to clear tombstones"]
    B -- no --> D
    C --> D["i = h(key) & (capacity − 1)"]
    D --> E{"slot i"}
    E -- "full, same key" --> F["overwrite value"]
    E -- "empty" --> G["store here (or in the first tombstone seen)"]
    E -- "full, other key / tombstone" --> H["i = (i + 1) & mask"] --> E
```

## 2. Hash functions and anti-hash tests

A good hash function makes every output bit depend on every input bit. The identity hash (`h(x) = x`), which `std::hash`
uses for integers in libstdc++, keeps only the **low bits** when reduced modulo a power of two — all multiples of `2²⁰`
collide in one bucket. Codeforces hackers exploit the exact bucket-count sequence of `unordered_map` to build inputs where
every key collides, turning `n` insertions into `O(n²)`.

![anti hash](images/anti-hash.svg)

The defence is a hash the attacker cannot predict: mix the key with **splitmix64** and add a random seed chosen at
runtime (for example from the clock):

```cpp
struct SafeHash {
    size_t operator()(uint64_t x) const {
        static const uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + seed);
    }
};
unordered_map<long long, int, SafeHash> counts;
```

| Language | Default integer hash | Risk | Defence |
|---|---|---|---|
| C++ `unordered_map` | identity | high (known hacks) | custom `SafeHash` with a random seed; `reserve`; or `map` |
| Java `HashMap` | `Long.hashCode` = `x ^ (x >>> 32)`, then spread | moderate; tree bins cap a bucket at `O(log n)` | custom wrapper key, or `TreeMap` |
| C# `Dictionary<long, …>` | `x ^ (x >> 32)` | moderate | an `IEqualityComparer<long>` with splitmix64 (`SafeLongComparer` in this repo) |

## 3. Classic hash-map patterns

| Pattern | Key → value | Example |
|---|---|---|
| seen before? | value → index | two sum: look up `target − a[i]` before inserting `a[i]` |
| counting | value → count | anagrams, majority, frequency queries |
| grouping | canonical form → list | group anagrams by sorted letters or a count signature |
| prefix states | prefix sum / XOR → count or first index | 01.06 |
| start of a run | value → present | longest consecutive sequence: start counting only at `x` with no `x − 1` |
| deduplication of states | state → visited | BFS on states (phase 5) |

## 4. Complexity

| Operation | Average | Worst | Note |
|---|---|---|---|
| insert / find / erase | `O(1)` | `O(n)` (all keys collide) | worst case only with a bad or attacked hash |
| rehash | `O(n)` | — | amortised `O(1)` per insert with doubling |
| iterate | `O(capacity)` | — | order is arbitrary, not sorted |
| memory | `O(n)` with a constant factor 2–5× an array | — | |

## 5. When to use

| Signal | Use |
|---|---|
| membership / counting on keys without useful order | hash set / hash map |
| "pair / triple with a property" where the partner can be computed | look up the partner in a hash map |
| keys are large or sparse (`10⁹`, strings, tuples) | hash map instead of an array |
| deduplicate states, memoise a function of arbitrary arguments | hash map |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| keys are small integers (`≤ 10⁶`) | hashing overhead for nothing | a plain array indexed by the key |
| need sorted order, min / max, "next larger key" | hash maps have no order | `std::map` / `SortedDictionary` / `TreeMap`, or sort once |
| adversarial judge and you cannot randomise | `O(n)` per operation | ordered map (`O(log n)` guaranteed) or sort + binary search |
| keys are mutable objects | changing a key after insertion loses it | immutable keys (records, tuples, strings) |
| comparing strings by content many times | hashing strings costs `O(length)` | polynomial string hashing (phase 10) |

## 7. Pitfalls

- Using `map[key]` to *check* existence in C++ — it inserts a default value. Use `find` / `count` / `contains`.
- Iterating a hash map and expecting a stable or sorted order.
- Custom key types without a consistent `equals` / `hashCode` (Java) or `Equals` / `GetHashCode` (C#).
- Boxing: `HashMap<Long, Long>` allocates objects for every key and value.
- Integer overflow in `target − a[i]` when values reach `±2⁶³` — compute in unsigned arithmetic or check ranges.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`hashing.hpp`](../../../cpp/include/linear_ds/hashing.hpp) | [`hashing_test.cpp`](../../../cpp/tests/linear_ds/hashing_test.cpp) |
| C# | [`Hashing.cs`](../../../csharp/src/Algorithms/LinearDataStructures/Hashing.cs) | [`HashingTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/HashingTests.cs) |
| Java | [`Hashing.java`](../../../java/src/main/java/algorithms/lineards/Hashing.java) | [`HashingTest.java`](../../../java/src/test/java/algorithms/lineards/HashingTest.java) |

Implemented: `splitmix64`, `SafeHash` / `SafeLongComparer` for the library containers, an `OpenAddressingMap`
(linear probing, power-of-two capacity, load ≤ 1/2, tombstones, optional identity hash to demonstrate attacks, and a
`max_probe_length` metric), `two_sum_indices`, `longest_consecutive_run`. Tests run 100 000 random operations against the
library map and show that 2000 multiples of `2²⁰` produce a probe chain of ≥ 1000 with the identity hash but < 40 with
splitmix64.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 217 · Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | Easy | hash set |
| [LeetCode 1 · Two Sum](https://leetcode.com/problems/two-sum/) | Easy | look up the partner |
| [LeetCode 219 · Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/) | Easy | last index of each value |
| [LeetCode 205 · Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/) | Easy | two consistent mappings |
| [LeetCode 290 · Word Pattern](https://leetcode.com/problems/word-pattern/) | Easy | bijection with two maps |
| [LeetCode 49 · Group Anagrams](https://leetcode.com/problems/group-anagrams/) | Medium | canonical key |
| [LeetCode 128 · Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Medium | start only at run beginnings |
| [Codeforces 4C · Registration System](https://codeforces.com/problemset/problem/4/C) | 1300 | counting names |
| [LeetCode 705 · Design HashSet](https://leetcode.com/problems/design-hashset/) | Easy | implement buckets yourself |
| [LeetCode 706 · Design HashMap](https://leetcode.com/problems/design-hashmap/) | Easy | implement probing or chaining |
| [LeetCode 380 · Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/) | Medium | array + index map, swap with the last |
| [LeetCode 2342 · Max Sum of a Pair With Equal Sum of Digits](https://leetcode.com/problems/max-sum-of-a-pair-with-equal-sum-of-digits/) | Medium | best value per key |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 1497 · Check If Array Pairs Are Divisible by k](https://leetcode.com/problems/check-if-array-pairs-are-divisible-by-k/) | Medium | [00.02](../../00-foundations/02-integer-overflow-and-modular-basics/README.md) | count residues, normalise negatives |
| [LeetCode 523 · Continuous Subarray Sum](https://leetcode.com/problems/continuous-subarray-sum/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | first index of each prefix residue |
| [LeetCode 1590 · Make Sum Divisible by P](https://leetcode.com/problems/make-sum-divisible-by-p/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | last index of each prefix residue |
| [LeetCode 454 · 4Sum II](https://leetcode.com/problems/4sum-ii/) | Medium | [01.12](../../01-core-techniques/12-meet-in-the-middle/README.md) | pair sums of two halves in a hash map |

## 10. Exercises

1. Why must the capacity of a linear-probing table never be allowed to become completely full?
2. Show a sequence of operations where deleting by emptying a slot (instead of a tombstone) makes a later lookup fail.
3. Count pairs `i < j` with `a[i] + a[j]` divisible by `k` in `O(n)`.
4. Which keys break `h(x) = x mod 2¹⁰`, and why does a prime modulus help only against careless inputs, not attackers?

<details>
<summary>Answers</summary>

1. A lookup for a missing key stops only at an empty slot; with no empty slot it would loop over the whole table.
2. Insert `17` and `25` (both home slot 1 in a table of 8, so `25` goes to slot 2), delete `17` by emptying slot 1, then
   look up `25`: the search stops at the empty slot 1 and reports "not found".
3. Count residues `r = ((a mod k) + k) mod k`; pair residue `r` with `(k − r) mod k`, handling `r = 0` and `2r = k` with
   `c · (c − 1) / 2`.
4. Every multiple of `2¹⁰` lands in bucket 0. A prime modulus spreads regular patterns, but an attacker who knows the
   modulus simply uses its multiples; only a secret, randomised hash defeats a deliberate attack.

</details>

## References

- CLRS, chapter 11 (hash tables, universal hashing, open addressing)
- [Codeforces blog by neal · Blowing up unordered_map, and how to stop getting hacked on it](https://codeforces.com/blog/entry/62393)
- [cp-algorithms · String hashing](https://cp-algorithms.com/string/string-hashing.html) (phase 10)
