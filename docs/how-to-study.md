# How to study with this repo

## The loop for every topic

```mermaid
flowchart LR
    A[Read the README<br/>idea + diagrams] --> B[Trace the SVG example<br/>by hand on paper]
    B --> C[Read the template code<br/>in your main language]
    C --> D[Re-implement it<br/>from memory]
    D --> E[Run the repo tests<br/>against your version]
    E --> F[Solve the classic problems<br/>in order]
    F --> G[Exercises]
    G --> H[After 1 week:<br/>solve one problem again<br/>without notes]
```

1. **Understand before coding.** Read sections 1–3 of the topic README, then trace the SVG example yourself with the
   same input. If you cannot predict the next row of the trace, re-read the idea.
2. **Know when to use it and when not.** Every README has both tables. Recognising the technique from the statement
   is half of the problem.
3. **Re-implement from memory.** Reading a template is not the same as being able to write it in a contest. Close the
   file, write it, then compare.
4. **Solve the problems in the table in order.** They go from the direct application to variations.
5. **Stress test your own solutions** (topic 00.04) whenever a submission fails.
6. **Spaced repetition.** Revisit each topic after a week and after a month with one problem you have not solved yet.

## Daily routine that works

| Time | Activity |
|---|---|
| 30 min | theory of one topic (README + trace) |
| 60–90 min | 2–3 problems from that topic |
| 15 min | upsolve: read the editorial of a problem you failed and re-implement it |
| weekly | one virtual contest on Codeforces or AtCoder to practise choosing the technique under time pressure |

## Where to practise

| Site | Best for |
|---|---|
| [CSES Problem Set](https://cses.fi/problemset/) | the canonical list of standard techniques, short statements |
| [Codeforces](https://codeforces.com/problemset) | contests, ratings, huge archive filtered by tag and difficulty |
| [AtCoder](https://atcoder.jp/) | clean problems; ABC for basics, ARC/AGC for thinking |
| [LeetCode](https://leetcode.com/problemset/) | interview patterns and company-style questions |
| [USACO Guide](https://usaco.guide/) | structured curriculum with explanations |
| [cp-algorithms](https://cp-algorithms.com/) | the reference for algorithm details and proofs |

## Reading a problem

1. Read the whole statement, including input and output format and the notes.
2. Write down the limits: `n`, the number of tests, value ranges, time and memory limits.
3. Pick the target complexity from the [constraints table](../topics/00-foundations/01-complexity-analysis/README.md#3-from-constraints-to-the-target-complexity).
4. Solve the samples by hand. Invent one more small example and solve it too.
5. Think of the brute force first. Then ask what work it repeats.
6. Check the edge cases before submitting: `n = 1`, all equal, all negative, maximum values, empty answer.
