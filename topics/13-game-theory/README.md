# Phase 13 · Game theory

Two players, perfect information, no luck: who wins with best play, and how? This phase starts from the basic
classification of positions into winning and losing ones (including games that can cycle), solves Nim exactly with
XOR, turns every impartial game into a Nim heap with the Sprague–Grundy theorem, handles the misère twist where the
last move loses, and ends with minimax and alpha-beta pruning for games where the two players' moves or scores differ.

| # | Topic | You will be able to |
|---|---|---|
| 01 | [Winning and losing states](01-winning-and-losing-states/README.md) | classify positions by backward induction; draws in cyclic games by retrograde analysis |
| 02 | [Nim](02-nim/README.md) | XOR of the heaps decides the winner; find a winning move; staircase and bounded variants |
| 03 | [Sprague–Grundy theorem](03-sprague-grundy/README.md) | Grundy numbers with `mex`, sums of independent games as XOR |
| 04 | [Misère games](04-misere-games/README.md) | last move loses: misère Nim and how to analyse other misère games |
| 05 | [Minimax and alpha-beta pruning](05-minimax-alpha-beta/README.md) | score-maximising games, game trees, pruning without changing the answer |

| Kind of game | Tool |
|---|---|
| one position, small state space | win/lose DP over states (13.01) |
| positions can repeat (cycles) | retrograde analysis with draws (13.01) |
| several independent piles of sticks | Nim XOR (13.02) |
| independent sub-games of any impartial game | Grundy numbers + XOR (13.03) |
| the player who moves last loses | misère analysis (13.04) |
| scores instead of win/lose, or different moves per player | minimax / interval DP (13.05, 09.06) |

Every topic ends with **pure** practice problems (this topic only) and **mix** problems that combine it with earlier
topics — see [topic structure](../../docs/topic-structure.md#practice-problems).
