# Phase 11 · Flows and matching

Phase 6 found the best path; this phase pushes as much as possible through a whole network at once. It starts with
augmenting paths and the max-flow min-cut theorem, makes them fast with Dinic's blocking flows, adds costs and lower
bounds, and turns to matchings: bipartite (Kuhn, Hopcroft–Karp), weighted bipartite (the Hungarian algorithm) and
general graphs (Edmonds' blossoms). Most of the skill is in the **modelling**: turning "assign", "choose a subset",
"disjoint paths" or "schedule" into a network.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Max flow and Edmonds–Karp](01-max-flow-edmonds-karp/README.md) | residual networks, augmenting paths, `O(VE²)` max flow, decomposing a flow into paths |
| 02 | [Dinic's algorithm](02-dinic/README.md) | level graphs and blocking flows; `O(E√V)` on unit networks; disjoint paths |
| 03 | [Minimum cut](03-min-cut/README.md) | max-flow min-cut, recovering the cut, vertex cuts, project selection (max closure) |
| 04 | [Min-cost max-flow](04-min-cost-max-flow/README.md) | successive shortest paths with potentials; transport and assignment with costs |
| 05 | [Bipartite matching](05-bipartite-matching/README.md) | Kuhn and Hopcroft–Karp; König's theorem: vertex cover and independent set |
| 06 | [Hungarian algorithm](06-hungarian-algorithm/README.md) | minimum-cost perfect assignment in `O(n²m)` with potentials |
| 07 | [Flows with demands](07-flows-with-demands/README.md) | lower bounds on edges: feasible circulations, feasible and maximum flows |
| 08 | [General matching](08-general-matching/README.md) | Edmonds' blossom algorithm for maximum matching in any graph |

| Problem shape | Model | Topic |
|---|---|---|
| "how much can be sent from A to B?" | max flow | 11.01, 11.02 |
| "fewest edges / vertices to remove to disconnect" | min cut (vertex split for vertices) | 11.03 |
| "choose projects with prerequisites to maximise profit" | max closure = min cut | 11.03 |
| "assign workers to jobs" | bipartite matching / Hungarian / MCMF | 11.05, 11.06, 11.04 |
| "`k` disjoint paths of minimum total length" | min-cost flow | 11.04 |
| "every edge carries between `l` and `r`" | flow with demands | 11.07 |
| pairs in a non-bipartite graph | blossom | 11.08 |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
