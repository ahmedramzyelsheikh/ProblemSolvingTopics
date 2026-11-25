# 03.16 · Matrix exponentiation

> Any process whose next state is a **fixed linear function** of the current state can be jumped forward `n` steps
> by raising its transition matrix to the power `n`. Binary exponentiation (03.04) works for matrices exactly as for
> numbers, so the `n`-th term of a linear recurrence or the number of walks of length `n` in a graph takes
> `O(k³ log n)` — fine for `n = 10¹⁸`.

---

## 1. The idea

Put the last `k` values of a recurrence into a state vector. For `aₙ = c₁aₙ₋₁ + c₂aₙ₋₂ + … + cₖaₙ₋ₖ`:

```
| aₙ     |   | c₁ c₂ … cₖ₋₁ cₖ |   | aₙ₋₁ |
| aₙ₋₁   |   | 1  0  …  0   0  |   | aₙ₋₂ |
|  ⋮     | = | 0  1  …  0   0  | · |  ⋮   |
| aₙ₋ₖ₊₁ |   | 0  0  …  1   0  |   | aₙ₋ₖ |
```

So `stateₙ = M^(n − k + 1) · state_{k−1}`, and `M^e` is computed by repeated squaring: `O(log e)` matrix products of
`O(k³)` each. For Fibonacci, `M = [[1, 1], [1, 0]]` and `Mⁿ = [[F(n+1), F(n)], [F(n), F(n−1)]]`.

![fibonacci](images/fibonacci-matrix-power.svg)

**Walks in a graph.** If `A` is the adjacency matrix, `(Aᴸ)[u][v]` is the number of walks of length exactly `L` from
`u` to `v`, because each product step sums over the middle vertex.

**Extensions** — the matrix just has to stay fixed:

| Recurrence | State trick |
|---|---|
| `aₙ = 2aₙ₋₁ + 3aₙ₋₂ + 5` (constant) | add a constant `1` to the state |
| `aₙ = aₙ₋₁ + n` (polynomial in `n`) | add `n` and `1` to the state |
| prefix sums `Sₙ = Σ aᵢ` | add `S` to the state |
| shortest / longest walk with exactly `L` edges | **min-plus** product: `(A ⊗ B)[i][j] = minₘ (A[i][m] + B[m][j])` |

```mermaid
flowchart TD
    A["sequence or process with huge n"] --> B{"is the next state a fixed<br/>linear function of the last k states?"}
    B -- no --> C["matrix power does not apply"]
    B -- yes --> D["build the k × k transition matrix M"]
    D --> E["binary exponentiation: square M, multiply on set bits"]
    E --> F["answer = first row of M^(n−k+1) · initial values"]
```

## 2. Complexity

| Task | Cost |
|---|---|
| one `k × k` product | `O(k³)` |
| `Mⁿ` | `O(k³ log n)` |
| `q` queries with different `n` | precompute `M^(2ⁱ)`, then multiply **vectors**: `O(q · k² log n)` |
| Kitamasa / Berlekamp–Massey (advanced) | `O(k² log n)` or `O(k log k log n)` |

## 3. When to use

| Signal | Use |
|---|---|
| `n` up to `10¹⁸` with a short linear recurrence | matrix power |
| "number of ways to reach `n` with steps from a fixed set" | recurrence with `k` = largest step |
| "walks / paths with exactly `L` edges" in a small graph | `Aᴸ` |
| "minimum cost with exactly `L` edges" | min-plus matrix power |
| a small automaton (states ≤ ~100) run for `n` steps | transition matrix of the automaton |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `n ≤ 10⁷` | `k³ log n` overhead is useless | iterate the recurrence |
| the transition depends on `n` non-polynomially | the matrix is not fixed | segment the process or DP |
| state size `k ≥ 500` | `k³` per product is too slow | Kitamasa / Berlekamp–Massey, or a closed form |
| "walks without repeating vertices" (simple paths) | `Aᴸ` counts walks | different technique (DP over subsets, Phase 5) |

## 5. Pitfalls

- The exponent is `n − k + 1`, not `n`; handle `n < k` by returning the initial value directly.
- Order of the state: decide once whether `aₙ₋₁` or `aₙ₋ₖ` comes first, and build the initial vector to match.
- Overflow in the product: `a · b` with residues near `10¹⁸` needs `__int128`; near `10⁹` a 64-bit product is fine
  but sum the `k` terms modulo `m` step by step.
- `Mⁿ` with a modulus of 1: the identity is `1 % m`, not `1`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`matrix.hpp`](../../../cpp/include/math/matrix.hpp) | [`matrix_test.cpp`](../../../cpp/tests/math/matrix_test.cpp) |
| C# | [`ModMatrix.cs`](../../../csharp/src/Algorithms/Mathematics/ModMatrix.cs) | [`ModMatrixTests.cs`](../../../csharp/tests/Algorithms.Tests/Mathematics/ModMatrixTests.cs) |
| Java | [`ModMatrix.java`](../../../java/src/main/java/algorithms/mathematics/ModMatrix.java) | [`ModMatrixTest.java`](../../../java/src/test/java/algorithms/mathematics/ModMatrixTest.java) |

Implemented: `ModMatrix` (product, identity, `power`), `linear_recurrence` (companion matrix), `fibonacci`,
`count_walks`. Tests compare with direct iteration for Fibonacci, Tribonacci and the dice recurrence, check
`F(10¹⁸) mod 10⁹ + 7`, and count walks step by step on 50 random graphs.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 509 · Fibonacci Number](https://leetcode.com/problems/fibonacci-number/) | Easy | warm-up: write it with a 2 × 2 power |
| [LeetCode 1137 · N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/) | Easy | 3 × 3 companion matrix |
| [CSES 1722 · Fibonacci Numbers](https://cses.fi/problemset/task/1722) | Mathematics | `n ≤ 10¹⁸` |
| [Codeforces 185A · Plant](https://codeforces.com/problemset/problem/185/A) | 1300 | two-state transition matrix |
| [CSES 1096 · Throwing Dice](https://cses.fi/problemset/task/1096) | Mathematics | 6 × 6 companion matrix |
| [LeetCode 935 · Knight Dialer](https://leetcode.com/problems/knight-dialer/) | Medium | walks of length `n − 1` in the 10-key knight graph |
| [CSES 1723 · Graph Paths I](https://cses.fi/problemset/task/1723) | Mathematics | `Aᴷ[1][n]` |
| [CSES 1724 · Graph Paths II](https://cses.fi/problemset/task/1724) | Mathematics | min-plus matrix power |
| [Library Checker pow_of_matrix · Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | linear_algebra | `N ≤ 200`, `K ≤ 10¹⁸` |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 1106F · Lunar New Year and a Recursive Sequence](https://codeforces.com/problemset/problem/1106/F) | 2400 | [03.01](../01-gcd-and-extended-euclid/README.md), [03.08](../08-discrete-logarithm/README.md), [03.09](../09-primitive-roots/README.md) | exponents follow a linear recurrence mod `p − 1`; then solve `xᵉ ≡ m` with a discrete log |

## 8. Exercises

1. Write the transition matrix for `aₙ = 2aₙ₋₁ + 3aₙ₋₂ + 5`.
2. How many closed walks of length 3 start and end at a fixed vertex of a triangle (`K₃`)?
3. Estimate the cost of `n = 10¹⁸` for a recurrence of order `k = 100`.
4. Extend the Fibonacci matrix so that it also returns `Sₙ = F(0) + … + F(n)`.

<details>
<summary>Answers</summary>

1. State `(aₙ, aₙ₋₁, 1)`; `M = [[2, 3, 5], [1, 0, 0], [0, 0, 1]]`.
2. `(A³)[0][0] = 2` (the two directions around the triangle).
3. About 60 products of `100³ = 10⁶` multiplications, so `~1.2 · 10⁸` with squaring and the set bits — fine in C++.
4. State `(F(n), F(n−1), Sₙ₋₁)`, `M = [[1, 1, 0], [1, 0, 0], [1, 0, 1]]`; or use `Sₙ = F(n + 2) − 1`.

</details>

## References

- [cp-algorithms · Binary exponentiation (matrix section)](https://cp-algorithms.com/algebra/binary-exp.html)
- [USACO Guide · Matrix Exponentiation](https://usaco.guide/plat/matrix-expo)
