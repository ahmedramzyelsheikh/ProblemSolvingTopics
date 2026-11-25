# 03.17 · Gaussian elimination and the XOR basis

> Systems of linear equations show up as "find the unknowns", "how many solutions", "what is the rank", and — over the
> field with two elements — as XOR problems: "maximum XOR of a subset", "how many subsets have XOR `x`". Gaussian
> elimination answers all of them in `O(n³)`; the XOR basis is its 64-bit special case in `O(n · 64)`.

---

## 1. Gauss–Jordan elimination

Write the system `A·x = b` as the augmented matrix `[A | b]`. For each column:

1. choose a **pivot** row with a non-zero entry in this column (over the reals: the largest `|value|`);
2. swap it into place and scale it so the pivot is 1;
3. subtract multiples of it from **every other** row to clear the column.

At the end each pivot column has a single 1. A zero row with a non-zero right side means **no solution**; columns
without a pivot are **free variables**, each giving `p` (modulo a prime `p`) or infinitely many choices.

![gauss](images/gauss-jordan.svg)

| Field | Arithmetic | Pivot choice |
|---|---|---|
| reals (`double`) | ordinary | largest absolute value (partial pivoting) for stability |
| integers modulo a prime `p` | `+ − ·` mod `p`, divide by multiplying with the inverse (03.04) | any non-zero entry |
| `GF(2)` (bits) | XOR, no division needed | any row with the bit set; rows fit in a `bitset` |

Results you get for free: the **rank** (number of pivots), the **number of solutions** `p^(columns − rank)` when
consistent, the **determinant** (product of pivots, sign flipped on each swap), and the **inverse** (eliminate
`[A | I]`).

```mermaid
flowchart TD
    A["linear system / linear dependence question"] --> B{"field"}
    B -- "reals" --> C["Gauss–Jordan with partial pivoting, eps"]
    B -- "mod prime p" --> D["Gauss–Jordan mod p, inverse of the pivot"]
    B -- "bits / XOR" --> E{"one equation per value?"}
    E -- "values ≤ 64 bits, subset XOR questions" --> F["XOR basis (insert / max / contains)"]
    E -- "general system over GF(2)" --> G["bitset Gaussian elimination"]
```

## 2. The XOR basis

Subsets XOR-sum to exactly the vectors spanned by the values over `GF(2)`. Keep at most one basis vector per top bit:

- **insert(x):** for each set bit from high to low, if a vector with that top bit exists, `x ^= basis[bit]`; otherwise
  store `x` there. If `x` becomes 0 it was already representable.
- **contains(x):** the same reduction; representable iff it ends at 0.
- **max XOR:** start from 0 (or a given value), greedily XOR in `basis[bit]` whenever it increases the value.
- with `r` basis vectors out of `n` values: `2ʳ` distinct subset XORs, and each is produced by exactly `2^(n − r)`
  subsets.

![xor](images/xor-basis.svg)

## 3. Complexity

| Task | Cost |
|---|---|
| Gauss–Jordan, `n` equations, `m` unknowns | `O(n · m · min(n, m))` |
| over `GF(2)` with bitsets | `O(n · m · min(n, m) / 64)` |
| XOR basis insert / query, `B`-bit values | `O(B)` |

## 4. When to use

| Signal | Use |
|---|---|
| "solve the system", "find the coefficients" | Gauss–Jordan (reals or modulo a prime) |
| "how many solutions modulo p", "rank", "determinant" | Gauss–Jordan modulo `p` |
| "maximum XOR of a subset", "can `x` be formed by XOR", "count subsets with XOR `x`" | XOR basis |
| switches toggling lights, parity constraints | system over `GF(2)` |
| expected values with cycles between states (03.15) | a linear system in the unknown expectations |

## 5. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n ≥ 3000` dense unknowns | `n³` too slow | exploit structure (sparse, banded, tree-shaped) |
| maximum XOR of **two** elements | basis allows any subset | binary trie (Phase 4) |
| integer (not modular) systems with exact answers | doubles lose precision | modulo a large prime, or fractions |
| modulus is not prime | no inverses for some pivots | factor the modulus and use CRT (03.06), or Euclid-style row operations |

## 6. Pitfalls

- Over the reals, compare with `eps`, never with `== 0`.
- Clearing only the rows **below** the pivot gives echelon form; you then need back-substitution.
- In the XOR basis use unsigned 64-bit values; in Java compare with `Long.compareUnsigned`.
- The count of subsets includes the empty subset (XOR 0).
- A system with more unknowns than equations is never "unique".

## 7. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`gaussian_elimination.hpp`](../../../cpp/include/math/gaussian_elimination.hpp) | [`gaussian_elimination_test.cpp`](../../../cpp/tests/math/gaussian_elimination_test.cpp) |
| C# | [`GaussianElimination.cs`](../../../csharp/src/Algorithms/Mathematics/GaussianElimination.cs) | [`GaussianEliminationTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/GaussianEliminationTests.cs) |
| Java | [`GaussianElimination.java`](../../../java/src/main/java/algorithms/mathematics/GaussianElimination.java), [`XorBasis.java`](../../../java/src/main/java/algorithms/mathematics/XorBasis.java) | [`GaussianEliminationTest.java`](../../../java/src/test/java/algorithms/mathematics/GaussianEliminationTest.java) |

Implemented: `solve_mod_system` (kind of solution, one solution with free variables set to 0, rank),
`solve_real_system` (partial pivoting), `XorBasis` (`insert`, `contains`, `max_xor`, `size`). Tests enumerate every
assignment of 300 random systems modulo 5 and every subset of 200 random value sets.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 3154 · System of Linear Equations](https://cses.fi/problemset/task/3154) | Mathematics | Gauss–Jordan modulo a prime |
| [Library Checker system_of_linear_equations · System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | linear_algebra | one solution plus a basis of the kernel |
| [Library Checker matrix_rank · Rank of Matrix](https://judge.yosupo.jp/problem/matrix_rank) | linear_algebra | count pivots |
| [Library Checker matrix_det · Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) | linear_algebra | product of pivots with swap signs |
| [CSES 3191 · Maximum Xor Subset](https://cses.fi/problemset/task/3191) | Bitwise Operations | greedy over the basis |
| [CSES 3211 · Number of Subset Xors](https://cses.fi/problemset/task/3211) | Bitwise Operations | `2^rank` |
| [CSES 3192 · K Subset Xors](https://cses.fi/problemset/task/3192) | Bitwise Operations | reduced basis and the binary digits of `k` |
| [Codeforces 832E · Vasya and Shifts](https://codeforces.com/problemset/problem/832/E) | 2600 | elimination modulo 5, `5^(m − rank)` per query |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1101G · (Zero XOR Subset)-less](https://codeforces.com/problemset/problem/1101/G) | 2300 | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | rank of the prefix XORs |
| [Codeforces 959F · Mahmoud and Ehab and yet another xor task](https://codeforces.com/problemset/problem/959/F) | 2400 | [01.01](../../01-core-techniques/01-sorting/README.md) | offline queries sorted by prefix length, `2^(l − rank)` |

## 9. Exercises

1. What is the rank of `[[1, 2, 3], [4, 5, 6], [7, 8, 9]]` over the reals?
2. How many subsets of `{3, 5, 6}` (including the empty one) have XOR 0?
3. What is the maximum subset XOR of `{12, 10, 6, 7, 3}`?
4. How many solutions does `x + y + z ≡ 1 (mod 5)` have?

<details>
<summary>Answers</summary>

1. `2` — the third row is `2 · row₂ − row₁`.
2. `3 ⊕ 5 = 6`, so the rank is 2 and each XOR value is produced by `2^(3 − 2) = 2` subsets: `{}` and `{3, 5, 6}`.
3. The basis is `1100, 0110, 0011, 0001`; greedily `0 → 1100 → 1111` (skipping `0110` and `0001`), so `15`.
4. Rank 1 with 3 unknowns: `5^(3 − 1) = 25`.

</details>

## References

- [cp-algorithms · Gauss method for solving a system of linear equations](https://cp-algorithms.com/linear_algebra/linear-system-gauss.html)
- [cp-algorithms · Calculating the determinant using Gauss](https://cp-algorithms.com/linear_algebra/determinant-gauss.html)
- [cp-algorithms · Finding the rank of a matrix](https://cp-algorithms.com/linear_algebra/rank-matrix.html)
- [Codeforces · A Beautiful Technique for Some XOR Related Problems (DrSwad)](https://codeforces.com/blog/entry/68953)
