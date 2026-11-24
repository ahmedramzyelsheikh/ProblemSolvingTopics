# 01.06 · Prefix sums and difference arrays

> Precompute running totals once and every range sum becomes a subtraction. Run the idea backwards and every range
> update becomes two point updates. These two mirror-image tricks — in 1D and 2D — are among the most used tools in
> competitive programming, and the prefix-sum + hash-map pattern solves subarray-sum questions that two pointers cannot.

---

## 1. Prefix sums in 1D

Define `P[0] = 0` and `P[i] = a[0] + … + a[i − 1]`. Then

```
sum(l, r) = a[l] + … + a[r] = P[r + 1] − P[l]
```

`O(n)` to build, `O(1)` per query. The extra leading `0` removes every special case for `l = 0`.

![prefix 1d](images/prefix-1d.svg)

The same idea works for any **invertible** associative operation: XOR (`x ^ x = 0`), sums modulo `m`, products of
non-zero values modulo a prime, counts of a character (`cnt[c][i]`). It does **not** work for `min`/`max` — they have no
inverse; use a sparse table instead (phase 7).

## 2. Prefix sums in 2D

`S(r, c)` = sum of the rectangle from `(0, 0)` to `(r, c)`. Build with
`S(r, c) = a(r, c) + S(r−1, c) + S(r, c−1) − S(r−1, c−1)` and query any rectangle with four lookups:

![prefix 2d](images/prefix-2d.svg)

```
sum(r1, c1, r2, c2) = S(r2, c2) − S(r1−1, c2) − S(r2, c1−1) + S(r1−1, c1−1)
```

The implementation stores `S` shifted by one row and column so that `r1 − 1 = −1` needs no special case.

## 3. Difference arrays: range updates in `O(1)`

The difference array `D[i] = a[i] − a[i − 1]` is the inverse of the prefix sum. Adding `d` to every element of
`a[l..r]` changes only two differences: `D[l] += d` and `D[r + 1] −= d`. After all updates, one prefix-sum pass rebuilds
the array.

![difference array](images/difference-array.svg)

In 2D, a rectangle update touches four corners: `+d` at `(r1, c1)` and `(r2+1, c2+1)`, `−d` at `(r1, c2+1)` and
`(r2+1, c1)`; a 2D prefix sum rebuilds the grid.

```mermaid
flowchart LR
    subgraph Queries["many queries, no updates"]
        A[array] -- "prefix sum, O(n)" --> B[P]
        B -- "P[r+1] − P[l], O(1)" --> C[range sum]
    end
    subgraph Updates["many updates, one read at the end"]
        D[updates] -- "2 point changes each, O(1)" --> E[D]
        E -- "prefix sum, O(n)" --> F[final array]
    end
```

## 4. Prefix sum + hash map: subarrays with sum K

`sum(l, r) = K` ⇔ `P[r + 1] − P[l] = K` ⇔ `P[l] = P[r + 1] − K`. Walk over the array, and for each prefix ask how many
earlier prefixes equal `P − K` — a hash map of counts answers in `O(1)`. This works with **negative numbers**, where
two pointers fails.

Variants of the same pattern:

| Question | Key stored in the map |
|---|---|
| number of subarrays with sum K | count of each prefix value |
| longest subarray with sum K | first index of each prefix value |
| subarrays with sum divisible by m | count of each `P mod m` (normalise negatives!) |
| longest subarray with equal 0s and 1s | prefix of `+1 / −1` |
| subarrays with XOR K | prefix XOR values |

## 5. Complexity

| Task | Naive | With this topic |
|---|---|---|
| `q` range-sum queries | `O(n · q)` | `O(n + q)` |
| `q` rectangle-sum queries on `n × m` | `O(n · m · q)` | `O(n · m + q)` |
| `q` range additions, then read the array | `O(n · q)` | `O(n + q)` |
| count subarrays with sum K (any sign) | `O(n²)` | `O(n)` average |

## 6. When to use

| Signal | Use |
|---|---|
| static array + many range-sum / range-count / range-XOR queries | prefix sums |
| grid + many rectangle-sum queries | 2D prefix sums |
| many "add d to range" operations, final array needed once | difference array |
| "number of subarrays with sum / XOR / balance …", negatives allowed | prefix + hash map |
| counting occurrences of a character in substrings | one prefix array per character |
| "how many intervals cover point x" for all x | difference array over coordinates |

## 7. When not to (and what to do instead)

| Situation | Why not | Instead |
|---|---|---|
| updates **interleaved** with queries | each update would rebuild `P` in `O(n)` | Fenwick tree / segment tree (phase 7) |
| range **min / max / gcd** queries | no inverse operation | sparse table (static), segment tree (dynamic) |
| coordinates up to `10⁹` | arrays of that size do not fit | coordinate compression first ([01.07](../07-coordinate-compression/README.md)) |
| only one query | building `P` costs as much as answering directly | sum the range directly |
| hash map on adversarial judges | anti-hash tests | custom hash with a random seed, or sort prefixes and binary search |

## 8. Pitfalls

- Off-by-one between `P[r]` and `P[r + 1]`: decide once that `P` has `n + 1` entries and `P[0] = 0`.
- Overflow: prefix sums of `2 · 10⁵` values up to `10⁹` need 64 bits even if the values fit in 32.
- Forgetting `seen[0] = 1` in the hash-map pattern — misses subarrays that start at index 0.
- Difference array of size `n` instead of `n + 1` → writing `D[r + 1]` out of bounds when `r = n − 1`.
- `P mod m` with negative prefixes in C++/C#/Java produces negative remainders — normalise before using it as a key.

## 9. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`prefix_sums.hpp`](../../../cpp/include/core_techniques/prefix_sums.hpp) | [`prefix_sums_test.cpp`](../../../cpp/tests/core_techniques/prefix_sums_test.cpp) |
| C# | [`PrefixSums.cs`](../../../csharp/src/Algorithms/CoreTechniques/PrefixSums.cs) | [`PrefixSumsTests.cs`](../../../csharp/tests/Algorithms.Tests/CoreTechniques/PrefixSumsTests.cs) |
| Java | [`PrefixSums.java`](../../../java/src/main/java/algorithms/coretechniques/PrefixSums.java) | [`PrefixSumsTest.java`](../../../java/src/test/java/algorithms/coretechniques/PrefixSumsTest.java) |

Implemented: `PrefixSum` (1D, inclusive `[l, r]`), `PrefixSum2D`, `apply_range_adds`, `apply_rect_adds`,
`count_subarrays_with_sum_any_sign`. Tests check every range of 200 random arrays, every rectangle of 100 random grids,
and random update sequences against direct simulation.

## 10. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1646 · Static Range Sum Queries](https://cses.fi/problemset/task/1646) | Range Queries | 1D prefix sums |
| [CSES 1650 · Range Xor Queries](https://cses.fi/problemset/task/1650) | Range Queries | prefix XOR |
| [CSES 1652 · Forest Queries](https://cses.fi/problemset/task/1652) | Range Queries | 2D prefix sums |
| [LeetCode 303 · Range Sum Query - Immutable](https://leetcode.com/problems/range-sum-query-immutable/) | Easy | 1D prefix sums |
| [LeetCode 304 · Range Sum Query 2D - Immutable](https://leetcode.com/problems/range-sum-query-2d-immutable/) | Medium | 2D prefix sums |
| [LeetCode 238 · Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/) | Medium | prefix and suffix products |
| [LeetCode 1109 · Corporate Flight Bookings](https://leetcode.com/problems/corporate-flight-bookings/) | Medium | difference array |
| [LeetCode 1094 · Car Pooling](https://leetcode.com/problems/car-pooling/) | Medium | difference array over time |
| [Codeforces 295A · Greg and Array](https://codeforces.com/problemset/problem/295/A) | 1400 | difference array twice |
| [Codeforces 816B · Karen and Coffee](https://codeforces.com/problemset/problem/816/B) | 1400 | difference array, then prefix counts |
| [CSES 1661 · Subarray Sums II](https://cses.fi/problemset/task/1661) | Sorting and Searching | prefix + hash map, negatives |
| [LeetCode 560 · Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) | Medium | prefix + hash map |
| [CSES 1662 · Subarray Divisibility](https://cses.fi/problemset/task/1662) | Sorting and Searching | prefix residues |
| [LeetCode 974 · Subarray Sums Divisible by K](https://leetcode.com/problems/subarray-sums-divisible-by-k/) | Medium | prefix residues, negative values |
| [LeetCode 525 · Contiguous Array](https://leetcode.com/problems/contiguous-array/) | Medium | first index of each prefix value |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 474B · Worms](https://codeforces.com/problemset/problem/474/B) | 1200 | [01.02](../02-binary-search/README.md) | prefix sums + lower bound per query |
| [Codeforces 975C · Valhalla Siege](https://codeforces.com/problemset/problem/975/C) | 1400 | [01.02](../02-binary-search/README.md) | prefix sums + binary search over time |
| [Codeforces 1933E · Turtle vs. Rabbit Race: Optimal Trainings](https://codeforces.com/problemset/problem/1933/E) | 1500 | [01.02](../02-binary-search/README.md), [01.03](../03-ternary-search/README.md) | prefix sums + binary search + unimodal score |
| [LeetCode 1248 · Count Number of Nice Subarrays](https://leetcode.com/problems/count-number-of-nice-subarrays/) | Medium | [01.05](../05-sliding-window/README.md) | prefix counts, or exactly-k windows |
| [LeetCode 862 · Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) | Hard | [01.05](../05-sliding-window/README.md) | prefix sums + monotonic deque |

## 11. Exercises

1. Count subarrays whose sum is divisible by `m` (values may be negative).
2. Given `q` operations "add `d` to all cells of a rectangle" on an `n × m` grid, print the final grid in `O(nm + q)`.
3. Longest subarray with an equal number of 0s and 1s.
4. Number of submatrices with sum `K` in an `n × m` grid, `n, m ≤ 100`.

<details>
<summary>Answers</summary>

1. Count prefixes by `((P mod m) + m) mod m`; every pair of equal residues is one subarray: `Σ c·(c−1)/2`.
2. `apply_rect_adds`: four corner updates per operation, then one 2D prefix sum.
3. Map 0 → −1, store the **first** index of each prefix value; answer `max(i − first[P])`.
4. Fix the top and bottom rows (`O(n²)` pairs), compress the columns into a 1D array of column sums, and run the
   prefix + hash-map count: `O(n² · m)`.

</details>

## References

- [USACO Guide · Introduction to Prefix Sums](https://usaco.guide/silver/prefix-sums)
- [USACO Guide · More on Prefix Sums](https://usaco.guide/silver/more-prefix-sums)
