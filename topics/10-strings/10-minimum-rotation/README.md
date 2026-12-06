# 10.10 · Minimum rotation

> Among the `n` rotations of a string, find the lexicographically smallest — the **canonical form** of a necklace, a
> cyclic sequence or a polygon's edge list. Trying every rotation costs `O(n²)`; running Duval's algorithm (10.09) on
> `s + s` finds it in `O(n)` with `O(1)` extra memory. Two cyclic strings are equal exactly when their canonical forms
> are.

---

## 1. The idea

Every rotation of `s` is a substring of length `n` of `t = s + s`. Factorise `t` into Lyndon words
`w₁ ≥ w₂ ≥ …`. The minimal rotation starts at the **last factor that begins before position `n`**: from there the rest of
`t` is a non-increasing run of Lyndon words, and no earlier start can be smaller because each earlier factor is at least
as large as everything after it.

![rotation](images/rotation.svg)

The loop is Duval's, stopped as soon as the next factor would start at `n` or later. With equal rotations (periodic
`s`), the first occurrence — the smallest index — is returned.

| Method | Time | Memory | Notes |
|---|---|---|---|
| try all rotations | `O(n²)` | `O(n)` | fine for `n ≤ 5000` |
| Duval on `s + s` | `O(n)` | `O(1)` | this topic |
| Booth's algorithm | `O(n)` | `O(n)` | a failure-function variant |
| two pointers `i, j, k` (minimum expression) | `O(n)` | `O(1)` | compares two candidate starts, skips `k + 1` |
| suffix array of `s + s` | `O(n log n)` | `O(n)` | first suffix with start `< n` |

```mermaid
flowchart TD
    A["t = s + s, i = 0"] --> B["answer = i; Duval step from i on t"]
    B --> C["emit the Lyndon factors, i moves past them"]
    C --> D{"i < n?"}
    D -- yes --> B
    D -- no --> E["minimal rotation = t[answer, answer + n)"]
```

## 2. Complexity

| Operation | Time | Memory |
|---|---|---|
| minimal rotation | `O(n)` | `O(n)` for `s + s` (or `O(1)` with indices mod `n`) |
| canonical form / rotation test | `O(n)` | `O(n)` |

## 3. When to use

| Signal | Use |
|---|---|
| "the lexicographically smallest cyclic shift" | minimal rotation |
| group strings / necklaces / cycles that are equal up to rotation | canonical forms as hash-map keys |
| `k = 1` "move the first character to the end" operations | the reachable strings are exactly the rotations |
| compare two polygons up to rotation of the vertex list | canonical form of the edge/angle sequence |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| "is `b` a rotation of `a`?" once | canonical forms work, but simpler exists | KMP / Z search of `b` in `a + a` (10.02) |
| equivalence also under reflection | rotations only | minimum of the canonical forms of `s` and `reverse(s)` |
| counting necklaces rather than normalising one | enumeration is too slow | Burnside's lemma (03.14) |

## 5. Pitfalls

- Returning the start of the **first** Lyndon factor instead of the last one starting before `n`.
- Forgetting that periodic strings have several minimal rotations; decide which index the problem wants.
- Taking `j < n` instead of `j < 2n` in the inner loop — the comparison must be allowed to run into the second copy.
- Comparing the rotations of strings of different lengths.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`minimum_rotation.hpp`](../../../cpp/include/strings/minimum_rotation.hpp) | [`minimum_rotation_test.cpp`](../../../cpp/tests/strings/minimum_rotation_test.cpp) |
| C# | [`MinimumRotation.cs`](../../../csharp/src/Algorithms/Strings/MinimumRotation.cs) | [`MinimumRotationTests.cs`](../../../csharp/tests/Algorithms.Tests/Strings/MinimumRotationTests.cs) |
| Java | [`MinimumRotation.java`](../../../java/src/main/java/algorithms/strings/MinimumRotation.java) | [`MinimumRotationTest.java`](../../../java/src/test/java/algorithms/strings/MinimumRotationTest.java) |

Implemented: `minimum_rotation` (smallest index of the minimal rotation), `canonical_rotation` and `are_rotations`.
Tests compare with trying every rotation on random strings over small alphabets, including periodic ones.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1110 · Minimal Rotation](https://cses.fi/problemset/task/1110) | String Algorithms | the minimal rotation, `n = 10⁶` |
| [LeetCode 796 · Rotate String](https://leetcode.com/problems/rotate-string/) | Easy | equal canonical forms |
| [Codeforces 496B · Secret Combination](https://codeforces.com/problemset/problem/496/B) | 1500 | 10 digit shifts × minimal rotation |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 899 · Orderly Queue](https://leetcode.com/problems/orderly-queue/) | Hard | [01.01](../../01-core-techniques/01-sorting/README.md) | `k = 1`: minimal rotation; `k ≥ 2`: any order, so sort |

## 8. Exercises

1. Find the minimal rotation of `bbaaccaadd` with the diagram's method.
2. What does the algorithm return for `abab`, and why is the answer not unique?
3. Why is the minimal rotation the last Lyndon factor of `s + s` that starts before `n`?
4. How do you group the strings `abc, cab, bca, acb, bac, cba` by rotation?

<details>
<summary>Answers</summary>

1. `s + s` factorises as `b · b · aaccaaddbb · …`; the last factor starting before 10 starts at 2: `aaccaaddbb`.
2. 0: `abab` and its rotation by 2 are equal; the smallest index is returned.
3. Any start `p` inside a factor `w` is not smaller than the start of `w` (a Lyndon word is smaller than its suffixes),
   and earlier factors are `≥` later ones, so starting later in the non-increasing sequence never loses; the last
   factor that still leaves `n` characters is the minimum.
4. Canonical forms: `abc, abc, abc, acb, acb, acb` → two groups `{abc, cab, bca}` and `{acb, bac, cba}`.

</details>

## References

- [cp-algorithms · Lyndon factorization (finding the smallest cyclic shift)](https://cp-algorithms.com/string/lyndon_factorization.html)
- [Wikipedia · Lexicographically minimal string rotation](https://en.wikipedia.org/wiki/Lexicographically_minimal_string_rotation)
