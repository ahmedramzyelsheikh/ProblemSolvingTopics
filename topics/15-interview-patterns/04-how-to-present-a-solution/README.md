# 15.04 · How to present a solution

> In an interview the solution is only half of what is graded; the other half is **how you got there**: whether you
> asked the right questions, explained a plan before coding, wrote readable code, and found your own bugs. A fixed
> routine — clarify, examples, approach, code, test, analyse — keeps you talking, keeps you on time, and turns a
> silent struggle into a visible thought process the interviewer can help with.

---

## 1. The idea

Follow the same six steps every time, out loud.

![timeline](images/timeline.svg)

**1 · Clarify (≈ 5 min).** Restate the problem in your own words, then ask about what the statement leaves open:

| Ask about | Examples |
|---|---|
| size and ranges | how large is `n`? can values be negative, zero, larger than 32 bits? |
| special inputs | can the input be empty? contain duplicates? is it sorted? |
| output | any valid answer or a specific one? indices or values? what if there is no answer? |
| constraints on the solution | may I modify the input? is extra memory allowed? one pass (stream)? |
| characters | ASCII letters only, or any Unicode? case-sensitive? |

**2 · Examples (≈ 3 min).** Write one normal example and one tricky one (an edge case from step 1) and agree on the
expected outputs. They become the tests of step 5.

**3 · Approach (≈ 10 min).** State the brute force and its complexity first — it proves you understand the problem and
is your fallback. Then look for the work it repeats and improve (the [pattern map](../01-leetcode-pattern-map/README.md)
helps). Say the final complexity and **get agreement before coding**: "I'd like to use a monotonic stack, `O(n)` time
and space — shall I code that?"

**4 · Code (≈ 15 min).** Narrate the intent, not the syntax ("now I pop every bar taller than the current one").
Use clear names and small helpers; if a detail is routine (parsing, a standard BFS), say so and write it quickly.

**5 · Test (≈ 7 min).** Trace the normal example through the code line by line, with the variables written down; then
run the edge cases from step 1 in your head. Fix bugs openly: "this fails for an empty array — I'll add a guard".

**6 · Analyse (≈ 5 min).** State time and space complexity of the code you wrote, and discuss follow-ups (streaming
input, very large data, concurrency) before the interviewer has to ask.

```mermaid
flowchart LR
    A["clarify"] --> B["examples"] --> C["approach + complexity"]
    C -- "interviewer agrees" --> D["code, narrating"]
    C -- "stuck" --> S["brute force, small cases, simpler variant"]
    S --> C
    D --> E["test: trace + edge cases"] --> F["analyse + follow-ups"]
```

**When stuck,** say what you are trying: solve a smaller case by hand, drop a constraint (sorted input? `n ≤ 20`?),
look at the brute force for repeated work, or go through the signals of the pattern map. A hint taken well counts in
your favour; ten silent minutes do not.

## 2. Complexity

| Interview length | Clarify + examples | Approach | Code | Test + analyse |
|---|---|---|---|---|
| 45 min, one problem | 5–8 min | 8–10 min | 15 min | 10 min |
| 45 min, two problems | 3 min each | 5 min each | 10 min each | 5 min each |
| 60 min | add the extra time to the approach and the follow-ups | | | |

If the code is not working with 10 minutes left, say which part is missing and finish the main path — a clear plan
with a gap is better than a half-written optimal solution.

## 3. When to use

| Setting | Use |
|---|---|
| live coding interviews (shared editor, whiteboard) | all six steps |
| phone screens | all six; describe structures in words since nothing is drawn |
| online assessments without an interviewer | steps 1, 3, 5 silently: read the constraints, pick the complexity, test edge cases |
| mock interviews and practice | all six, out loud, with a timer |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| system design rounds | the problem is open-ended, not a single algorithm | requirements, estimates, high-level design, then deep dives |
| debugging or code-review rounds | the code already exists | read and run it first, then form hypotheses |
| the interviewer wants to drive | following your script ignores them | adapt: answer the question asked, keep the steps as a checklist |

## 5. Pitfalls

- Coding immediately after reading: you may solve the wrong problem, and the interviewer cannot follow.
- Silent thinking for minutes: say what you are considering, even if you reject it.
- Skipping the brute force: without it, a failed optimal idea leaves nothing on the board.
- Not stating complexity, or stating it for a different version than the code.
- "Testing" by re-reading the code instead of tracing an example with concrete values.
- Arguing with a hint, or ignoring it; ask a question back if it is unclear.
- Unreadable code: one-letter names, deep nesting, everything in one function.

## 6. Implementation

There is no code in this topic. A template for the notes you keep in the shared editor while talking:

```text
// Problem: <restated in one line>
// Assumptions: n ≤ …, values …, empty input → …, output …
// Examples: <normal> → …, <edge> → …
// Brute force: … O(…)
// Plan: … O(…) time, O(…) space
// Edge cases to test: …
```

## 7. Practice problems

Practise the whole routine out loud with a 45-minute timer. Each problem has something the routine catches — an open
question in the statement, an edge case, or a follow-up.

| Problem | Level | What the routine catches |
|---|---|---|
| [LeetCode 9 · Palindrome Number](https://leetcode.com/problems/palindrome-number/) | Easy | clarify negatives; follow-up without converting to a string |
| [LeetCode 228 · Summary Ranges](https://leetcode.com/problems/summary-ranges/) | Easy | empty input, single values, the exact output format |
| [LeetCode 6 · Zigzag Conversion](https://leetcode.com/problems/zigzag-conversion/) | Medium | the example first; `numRows = 1` as an edge case |
| [LeetCode 8 · String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/) | Medium | a spec full of rules: signs, spaces, overflow clamping |
| [LeetCode 443 · String Compression](https://leetcode.com/problems/string-compression/) | Medium | the in-place constraint; counts of 10 or more |
| [LeetCode 31 · Next Permutation](https://leetcode.com/problems/next-permutation/) | Medium | derive the rule from examples; the last permutation wraps |
| [LeetCode 1041 · Robot Bounded In Circle](https://leetcode.com/problems/robot-bounded-in-circle/) | Medium | a claim that needs an argument, not only code |
| [LeetCode 68 · Text Justification](https://leetcode.com/problems/text-justification/) | Hard | long precise spec; split into helpers and test each |

## 8. Exercises

1. List clarifying questions for "merge two sorted arrays".
2. You presented an `O(n log n)` sort-based solution for "does the array contain a duplicate?" and the interviewer asks
   "can you do better?". What do you say?
3. Which edge cases would you test for binary search in a rotated sorted array?
4. Your code fails on the interviewer's example with 12 minutes left. What do you do?

<details>
<summary>Answers</summary>

1. Sizes, and can either be empty? Ascending or descending? Duplicates kept? Return a new array or merge in place
   (into a buffer at the end of the first one)? Integer ranges?
2. Ask what to optimise — time or memory. A hash set gives `O(n)` expected time but `O(n)` memory; sorting in
   place (if modifying the input is allowed) needs almost no extra memory. State the trade-off and let them choose.
3. Empty array, one element, not rotated at all, rotated by one, the target at either end, a missing target, and
   (if allowed) duplicates — where the `O(log n)` bound breaks.
4. Trace the failing example aloud with concrete values to find the first wrong variable, fix it, then re-run the
   example and one edge case. If time runs out, describe the remaining bug and its fix.

</details>

## References

- [Tech Interview Handbook · Coding interview techniques](https://www.techinterviewhandbook.org/coding-interview-techniques/)
- [Tech Interview Handbook · Coding interview cheatsheet](https://www.techinterviewhandbook.org/coding-interview-cheatsheet/)
