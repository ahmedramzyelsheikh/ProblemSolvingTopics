# Topic structure

Every topic lives in `topics/PP-phase/TT-topic/` and follows the same layout, so you always know where to look.

| Section | Content |
|---|---|
| summary | one quote block: what the technique solves |
| 1. The idea | intuition first, then the precise definition |
| How it works | step-by-step explanation with an **SVG trace** of a small example (`images/*.svg`) |
| workflow | a **Mermaid** diagram of the algorithm or of the decision process |
| complexity | time and memory, per operation where relevant |
| When to use | signals in the statement or the constraints that point to this technique |
| When not to | situations where it is wrong or too slow, and what to use instead |
| pitfalls | the bugs people actually make |
| implementation | links to the C++, C# and Java code and to their tests |
| practice problems | **pure** problems (this topic only) and **mix** problems (this topic + earlier topics), see below |
| exercises | with answers in a collapsed block where an answer is short |
| references | cp-algorithms, USACO Guide, CLRS chapters |

## Code layout

| Language | Library code | Tests | Build |
|---|---|---|---|
| C++ 20 | `cpp/include/<phase>/<topic>.hpp` (header-only, namespace `ps::<phase>`) | `cpp/tests/<phase>/*_test.cpp` (doctest) | CMake, `scripts/test-cpp.sh` |
| C# (.NET 10) | `csharp/src/Algorithms/<Phase>/*.cs` (namespace `ProblemSolving.Algorithms.<Phase>`) | `csharp/tests/Algorithms.Tests/<Phase>/*Tests.cs` (xUnit v3) | `scripts/test-csharp.sh` |
| Java 21 | `java/src/main/java/algorithms/<phase>/*.java` | `java/src/test/java/algorithms/<phase>/*Test.java` (JUnit 5) | Maven, `scripts/test-java.sh` |

Every algorithm is implemented in all three languages with the same behaviour and checked by tests that compare it
against a brute force on random inputs where that is possible.

## Diagrams

SVG traces are generated from code so they always match the algorithm:

- `tools/diagrams/lib.mjs` — drawing helpers (array traces, tables, line charts, primitives).
- `tools/diagrams/specs/<phase>*.mjs` — one file per phase or batch; most traces run the algorithm to produce their rows.
- `node tools/diagrams/build.mjs` regenerates every SVG. CI fails if a committed SVG differs from the generated one.

## Practice problems

Every topic ends with two tables, in the order you should solve them:

| Table | Rule |
|---|---|
| **Pure** | solvable with this topic alone |
| **Mix** | needs this topic **and** one or more earlier topics, named in the `Earlier topics` column |

A problem never appears under a topic if it needs a topic that comes **later** in the learning path; it waits until
that topic. What counts as known everywhere:

- inside Phase 0 the order is strict (00.01 → 00.04);
- from Phase 1 on, the Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's
  dynamic arrays, strings and hash maps / hash sets are assumed — the internals of hashing are studied later, but using
  a hash map is fine from the start;
- ordered sets, multisets and heaps count as their own topics and are not assumed before them.

The `Level` column comes from the sites themselves: the Codeforces rating, the LeetCode difficulty, the CSES section,
or the Library Checker category. [Library Checker](https://judge.yosupo.jp/) is used for standard algorithmic tasks
(64-bit factorisation, discrete logarithm, …) that contest sites rarely ask on their own.

`node tools/problems/check.mjs` verifies every problem link in every topic: the CSES title (problem list page), the
Codeforces name (`problemset.problems` API), the LeetCode number, title and premium flag (GraphQL API) and the
Library Checker title (`info.toml` in its GitHub repository). It fails on
any mismatch. `--fix` fills the `Level` column and `--tags` prints each problem's official tags for reviewing pure vs
mix. It needs network access, so it runs locally, not in CI.
