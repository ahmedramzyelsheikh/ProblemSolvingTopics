# Problem Solving Topics

A complete study path for algorithms and problem solving, from the first complexity estimate to ICPC-level data
structures — for competitive programming **and** coding interviews.

Every topic has:

- a deep explanation of the idea and why it works,
- **when to use it and when not to** (and what to use instead),
- Mermaid workflow diagrams and generated **SVG step-by-step traces**,
- complexity tables and pitfalls,
- tested implementations in **C++, C# and Java**,
- practice problems split into **pure** (this topic only) and **mix** (with earlier topics only), every link verified
  against CSES, Codeforces and LeetCode, plus exercises with answers.

Start with [how to study with this repo](docs/how-to-study.md). The layout of each topic is described in
[topic structure](docs/topic-structure.md).

## Learning path

```mermaid
flowchart LR
    P0[0 Foundations] --> P1[1 Core techniques]
    P1 --> P2[2 Linear data structures]
    P1 --> P3[3 Math]
    P2 --> P4[4 Trees, DSU, tries]
    P4 --> P5[5 Graphs I]
    P5 --> P6[6 Graphs II]
    P2 --> P7[7 Range queries]
    P6 --> P8[8 Advanced trees]
    P7 --> P8
    P1 --> P9[9 Dynamic programming]
    P3 --> P9
    P2 --> P10[10 Strings]
    P6 --> P11[11 Flows and matching]
    P3 --> P12[12 Geometry]
    P3 --> P13[13 Game theory]
    P8 --> P14[14 Advanced techniques]
    P9 --> P14
    P1 --> P15[15 Interview patterns]
```

| Phase | Topics | Status |
|---|---|---|
| [0 · Foundations](topics/00-foundations/README.md) | complexity analysis, integer overflow and modular basics, fast I/O and contest templates, stress testing | ✅ |
| [1 · Core techniques](topics/01-core-techniques/README.md) | ✅ sorting (comparison, counting, radix), ✅ binary search (on the answer, real values), ✅ ternary search, ✅ two pointers, ✅ sliding window and monotonic deque, ✅ prefix sums 1D/2D, ✅ difference arrays, ✅ coordinate compression, ✅ sweep line, ✅ greedy and exchange arguments, ✅ bit manipulation and submask enumeration, ✅ recursion and backtracking, ✅ meet in the middle | ✅ |
| [2 · Linear data structures](topics/02-linear-data-structures/README.md) | ✅ dynamic arrays, ✅ stacks and monotonic stack, ✅ queues and deques, ✅ linked lists and Floyd's cycle detection, ✅ hashing and anti-hash tests, ✅ heaps (top-k, two heaps, k-way merge) | ✅ |
| [3 · Math](topics/03-math/README.md) | ✅ divisibility, ✅ GCD and extended Euclid, ✅ sieves (Eratosthenes, linear, segmented), ✅ factorisation, ✅ binary exponentiation, ✅ modular inverse, ✅ Euler's totient, ✅ CRT, ✅ Miller–Rabin, ✅ Pollard's rho, ✅ discrete log (BSGS), ✅ primitive roots, ✅ Möbius and inclusion–exclusion, ✅ binomials and Lucas, ✅ Catalan and Stirling numbers, ✅ Burnside, ✅ probability and expected value, ✅ matrix exponentiation, ✅ Gaussian elimination and XOR basis, ✅ FFT and NTT | ✅ |
| [4 · Trees, DSU, tries](topics/04-trees-dsu-tries/README.md) | ✅ traversals, ✅ BST, ✅ diameter and centre, ✅ Euler tour, ✅ DSU (path compression, union by size), ✅ rollback, weighted and parity DSU, ✅ trie and binary trie for XOR | ✅ |
| [5 · Graphs I](topics/05-graph-traversal/README.md) | ✅ representations, ✅ BFS, ✅ DFS, ✅ 0-1 BFS, ✅ multi-source BFS, ✅ grids, ✅ topological sort, ✅ cycle detection, ✅ bipartite check, ✅ components | ✅ |
| [6 · Graphs II](topics/06-graph-algorithms/README.md) | ✅ Dijkstra, ✅ Bellman–Ford and negative cycles, ✅ Floyd–Warshall, ✅ Johnson, ✅ MST (Kruskal, Prim, Borůvka), ✅ SCC (Tarjan, Kosaraju), ✅ 2-SAT, ✅ bridges and articulation points, ✅ biconnected components, ✅ Euler paths, ✅ functional graphs | ✅ |
| [7 · Range queries](topics/07-range-queries/README.md) | ✅ sparse table, ✅ Fenwick tree (1D, 2D, range update), ✅ segment tree, ✅ lazy propagation, ✅ segment tree (persistent, dynamic, merging, beats), ✅ sqrt decomposition, ✅ Mo's algorithm (with updates), ✅ merge sort tree, ✅ wavelet tree, ✅ ordered sets | ✅ |
| [8 · Advanced trees](topics/08-advanced-trees/README.md) | ✅ LCA and binary lifting, ✅ Mo's algorithm on trees, ✅ rerooting DP, ✅ small-to-large merging, ✅ heavy-light decomposition, ✅ centroid decomposition, ✅ virtual tree, ✅ implicit treap, ✅ splay tree, ✅ link-cut tree | ✅ |
| [9 · Dynamic programming](topics/09-dynamic-programming/README.md) | ✅ state design, ✅ knapsack family, ✅ LIS, ✅ LCS and edit distance, ✅ grid, ✅ interval, ✅ bitmask, ✅ SOS, ✅ digit, ✅ tree, ✅ DAG, ✅ probability, ✅ broken profile; optimisations: ✅ monotonic queue, ✅ convex hull trick and Li Chao tree, ✅ divide and conquer, ✅ Knuth, ✅ Aliens (WQS), ✅ slope trick | ✅ |
| [10 · Strings](topics/10-strings/README.md) | ✅ polynomial hashing, ✅ prefix function (KMP), ✅ Z-function, ✅ Manacher, ✅ Aho–Corasick, ✅ suffix array and LCP, ✅ suffix automaton, ✅ palindromic tree, ✅ Lyndon factorisation, ✅ minimum rotation | ✅ |
| [11 · Flows and matching](topics/11-flows-and-matching/README.md) | ✅ Edmonds–Karp, ✅ Dinic, ✅ min cut, ✅ min-cost max-flow, ✅ Kuhn and Hopcroft–Karp, ✅ Hungarian algorithm, ✅ flows with demands, ✅ general matching (blossom) | ✅ |
| [12 · Geometry](topics/12-geometry/README.md) | ✅ vectors, ✅ cross and dot products, ✅ orientation, ✅ segment intersection, ✅ polygon area, ✅ point in polygon, ✅ convex hull, ✅ rotating calipers, ✅ closest pair, ✅ Pick's theorem, ✅ half-plane intersection, ✅ circles | ✅ |
| [13 · Game theory](topics/13-game-theory/README.md) | ✅ winning and losing states, ✅ Nim, ✅ Sprague–Grundy, ✅ misère games, ✅ minimax with alpha-beta pruning | ✅ |
| [14 · Advanced techniques](topics/14-advanced-techniques/README.md) | ✅ offline queries, ✅ CDQ divide and conquer, ✅ parallel binary search, ✅ bitset optimisation, ✅ randomised algorithms, ✅ interactive and constructive problems | ✅ |
| [15 · Interview patterns](topics/15-interview-patterns/README.md) | ✅ the LeetCode pattern map, ✅ Blind 75 / NeetCode 150 mapped to the topics above, ✅ LRU and LFU caches, ✅ how to present a solution | ⏳ |

## Repository layout

```
topics/PP-phase/TT-topic/   README.md + images/*.svg for every topic
cpp/                        header-only C++20 library, doctest tests, stress suites, contest template
csharp/                     .NET 10 library, xUnit v3 tests, contest template
java/                       Java 21 library, JUnit 5 tests, contest template (Main.java)
tools/diagrams/             SVG trace generator (Node.js)
scripts/                    test scripts per language, stress-test runner
docs/                       study method and topic structure
```

## Running the tests

| Language | Requirements | Command |
|---|---|---|
| C++ | g++ 13+ (or clang), CMake 3.24+ — on Windows use WSL | `bash scripts/test-cpp.sh` |
| C# | .NET 10 SDK | `bash scripts/test-csharp.sh` |
| Java | JDK 21, Maven 3.9 | `bash scripts/test-java.sh` |
| Diagrams | Node.js 20+ | `node tools/diagrams/build.mjs` |

GitHub Actions runs all four on every push.
