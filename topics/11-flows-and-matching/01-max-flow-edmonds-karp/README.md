# 11.01 · Max flow and Edmonds–Karp

> A flow network has a source, a sink and capacities on directed edges. A **flow** respects every capacity and is
> conserved at every other vertex; the **maximum flow** sends as much as possible. Ford–Fulkerson repeatedly pushes
> flow along an **augmenting path** in the residual network, where pushing back along a used edge undoes earlier
> decisions. Edmonds–Karp picks the shortest such path with BFS, which bounds the work by `O(V · E²)`.

---

## 1. The idea

**Residual network.** For an edge `u → v` with capacity `c` and flow `f`, the residual network has `u → v` with
capacity `c − f` (room left) and `v → u` with capacity `f` (flow that can be cancelled). Storing every edge next to its
reverse (ids `i` and `i ^ 1`) makes "push `x` along `i`" a two-line update.

**Augmenting path.** Any source → sink path with positive residual capacity everywhere; push its bottleneck. When no
path remains the flow is maximum:

> **Max-flow min-cut theorem.** The value of a maximum flow equals the capacity of a minimum `s–t` cut. When no
> augmenting path exists, the vertices reachable from `s` in the residual network form a cut whose edges are all
> saturated — its capacity equals the flow (11.03).

![augmenting paths](images/augmenting-paths.svg)

Here every augmenting path uses forward edges only. On other inputs a path walks an edge **backwards**, cancelling
flow that an earlier round sent the wrong way — that is what makes the greedy rounds correct (exercise 2 shows the
classic case).

**Why BFS.** With arbitrary paths, Ford–Fulkerson can need as many rounds as the flow value (and may not terminate
with irrational capacities). With shortest paths, the distance from `s` to every vertex never decreases, and each edge
can be the bottleneck only `O(V)` times — `O(VE)` rounds of `O(E)` each.

**Flow decomposition.** Any flow splits into at most `E` source → sink paths (plus cycles). Following positive-flow
edges from `s` always reaches `t` by conservation — that is how "print the routes" problems are answered.

```mermaid
flowchart TD
    A["flow = 0"] --> B["BFS from s in the residual network"]
    B --> C{"t reached?"}
    C -- yes --> D["bottleneck = min residual on the path"]
    D --> E["push it: forward edges +x, reverse edges −x"]
    E --> B
    C -- no --> F["maximum flow; reachable set = minimum cut"]
```

## 2. Complexity

| Algorithm | Time | Notes |
|---|---|---|
| Ford–Fulkerson (DFS paths) | `O(E · F)` (`F` = flow value) | fine when `F` is small, e.g. unit capacities |
| Edmonds–Karp (BFS paths) | `O(V · E²)` | independent of the capacities |
| Dinic | `O(V² · E)`, `O(E √V)` on unit networks | 11.02, the usual contest choice |
| flow decomposition | `O(E)` per path, `≤ E` paths | |

## 3. When to use

| Signal | Use |
|---|---|
| "maximum amount / throughput from A to B" with capacities | max flow |
| several sources or sinks | super source / super sink with edges of the right capacity |
| vertex capacities | split `v` into `v_in → v_out` with that capacity |
| "can every demand be served?" | max flow equals the total demand? |
| a small network or a small answer | Edmonds–Karp or Ford–Fulkerson is plenty |

## 4. When not to (and what to do instead)

| Situation | Problem | Instead |
|---|---|---|
| `V, E` in the thousands with large capacities | `O(VE²)` is slow | Dinic (11.02) |
| edges have costs | max flow ignores them | min-cost max-flow (11.04) |
| bipartite matching only | general flow is heavier | Kuhn / Hopcroft–Karp (11.05) |
| undirected single-path questions | flows are overkill | BFS / Dijkstra (05.02, 06.01) |

## 5. Pitfalls

- Forgetting the reverse edge, or giving it the same capacity as the forward edge (only undirected edges do that).
- An undirected edge of capacity `c`: two directed edges `c` each, or one pair whose reverse also has capacity `c`.
- `int` capacities summed over many edges overflow.
- Parallel edges and self-loops are legal; do not deduplicate them away.
- Reading "flow on an edge" from the residual value instead of `capacity − residual`.

## 6. Implementation

| Language | Code | Tests |
|---|---|---|
| C++ | [`flow_network.hpp`](../../../cpp/include/flows/flow_network.hpp), [`edmonds_karp.hpp`](../../../cpp/include/flows/edmonds_karp.hpp) | [`edmonds_karp_test.cpp`](../../../cpp/tests/flows/edmonds_karp_test.cpp) |
| C# | [`FlowNetwork.cs`](../../../csharp/src/Algorithms/Flows/FlowNetwork.cs), [`EdmondsKarp.cs`](../../../csharp/src/Algorithms/Flows/EdmondsKarp.cs) | [`EdmondsKarpTests.cs`](../../../csharp/tests/Algorithms.Tests/Flows/EdmondsKarpTests.cs) |
| Java | [`FlowNetwork.java`](../../../java/src/main/java/algorithms/flows/FlowNetwork.java), [`EdmondsKarp.java`](../../../java/src/main/java/algorithms/flows/EdmondsKarp.java) | [`EdmondsKarpTest.java`](../../../java/src/test/java/algorithms/flows/EdmondsKarpTest.java) |

Implemented: `FlowNetwork` (paired residual edges, used by the whole phase), `edmonds_karp` and `decompose_flow`.
Tests compare the flow value with a brute-force minimum cut over all vertex subsets, check capacity and conservation on
every edge, and check that the decomposed paths add up to the flow.

## 7. Practice problems

Solve in order. **Pure** problems need only this topic; **mix** problems also need the earlier topics named in the table — never a later one. Phase 0 skills (complexity estimates, 64-bit integers, fast I/O) and the standard library's arrays, strings and hash maps are assumed everywhere.

### Pure

| Problem | Level | Focus |
|---|---|---|
| [CSES 1694 · Download Speed](https://cses.fi/problemset/task/1694) | Graph Algorithms | max flow, parallel edges |
| [Codeforces 727D · T-shirts Distribution](https://codeforces.com/problemset/problem/727/D) | 1800 | people → sizes → sink, read the assignment |
| [Codeforces 546E · Soldier and Traveling](https://codeforces.com/problemset/problem/546/E) | 2100 | layered network, print the flow on every edge |

### Mix (with earlier topics)

| Problem | Level | Earlier topics | Focus |
|---|---|---|---|
| [Codeforces 653D · Delivery Bears](https://codeforces.com/problemset/problem/653/D) | 2200 | [01.02](../../01-core-techniques/02-binary-search/README.md) | binary search the load, capacities `⌊c / load⌋` |

## 8. Exercises

1. Run the diagram's three rounds yourself. Which edges are saturated at the end?
2. Give a network where Ford–Fulkerson with bad path choices needs `2 · 10⁹` rounds.
3. How do you model "vertex `v` can be used by at most 3 units of flow"?
4. Why does the reachable set in the final residual network give a cut of the same capacity as the flow?

<details>
<summary>Answers</summary>

1. `a → c` (12/12), `d → c` (7/7), `d → t` (4/4) — exactly the cut out of `S = {s, a, b, d}`.
2. `s → a`, `s → b`, `a → t`, `b → t` with capacity `10⁹` and `a → b` with capacity 1; alternating the paths
   `s a b t` and `s b a t` adds 1 per round.
3. Split `v` into `v_in` and `v_out` with an edge `v_in → v_out` of capacity 3; incoming edges go to `v_in`, outgoing
   leave from `v_out`.
4. Every edge from `S` to outside is saturated (otherwise its head would be reachable) and every edge into `S` carries
   0 flow (otherwise its reverse would make the tail reachable); so the net flow across the cut is its capacity.

</details>

## References

- [cp-algorithms · Maximum flow - Ford-Fulkerson and Edmonds-Karp](https://cp-algorithms.com/graph/edmonds_karp.html)
- [USACO Guide · Maximum Flow](https://usaco.guide/adv/max-flow)
- CLRS, chapter 26 · Maximum Flow
