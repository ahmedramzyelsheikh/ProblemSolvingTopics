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
| classic problems | CSES, Codeforces, AtCoder and LeetCode links with what each one practises |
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
- `tools/diagrams/specs/<phase>.mjs` — one file per phase; most traces run the algorithm to produce their rows.
- `node tools/diagrams/build.mjs` regenerates every SVG. CI fails if a committed SVG differs from the generated one.
