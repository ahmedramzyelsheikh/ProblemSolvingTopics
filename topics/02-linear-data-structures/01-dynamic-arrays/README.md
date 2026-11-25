# 02.01 · Dynamic arrays and array techniques

> `std::vector`, `List<T>` and `ArrayList` are the data structures you use most, so it pays to know exactly what each
> operation costs. This topic builds a dynamic array from scratch, proves that `push_back` is `O(1)` **amortised**, and
> covers the in-place array techniques interviews love: rotation by reversals, spiral traversal, and in-place marking.

---

## 1. The idea

A plain array has a fixed size. A dynamic array keeps a **capacity** larger than its **size**; `push_back` writes into
the spare room in `O(1)`. When the room runs out, it allocates a buffer **twice** as large, copies everything, and
continues.

![growth](images/growth.svg)

### Why doubling gives amortised `O(1)`

Copies happen when the size reaches `1, 2, 4, …, 2ᵏ`. After `n` pushes the total number of copied elements is
`1 + 2 + 4 + … + 2ᵏ < 2n`. Spread over `n` pushes, that is fewer than 2 copies per push: **amortised `O(1)`**, even though
a single push can cost `O(n)`.

![amortised cost](images/amortized-cost.svg)

Growing by a **constant** amount instead (`+10` each time) makes the copies `10 + 20 + 30 + … ≈ n² / 20` — quadratic.
Any growth factor `> 1` works; `std::vector` in libstdc++ uses 2, MSVC and Java's `ArrayList` use 1.5, .NET's `List<T>`
uses 2. Smaller factors waste less memory and allow reuse of freed blocks.

| Operation | Cost | Note |
|---|---|---|
| `a[i]`, `a[i] = x` | `O(1)` | contiguous memory, cache friendly |
| `push_back` / `Add` | `O(1)` amortised, `O(n)` worst | reserve capacity up front when `n` is known |
| `pop_back` | `O(1)` | does not shrink capacity |
| insert / erase at index `i` | `O(n − i)` | shifts the tail |
| insert / erase at the front | `O(n)` | use a deque (02.03) if this is frequent |
| find a value | `O(n)` | sort + binary search (01.02) or a hash set (02.05) |

```mermaid
flowchart TD
    A["push_back(x)"] --> B{"size == capacity?"}
    B -- no --> C["data[size++] = x  —  O(1)"]
    B -- yes --> D["allocate 2 · capacity"]
    D --> E["move size elements  —  O(n), but rare"]
    E --> C
```

## 2. Array techniques

**Rotation by three reversals.** Rotating left by `k` equals reversing `a[0..k)`, reversing `a[k..n)`, then reversing the
whole array. `O(n)` time, `O(1)` extra memory — no temporary array.

**Spiral traversal.** Keep four borders `top, bottom, left, right`; walk the top row, the right column, the bottom row
(if `top < bottom`), the left column (if `left < right`), then shrink all four borders. The two `if`s prevent visiting a
single remaining row or column twice.

**In-place marking.** When values lie in `1 … n`, the array itself can store "seen" flags: negate `a[|x| − 1]` or place
each value at index `x − 1` (cyclic sort). This answers "missing / duplicate numbers" in `O(n)` time and `O(1)` memory.

**Matrices.** Rotating a square matrix by 90° clockwise = transpose, then reverse every row. Store 2D data in one
`rows · cols` array with index `r · cols + c` when performance matters.

## 3. When to use

| Signal | Use |
|---|---|
| a sequence that grows at the end, random access by index | dynamic array — the default choice |
| `n` known in advance | `reserve` / initial capacity, or a fixed array |
| "do it in place", "O(1) extra space" | reversals, two pointers (01.04), in-place marking |
| values in `1 … n` | cyclic sort / sign marking |
| grid problems | 2D array or flattened 1D array |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| many inserts / deletes at the front | `O(n)` shifts | deque (02.03) |
| many inserts / deletes in the middle with known positions | `O(n)` shifts | linked list (02.04), balanced tree, or rebuild offline |
| membership queries | `O(n)` scan | hash set (02.05) or sorted array + binary search |
| need the minimum / maximum repeatedly while inserting | `O(n)` per query | heap (02.06) |
| storing pointers to elements while pushing | reallocation invalidates pointers / iterators / references | store indices, reserve first, or use a deque |

## 5. Pitfalls

- Holding a reference or iterator into a vector, then calling `push_back`: after a reallocation it dangles (C++).
- `vector<bool>` in C++ is a packed bitset, not a real container of `bool`.
- `List<T>.Remove(x)` / `ArrayList.remove(Object)` are `O(n)` — calling them in a loop is `O(n²)`.
- Java `ArrayList<Integer>` boxes every element: 4–5× more memory than `int[]` and slower; prefer primitive arrays for
  large data.
- Removing elements while iterating forward skips the element after each removal — iterate backwards or use the
  fast/slow pointer pattern (01.04).

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`dynamic_array.hpp`](../../../cpp/include/linear_ds/dynamic_array.hpp) | [`dynamic_array_test.cpp`](../../../cpp/tests/linear_ds/dynamic_array_test.cpp) |
| C# | [`DynamicArray.cs`](../../../csharp/src/Algorithms/LinearDataStructures/DynamicArray.cs) | [`DynamicArrayTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/DynamicArrayTests.cs) |
| Java | [`DynamicArray.java`](../../../java/src/main/java/algorithms/lineards/DynamicArray.java) | [`DynamicArrayTest.java`](../../../java/src/test/java/algorithms/lineards/DynamicArrayTest.java) |

Implemented: a generic `DynamicArray` (push, pop, insert, erase, reserve, bounds-checked access, and a counter of
element moves caused by reallocation), `rotate_left` by reversals, `spiral_order`. Tests run 20 000 random operations
against the library list, check that `10⁶` pushes cause fewer than `2 · 10⁶` moves, and verify spiral order on every
matrix shape up to 6 × 6.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 1929 · Concatenation of Array](https://leetcode.com/problems/concatenation-of-array/) | Easy | building a new array |
| [LeetCode 66 · Plus One](https://leetcode.com/problems/plus-one/) | Easy | carry from the back, grow at the front |
| [LeetCode 189 · Rotate Array](https://leetcode.com/problems/rotate-array/) | Medium | three reversals |
| [LeetCode 48 · Rotate Image](https://leetcode.com/problems/rotate-image/) | Medium | transpose + reverse rows |
| [LeetCode 54 · Spiral Matrix](https://leetcode.com/problems/spiral-matrix/) | Medium | four shrinking borders |
| [LeetCode 59 · Spiral Matrix II](https://leetcode.com/problems/spiral-matrix-ii/) | Medium | fill instead of read |
| [LeetCode 73 · Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/) | Medium | first row / column as markers |
| [LeetCode 289 · Game of Life](https://leetcode.com/problems/game-of-life/) | Medium | encode old and new state in one cell |
| [LeetCode 448 · Find All Numbers Disappeared in an Array](https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/) | Easy | sign marking |
| [LeetCode 41 · First Missing Positive](https://leetcode.com/problems/first-missing-positive/) | Hard | cyclic placement |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 724 · Find Pivot Index](https://leetcode.com/problems/find-pivot-index/) | Easy | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums over the array |
| [LeetCode 1588 · Sum of All Odd Length Subarrays](https://leetcode.com/problems/sum-of-all-odd-length-subarrays/) | Easy | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums or contribution counting |
| [LeetCode 324 · Wiggle Sort II](https://leetcode.com/problems/wiggle-sort-ii/) | Medium | [01.01](../../01-core-techniques/01-sorting/README.md) | median by quickselect + index mapping |

## 8. Exercises

1. A dynamic array grows by a factor of 1.5. Bound the total copies after `n` pushes.
2. Why should a dynamic array shrink to half only when it becomes a **quarter** full, not half full?
3. Rotate an `n × n` matrix by 90° counter-clockwise in place.
4. Find the duplicate and the missing number in `1 … n` in `O(n)` time and `O(1)` memory.

<details>
<summary>Answers</summary>

1. Copies happen at sizes `1.5ᵏ`; their sum is a geometric series `< n / (1 − 1/1.5) = 3n`, still `O(n)`.
2. Shrinking at half full lets one push and one pop alternate between growing and shrinking, each `O(n)`. With the
   quarter rule, at least `n/4` cheap operations happen between two reallocations, so the amortised cost stays `O(1)`.
3. Transpose, then reverse every column (or reverse every row first, then transpose).
4. Sign marking: for each `x`, flip `a[|x| − 1]`; if it is already negative, `|x|` is the duplicate; the index that stays
   positive gives the missing number.

</details>

## References

- CLRS, chapter 17 (amortised analysis: aggregate, accounting and potential methods; dynamic tables)
- [cppreference · `std::vector`](https://en.cppreference.com/w/cpp/container/vector)
