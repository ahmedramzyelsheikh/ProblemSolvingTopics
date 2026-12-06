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

function blindCategories() {
  const rows = [
    ['array', '10', 'hashing, prefix sums, binary search, two pointers', '02.05, 01.06, 01.02, 01.04, 09.01'],
    ['binary', '5', 'bit tricks', '01.10'],
    ['dynamic programming', '11', '1D, knapsack, LIS, LCS, grid', '09.01–09.05'],
    ['graph', '8', 'DFS / BFS, grids, topological sort, union-find', '05.03, 05.04, 05.06, 04.05'],
    ['interval', '5', 'sort and sweep, greedy by end', '01.08, 01.09'],
    ['linked list', '6', 'pointer manipulation, fast and slow pointers', '02.04'],
    ['matrix', '4', 'in-place index arithmetic, grid backtracking', '02.01, 01.11'],
    ['string', '10', 'sliding window, counting, stack, palindromes', '01.05, 02.05, 02.02, 10.04'],
    ['tree', '14', 'recursion, BFS by levels, BST order, tries', '04.01, 04.02, 04.07'],
    ['heap', '3', 'top-k, two heaps, k-way merge', '02.06'],
  ];
  return table({
    title: 'Blind 75 by category',
    subtitle: 'where each category is taught in this repository (Merge k Sorted Lists counts in two categories)',
    columns: ['category', 'problems', 'ideas', 'topics'],
    columnWidths: [200, 100, 430, 300],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, i % 2 ? color.background : color.blueFill])),
  });
}

export default {
  [`${base}/01-leetcode-pattern-map/images/signals.svg`]: patternDecisionTable(),
  [`${base}/02-blind-75-and-neetcode-150/images/categories.svg`]: blindCategories(),
};
