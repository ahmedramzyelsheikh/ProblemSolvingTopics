import { color, table } from '../lib.mjs';

const base = 'topics/15-interview-patterns';

function patternDecisionTable() {
  const rows = [
    ['n ≤ 20', 'O(2ⁿ · n)', 'backtracking, bitmask DP', '01.11, 09.08'],
    ['n ≤ 500', 'O(n³)', 'interval DP, Floyd–Warshall', '09.06, 06.03'],
    ['n ≤ 5 000', 'O(n²)', 'two-sequence DP, all pairs', '09.04, 09.01'],
    ['n ≤ 2 · 10⁵', 'O(n log n)', 'sort, heap, binary search, ordered map', '01.01, 02.06, 01.02'],
    ['n ≤ 10⁶ +', 'O(n)', 'two pointers, window, hashing, prefix sums, mono stack', '01.04–01.06, 02.02, 02.05'],
    ['sorted input', '—', 'two pointers, binary search', '01.04, 01.02'],
    ['"k largest / closest / most frequent"', '—', 'heap of size k, quickselect', '02.06, 14.05'],
    ['contiguous subarray / substring', '—', 'sliding window, prefix sums + hash map', '01.05, 01.06'],
    ['"all combinations / permutations"', '—', 'backtracking', '01.11'],
    ['dependencies / ordering', '—', 'topological sort', '05.06'],
    ['connectivity under merges', '—', 'union-find', '04.05'],
    ['fewest steps, unweighted grid / graph', '—', 'BFS (multi-source)', '05.02, 05.04'],
    ['min / max / count ways over choices', '—', 'dynamic programming', '09.01–09.08'],
    ['next greater / smaller element', '—', 'monotonic stack', '02.02'],
    ['prefix lookups on words', '—', 'trie', '04.07'],
  ];
  return table({
    title: 'From the statement to the pattern',
    subtitle: 'first the constraints decide the complexity you may afford, then the wording points to the pattern',
    columns: ['signal', 'target', 'patterns', 'topics'],
    columnWidths: [330, 110, 450, 240],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, i < 5 ? color.blueFill : color.background])),
  });
}

export default {
  [`${base}/01-leetcode-pattern-map/images/signals.svg`]: patternDecisionTable(),
};
