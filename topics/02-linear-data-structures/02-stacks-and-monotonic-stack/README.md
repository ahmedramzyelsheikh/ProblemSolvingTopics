# 02.02 · Stacks and the monotonic stack

> A stack only lets you touch its top: push, pop, peek, all `O(1)`. That restriction is exactly what nested structures
> need — brackets, function calls, expressions, undo histories. Keep the stack **sorted** and it becomes the monotonic
> stack, which answers "next greater element" and "largest rectangle" questions for every index in one `O(n)` pass.

---

## 1. The idea

Last in, first out. Typical uses:

| Use | What is on the stack |
|---|---|
| matching brackets | the open brackets not closed yet |
| evaluating expressions | operands (postfix evaluation) and operators (infix → postfix) |
| DFS / recursion without recursion | the vertices / frames still to finish (phase 5) |
| undo, browser history | previous states |
| "nearest element to the left/right with a property" | candidates in sorted order — the **monotonic stack** |

Library types: C++ `std::stack` or simply `std::vector` with `push_back`/`pop_back`; C# `Stack<T>`; Java `ArrayDeque`
(`push`/`pop`) — avoid the legacy synchronised `java.util.Stack`.

## 2. Expressions

**Postfix (reverse Polish) evaluation.** Read tokens left to right: push numbers; on an operator pop `b`, then `a`, and
push `a op b`. The order matters for `−` and `/`.

**Infix → postfix (Dijkstra's shunting-yard).** Output numbers immediately. For an operator, first pop to the output
every operator on the stack with **higher or equal** precedence (equal because `+ − * /` are left-associative), then push
it. `(` is pushed, `)` pops until the matching `(`. At the end, pop everything. The implementation also rejects
malformed input (two operands in a row, a missing operand, unbalanced parentheses).

```mermaid
flowchart LR
    T[next token] --> N{number?}
    N -- yes --> O[output it]
    N -- no --> P{"( ?"}
    P -- yes --> S[push]
    P -- no --> C{") ?"}
    C -- yes --> D["pop to output until '('"]
    C -- no --> E["pop operators with ≥ precedence,<br/>then push this operator"]
```

## 3. The monotonic stack

To find, for every index, the **next greater element** to its right: scan left to right and keep a stack of indices
whose answer is still unknown. Their values are non-increasing from bottom to top (a bigger value would already have
answered them). When `a[i]` arrives, every index on top with a smaller value has found its answer: `i`. Pop them, then
push `i`. Each index is pushed and popped once: `O(n)` total.

![next greater](images/next-greater.svg)

| Variant | Stack order | Pop while |
|---|---|---|
| next greater to the right | decreasing values | `a[top] < a[i]` |
| next smaller to the right | increasing values | `a[top] > a[i]` |
| previous greater / smaller to the left | same stack: after popping, the top is the answer for `i` | — |
| equal elements | decide `<` vs `≤` to break ties consistently | — |

**Largest rectangle in a histogram.** Keep bars in increasing height order. When a bar is popped because a lower bar
arrives at `i`, its rectangle extends from just after the new top of the stack to `i − 1`: width `i − top − 1`. A
sentinel bar of height 0 at the end pops everything.

![histogram](images/histogram.svg)

**Contribution technique.** `Σ min(subarray)` over all subarrays: element `a[i]` is the minimum of
`left[i] · right[i]` subarrays, where `left` and `right` count how far it extends before a smaller element. Use `>` on
one side and `≥` on the other so equal values are counted exactly once.

**Min stack.** Store `(value, minimum so far)` pairs; the minimum of the whole stack is the second field of the top.

## 4. Complexity

| Operation | Cost |
|---|---|
| push / pop / top | `O(1)` (amortised for array-backed stacks) |
| next greater / smaller for all indices | `O(n)` |
| largest rectangle, sum of subarray minimums | `O(n)` |
| infix → postfix, evaluation | `O(length)` |

## 5. When to use

| Signal | Use |
|---|---|
| nested / matching structure: brackets, tags, function calls | stack |
| "next / previous greater / smaller element" for every index | monotonic stack |
| "span", "days until warmer", "visible people" | monotonic stack |
| areas bounded by the minimum of a range (histogram, maximal rectangle) | monotonic stack |
| "for every subarray, its min / max" summed or counted | contribution technique |
| evaluate an expression with precedence | shunting-yard + postfix evaluation |

## 6. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| need the oldest element first | a stack gives the newest | queue (02.03) |
| min / max of a **sliding** window | elements leave from the other end | monotonic deque (01.05) |
| min / max of arbitrary ranges `[l, r]` | a stack only answers "nearest" questions | sparse table / segment tree (phase 7) |
| deep recursion replaced by a stack but the logic needs "post-order" work | easy to get wrong | push a marker or a state field with each frame |
| unary minus, functions, right-associative `^` in expressions | the basic shunting-yard ignores them | extend precedence/associativity rules, or a recursive-descent parser |

## 7. Pitfalls

- Popping from an empty stack — check before `pop` / `top` (C++ `pop` on an empty vector is undefined behaviour).
- Storing values instead of indices in the monotonic stack when you need positions or widths.
- `<` vs `≤` with equal elements: double counting in contribution sums, or wrong spans.
- In postfix evaluation popping `a` before `b`, which reverses `−` and `/`.
- Forgetting the final sentinel in the histogram algorithm, so bars left on the stack are never measured.

## 8. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`stack.hpp`](../../../cpp/include/linear_ds/stack.hpp) | [`stack_test.cpp`](../../../cpp/tests/linear_ds/stack_test.cpp) |
| C# | [`Stacks.cs`](../../../csharp/src/Algorithms/LinearDataStructures/Stacks.cs) | [`StacksTests.cs`](../../../csharp/tests/Algorithms.Tests/LinearDataStructures/StacksTests.cs) |
| Java | [`Stacks.java`](../../../java/src/main/java/algorithms/lineards/Stacks.java) | [`StacksTest.java`](../../../java/src/test/java/algorithms/lineards/StacksTest.java) |

Implemented: `balanced_brackets`, `next_greater_index`, `largest_rectangle`, `sum_of_subarray_minimums`, `evaluate_rpn`,
`to_postfix` (shunting-yard with error checks), `evaluate_infix`, `MinStack`. The monotonic-stack functions are compared
with `O(n²)` brute force on 300 random arrays each; the min stack with a scan after every one of 5000 operations.

## 9. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [LeetCode 20 · Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) | Easy | matching brackets |
| [LeetCode 155 · Min Stack](https://leetcode.com/problems/min-stack/) | Medium | store the minimum with each value |
| [LeetCode 150 · Evaluate Reverse Polish Notation](https://leetcode.com/problems/evaluate-reverse-polish-notation/) | Medium | postfix evaluation |
| [LeetCode 71 · Simplify Path](https://leetcode.com/problems/simplify-path/) | Medium | stack of directories |
| [LeetCode 735 · Asteroid Collision](https://leetcode.com/problems/asteroid-collision/) | Medium | resolve collisions against the top |
| [LeetCode 394 · Decode String](https://leetcode.com/problems/decode-string/) | Medium | nested repetition |
| [LeetCode 739 · Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) | Medium | next greater element |
| [LeetCode 496 · Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/) | Easy | next greater + hash map |
| [LeetCode 503 · Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/) | Medium | circular array: scan twice |
| [CSES 1645 · Nearest Smaller Values](https://cses.fi/problemset/task/1645) | Sorting and Searching | previous smaller element |
| [LeetCode 84 · Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/) | Hard | monotonic stack widths |
| [CSES 1142 · Advertisement](https://cses.fi/problemset/task/1142) | Additional Problems I | same as the histogram |
| [LeetCode 907 · Sum of Subarray Minimums](https://leetcode.com/problems/sum-of-subarray-minimums/) | Medium | contribution technique |
| [LeetCode 227 · Basic Calculator II](https://leetcode.com/problems/basic-calculator-ii/) | Medium | precedence without parentheses |
| [LeetCode 224 · Basic Calculator](https://leetcode.com/problems/basic-calculator/) | Hard | parentheses and unary minus |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [LeetCode 85 · Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/) | Hard | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | running column heights, histogram per row |
| [LeetCode 1856 · Maximum Subarray Min-Product](https://leetcode.com/problems/maximum-subarray-min-product/) | Medium | [01.06](../../01-core-techniques/06-prefix-sums-and-difference-arrays/README.md) | prefix sums + previous / next smaller |
| [LeetCode 402 · Remove K Digits](https://leetcode.com/problems/remove-k-digits/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | greedy with an increasing stack |
| [LeetCode 316 · Remove Duplicate Letters](https://leetcode.com/problems/remove-duplicate-letters/) | Medium | [01.09](../../01-core-techniques/09-greedy/README.md) | greedy stack with last occurrences |

## 10. Exercises

1. For every index, find the previous **greater or equal** element and the next **strictly greater** element in one pass.
2. Count the "visible pairs" in a row of people: `i < j` see each other if everybody between them is shorter than both.
3. Implement a queue with two stacks (preview of 02.03) and prove the amortised bound.
4. Extend the shunting-yard implementation with a right-associative power operator `^`.

<details>
<summary>Answers</summary>

1. Keep a decreasing stack; when `i` pops `j` (because `a[j] < a[i]`), `i` is the next strictly greater of `j`; after
   popping, the top (if any) is the previous greater-or-equal of `i`.
2. Monotonic decreasing stack; each popped person sees `i`, plus the person left on top after popping (careful with equal
   heights: count runs of equal values).
3. See [02.03](../03-queues-and-deques/README.md): each element is pushed and popped from each stack once.
4. For a right-associative operator, pop only operators with **strictly** higher precedence before pushing it.

</details>

## References

- [cp-algorithms · Stack modification (minimum stack)](https://cp-algorithms.com/data_structures/stack_queue_modification.html)
- [USACO Guide · Stacks](https://usaco.guide/gold/stacks)
- Dijkstra, *Algol 60 translation* (the shunting-yard algorithm, 1961)
