# 00.03 · Fast I/O and contest templates

> A correct `O(n log n)` solution can still get Time Limit Exceeded because it spends most of its time reading input.
> This topic explains why standard I/O is slow in each language, how a buffered reader works byte by byte, and gives a
> paste-ready contest template for C++, C# and Java.

---

## 1. Why the default I/O is slow

| Language | Slow default | Why | Fast alternative |
|---|---|---|---|
| C++ | `cin` / `cout` with default settings, `endl` | `cin` is synchronised with C `stdio`, `cin` is tied to `cout` (flush before every read), `endl` flushes | `ios::sync_with_stdio(false); cin.tie(nullptr);` and `'\n'` |
| C# | `Console.ReadLine()` + `Split` + `int.Parse`, `Console.WriteLine` per line | allocates a string per line and per token; console writes are auto-flushed | a byte-buffer reader over `Console.OpenStandardInput()` and a `StreamWriter` with `AutoFlush = false` |
| Java | `Scanner`, `System.out.println` | `Scanner` uses regular expressions per token; `System.out` flushes on every line | `DataInputStream` / custom byte reader, `PrintWriter(BufferedOutputStream)` |

A rough feel for `10⁶` integers on a typical judge: tuned C++ streams read them in tens of milliseconds, while a
`Scanner` can take close to a second. That difference alone decides problems with `n = 10⁶`.

## 2. How a buffered reader works

The reader asks the operating system for a **large chunk** (64 KiB) of bytes at once, then walks through the chunk
with an index. Every number is parsed by hand: skip bytes `≤ ' '`, read an optional `'-'`, then fold digits into the
value.

![fast reader trace](images/fast-reader-trace.svg)

```mermaid
flowchart LR
    A[stdin] -- "read(64 KiB)" --> B[byte buffer]
    B --> C{position == length?}
    C -- yes --> A
    C -- no --> D[skip whitespace]
    D --> E["optional '-'"]
    E --> F["value = value·10 − digit"]
    F --> G{next byte is a digit?}
    G -- yes --> F
    G -- no --> H["return negative ? value : −value"]
```

Why accumulate the value as a **negative** number? The negative range is one larger than the positive one:
`-9223372036854775808` has no positive 64-bit counterpart, so parsing it as positive and negating at the end would
overflow. Accumulating downwards and negating only positive numbers handles every 64-bit value.

## 3. The templates

The templates read `n` and `n` numbers and print their sum — replace `solve` with the problem. The test scripts run
each template on `3 / 1 2 3` and check that it prints `6`.

| Language | Template | Library reader | Tests |
|---|---|---|---|
| C++ | [`contest/main.cpp`](../../../cpp/contest/main.cpp) | [`fast_input.hpp`](../../../cpp/include/foundations/fast_input.hpp) | [`fast_input_test.cpp`](../../../cpp/tests/foundations/fast_input_test.cpp) |
| C# | [`contest/Program.cs`](../../../csharp/contest/Program.cs) | [`FastReader.cs`](../../../csharp/src/Algorithms/Foundations/FastReader.cs) | [`FastReaderTests.cs`](../../../csharp/tests/Algorithms.Tests/Foundations/FastReaderTests.cs) |
| Java | [`Main.java`](../../../java/src/main/java/Main.java) | [`FastReader.java`](../../../java/src/main/java/algorithms/foundations/FastReader.java) | [`FastReaderTest.java`](../../../java/src/test/java/algorithms/foundations/FastReaderTest.java) |

The template files are self-contained on purpose: a judge accepts a single file, so the reader is copied inside. The
library reader is the same algorithm with full error handling and is covered by unit tests (both 64-bit limits, mixed
whitespace including `\r\n`, and input much larger than the buffer).

### Language notes

- **C++**: `#include <bits/stdc++.h>` is a GCC-only convenience header — fine on judges, avoid it in production code.
  After `sync_with_stdio(false)` do not mix `cin` with `scanf` / `printf`.
- **C#**: wrap the writer in `using` (or call `Flush()`) — unflushed output is lost when `Main` returns. Judges use
  different .NET versions; primary constructors (`class Reader(Stream stream)`) need C# 12 / .NET 8.
- **Java**: the class must be called `Main` on most judges (Codeforces accepts any public class name) and must not
  declare a package. Call `out.flush()` at the end.

## 4. Multiple test cases

Most modern problems start with `t`, the number of test cases. Two rules:

1. Reset all state between tests, but only the part you used — clearing a `10⁶` array `t = 10⁴` times is `10¹⁰`
   operations. Allocate per test with the test's own `n`, or clear only indices you touched.
2. Read the **whole** input of a test even if you already know the answer, otherwise the next test reads leftovers.

## 5. When to use fast I/O

- Input or output larger than about `10⁵` numbers.
- Interactive problems need the **opposite**: flush after every query (`cout << endl`, `out.flush()`), otherwise the
  judge waits forever.
- Java and C# solutions in general — the defaults are much slower than in C++.

## 6. When not to (and what to do instead)

| Do not | Because | Instead |
|---|---|---|
| hand-roll a reader for 10 numbers | adds bugs, no gain | plain `cin`, `Console.ReadLine`, `BufferedReader` |
| use the byte reader for problems with arbitrary Unicode text | it treats input as single bytes | read lines with a `TextReader` / `BufferedReader` |
| use buffered output in interactive problems without flushing | the judge never sees your query | flush after every line |
| optimise I/O before checking complexity | `O(n²)` with fast I/O is still `O(n²)` | check the [constraints table](../01-complexity-analysis/README.md#3-from-constraints-to-the-target-complexity) first |

## 7. Pitfalls

- `cin >> s` reads a word, `getline(cin, s)` reads a line; mixing them leaves a `'\n'` behind.
- Printing a `double` with default formatting loses precision: use `fixed << setprecision(10)`, `ToString("F10")`,
  `String.format("%.10f")`. In C# set `CultureInfo.InvariantCulture`, otherwise some locales print a comma.
- `\r\n` line endings on Windows-generated tests: a reader that only skips `' '` and `'\n'` sees `'\r'` as a token.
- Output in C# through `Console.Out` with the default `AutoFlush = true` is slow even if you build the string yourself
  line by line.

## 8. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1070 · Permutations](https://cses.fi/problemset/task/1070) | Introductory Problems | print up to `10⁶` numbers |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [CSES 1071 · Number Spiral](https://cses.fi/problemset/task/1071) | Introductory Problems | [00.01](../01-complexity-analysis/README.md), [00.02](../02-integer-overflow-and-modular-basics/README.md) | `10⁵` queries, `O(1)` formula each, 64-bit |
| [CSES 1754 · Coin Piles](https://cses.fi/problemset/task/1754) | Introductory Problems | [00.01](../01-complexity-analysis/README.md) | `10⁵` queries, `O(1)` condition each |

## 9. Exercises

1. Extend the reader with `next_double()` that parses `-12.5e3`.
2. Write a fast **writer** that converts a `long` to bytes without `ToString` / `to_string`.
3. Time `Scanner` against the byte reader on `10⁶` random integers on your machine.

## References

- [USACO Guide · Input and Output](https://usaco.guide/general/input-output)
- [cppreference · `std::ios_base::sync_with_stdio`](https://en.cppreference.com/w/cpp/io/ios_base/sync_with_stdio)
