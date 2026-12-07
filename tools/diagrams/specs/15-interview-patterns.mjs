import { color, line, rect, svg, table, text } from '../lib.mjs';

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

function cacheStructures() {
  const parts = [];
  const node = (x, y, w, h, label, fill = color.background) => {
    parts.push(rect(x, y, w, h, { fill }));
    parts.push(text(x + w / 2, y + h / 2 + 1, label, { anchor: 'middle', monospace: true }));
  };

  // LRU: hash map cells above a doubly linked list ordered by recency.
  parts.push(text(24, 30, 'LRU cache: hash map + doubly linked list', { size: 16, weight: 'bold' }));
  parts.push(text(24, 52, 'the list is ordered by recency; the map finds any node in O(1), so moving or evicting it is O(1) too', { size: 12, fill: color.muted }));
  const lru = [['7', '70'], ['3', '30'], ['9', '90'], ['4', '40']];
  const x0 = 200;
  const step = 150;
  const w = 110;
  parts.push(text(24, 96, 'hash map', { size: 13, fill: color.muted }));
  parts.push(text(24, 172, 'list: MRU → LRU', { size: 13, fill: color.muted }));
  lru.forEach(([k, v], i) => {
    const x = x0 + i * step;
    node(x, 80, w, 32, 'key ' + k, color.grayFill);
    parts.push(line(x + w / 2, 112, x + w / 2, 147, { stroke: color.blue, arrow: 'arrow-blue' }));
    node(x, 150, w, 44, k + ' : ' + v, i === lru.length - 1 ? color.redFill : color.blueFill);
    if (i + 1 < lru.length) {
      parts.push(line(x + w, 165, x + step - 2, 165, { arrow: 'arrow' }));
      parts.push(line(x + step, 180, x + w + 2, 180, { arrow: 'arrow' }));
    }
  });
  parts.push(text(x0 + 3 * step + w + 14, 172, '← evicted first', { size: 12, fill: color.red }));
  parts.push(text(24, 226, 'get(k): map → node, splice it to the front.   put(k, v): update and splice, or drop the back node (and its key) and add k at the front.', { size: 12, fill: color.muted }));
  parts.push(line(16, 252, 984, 252, { stroke: color.border, strokeWidth: 1 }));

  // LFU: one recency list per frequency, plus the minimum frequency.
  parts.push(text(24, 282, 'LFU cache: frequency buckets + the minimum frequency', { size: 16, weight: 'bold' }));
  parts.push(text(24, 304, 'each bucket lists its keys from the most to the least recently used; every use moves a key to the next bucket', { size: 12, fill: color.muted }));
  const buckets = [['f = 1', [['8', '80'], ['5', '50']]], ['f = 2', [['2', '20']]], ['f = 3', [['6', '60'], ['1', '10']]]];
  buckets.forEach(([label, keys], r) => {
    const y = 330 + r * 54;
    node(110, y, 80, 40, label, color.grayFill);
    keys.forEach(([k, v], j) => {
      const x = 230 + j * 110;
      parts.push(line(j === 0 ? 190 : x - 30, y + 20, x - 2, y + 20, { arrow: 'arrow' }));
      node(x, y, 80, 40, k + ' : ' + v, r === 0 && j === keys.length - 1 ? color.redFill : color.blueFill);
    });
    if (r === 0) parts.push(text(230 + keys.length * 110 - 16, y + 21, '← evicted first', { size: 12, fill: color.red }));
  });
  parts.push(text(24, 351, 'min', { size: 13, weight: 'bold', fill: color.blue }));
  parts.push(line(56, 350, 106, 350, { stroke: color.blue, arrow: 'arrow-blue' }));
  const notes = [
    'get(5): 5 leaves f = 1 for the front of f = 2;',
    'f = 1 still holds 8, so min stays 1.',
    'put(new key) when full: evict the back of bucket min,',
    'then insert the key with f = 1 and set min = 1.',
  ];
  notes.forEach((n, i) => parts.push(text(600, 340 + i * 24 + (i >= 2 ? 16 : 0), n, { size: 12, fill: color.muted })));
  return svg(1000, 500, parts.join('\n'), 'LRU and LFU cache structures');
}

function interviewTimeline() {
  const parts = [];
  parts.push(text(24, 30, 'A 45-minute coding interview', { size: 16, weight: 'bold' }));
  parts.push(text(24, 52, 'minutes; talk through every phase — a working, tested simple solution beats an unfinished optimal one', { size: 12, fill: color.muted }));
  const phases = [
    ['clarify', 0, 5, color.purpleFill, ['inputs, ranges,', 'edge cases']],
    ['examples', 5, 9, color.purpleFill, ['normal', '+ tricky']],
    ['approach', 9, 18, color.yellowFill, ['brute force + cost,', 'then improve; agree']],
    ['code', 18, 33, color.blueFill, ['narrate, small', 'helpers, clear names']],
    ['test', 33, 40, color.greenFill, ['trace an example,', 'then edge cases']],
    ['analyse', 40, 45, color.grayFill, ['time, space,', 'follow-ups']],
  ];
  const x0 = 40;
  const scale = 20;
  const y = 90;
  for (const [name, from, to, fill, notes] of phases) {
    const x = x0 + from * scale;
    const w = (to - from) * scale;
    parts.push(rect(x, y, w, 44, { fill, radius: 0 }));
    parts.push(text(x + w / 2, y + 23, name, { anchor: 'middle', weight: 'bold', size: w < 70 ? 12 : 14 }));
    parts.push(line(x, y + 44, x, y + 56, { stroke: color.muted, strokeWidth: 1 }));
    parts.push(text(x, y + 68, String(from), { anchor: 'middle', size: 11, fill: color.muted, monospace: true }));
    notes.forEach((n, i) => parts.push(text(x + w / 2, y + 96 + i * 18, n, { anchor: 'middle', size: 12, fill: color.muted })));
  }
  parts.push(line(x0 + 45 * scale, y + 44, x0 + 45 * scale, y + 56, { stroke: color.muted, strokeWidth: 1 }));
  parts.push(text(x0 + 45 * scale, y + 68, '45', { anchor: 'middle', size: 11, fill: color.muted, monospace: true }));
  return svg(980, 240, parts.join('\n'), 'Phases of a coding interview');
}

export default {
  [`${base}/01-leetcode-pattern-map/images/signals.svg`]: patternDecisionTable(),
  [`${base}/02-blind-75-and-neetcode-150/images/categories.svg`]: blindCategories(),
  [`${base}/03-lru-and-lfu-caches/images/structures.svg`]: cacheStructures(),
  [`${base}/04-how-to-present-a-solution/images/timeline.svg`]: interviewTimeline(),
};
