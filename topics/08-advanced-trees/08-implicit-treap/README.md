# 08.08 · Implicit treap

> A treap is a binary search tree by key and a heap by random priority, so its expected depth is `O(log n)`. Drop the
> key: let a node's position be "how many nodes are to its left", computed from subtree sizes. Now `split(t, k)` cuts a
> **sequence** after `k` elements and `merge` glues two sequences, both in `O(log n)` expected — so insert, erase,
> cut-and-paste, reverse a range and range add / sum on an array that changes shape all cost `O(log n)`.

---

## 1. The idea

```
split(t, k):                                  first k elements → left, the rest → right
    push(t)
    if size(t.left) ≥ k: (a, b) = split(t.left, k); t.left = b; pull(t); return (a, t)
    else: (a, b) = split(t.right, k − size(t.left) − 1); t.right = a; pull(t); return (t, b)

merge(a, b):                                   every element of a before every element of b
    if priority(a) > priority(b): push(a); a.right = merge(a.right, b); pull(a); return a
    else: push(b); b.left = merge(a, b.left); pull(b); return b
```

![reverse](images/reverse.svg)

**Range operations.** Split into `A | B | C`, apply to the root of `B`, merge back. Lazy tags live in nodes:

| Tag | Apply to a node | Push to children |
|---|---|---|
| reverse | swap the children, flip the flag | flip both children's flags |
| add `d` | `value += d`, `sum += d · size` | add `d` to both children |

`pull` recomputes `size` and `sum`. Because priorities are random, the shape is a random BST whatever the operations.

```mermaid
flowchart TD
    A["array that is cut, pasted, reversed, inserted into"] --> B["implicit key = subtree size"]
    B --> C["split by count / merge in order"]
    C --> D["A | B | C around [l, r)"]
    D --> E["tag the root of B: reverse, add, assign"]
    E --> F["merge back: O(log n) expected"]
```

## 2. Complexity

| Operation | Expected time |
|---|---|
| split, merge | `O(log n)` |
| insert / erase at a position | `O(log n)` |
| range reverse / add / sum | `O(log n)` |
| build from an array | `O(n log n)` by inserts (`O(n)` with a stack) |

## 3. When to use

| Signal | Use |
|---|---|
| move a block of the array elsewhere, reverse a block | implicit treap |
| insert into the middle of a sequence many times | implicit treap |
| range queries on a sequence whose order changes | treap with aggregates and tags |
| need an ordered multiset with split/merge by value | (explicit) treap |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| positions never change, only values | heavy constant | segment tree / lazy tree (07.03, 07.04) |
| only inserts at the ends | — | deque (02.03) |
| deterministic worst-case bounds required | randomised | splay tree (08.09, amortised) or a balanced BST |
| few operations on a huge array | — | rope by blocks: sqrt decomposition (07.05) |

## 5. Pitfalls

- Forgetting `push` before reading or changing children (in `split`, `merge` and traversals).
- Using the same seed per test with adversarial input; seed from time or a random device.
- `pull` after every change of children, or sizes become wrong.
- Recursion depth is `O(log n)` expected, but a bad generator (e.g. `rand()` with 15 bits) gives long chains.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`implicit_treap.hpp`](../../../cpp/include/advanced_trees/implicit_treap.hpp) | [`implicit_treap_test.cpp`](../../../cpp/tests/advanced_trees/implicit_treap_test.cpp) |
| C# | [`ImplicitTreap.cs`](../../../csharp/src/Algorithms/AdvancedTrees/ImplicitTreap.cs) | [`ImplicitTreapTests.cs`](../../../csharp/tests/Algorithms.Tests/AdvancedTrees/ImplicitTreapTests.cs) |
| Java | [`ImplicitTreap.java`](../../../java/src/main/java/algorithms/advancedtrees/ImplicitTreap.java) | [`ImplicitTreapTest.java`](../../../java/src/test/java/algorithms/advancedtrees/ImplicitTreapTest.java) |

Implemented: `ImplicitTreap` with `insert`, `erase`, `get`, range `reverse`, range `add`, range `sum` and an iterative
in-order `to_vector`, over a node pool. Tests run random mixes of every operation against a plain array.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 2072 · Cut and Paste](https://cses.fi/problemset/task/2072) | Advanced Techniques | move a substring to the end |
| [CSES 2073 · Substring Reversals](https://cses.fi/problemset/task/2073) | Advanced Techniques | reverse tags |
| [CSES 2074 · Reversals and Sums](https://cses.fi/problemset/task/2074) | Advanced Techniques | reverse + sum aggregate |
| [Codeforces 863D · Yet Another Array Queries Problem](https://codeforces.com/problemset/problem/863/D) | 1800 | cyclic shifts as cut and paste |
| [Codeforces 702F · T-Shirts](https://codeforces.com/problemset/problem/702/F) | 2800 | treap by value with lazy add, split and merge |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Library Checker dynamic_sequence_range_affine_range_sum · Dynamic Sequence Range Affine Range Sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) | data_structure | [03.04](../../03-math/04-binary-exponentiation-and-modular-inverse/README.md), [07.04](../../07-range-queries/04-lazy-propagation/README.md) | affine tags composed modulo a prime, plus reversals |

## 8. Exercises

1. In `split`, why is the recursive count `k − size(t.left) − 1` on the right?
2. Reverse `[1, 4)` of `a b c d e` and then add 1 to `[0, 2)`: which tags end up where after the splits and merges?
3. Why does a treap stay balanced without rotations or rebalancing rules?
4. How would you support "assign `x` on `[l, r)`" together with "add"?

<details>
<summary>Answers</summary>

1. The left subtree (`size(t.left)` elements) and `t` itself (one element) go to the left part.
2. The middle part `b c d` gets `reversed = 1` at its root and is merged back (`a d c b e` after pushes). The add splits
   out the first two elements `a, d` and puts `lazy = 1` on their root; tags are pushed whenever a later split or
   traversal passes through.
3. Its shape equals the BST built by inserting keys in decreasing priority order, a random order, whose expected depth
   is `O(log n)`.
4. Keep `(assign?, add)` per node: an assignment overrides the pending add; an add after an assignment is added to the
   assigned value — the same composition as lazy propagation (07.04).

</details>

## References

- [cp-algorithms · Treap (Cartesian tree)](https://cp-algorithms.com/data_structures/treap.html)
- [USACO Guide · Treaps](https://usaco.guide/adv/treaps)
- [Wikipedia · Treap](https://en.wikipedia.org/wiki/Treap)
