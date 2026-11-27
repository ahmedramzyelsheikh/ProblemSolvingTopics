import { arrayTrace, circle, color, path, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/09-dynamic-programming';

function grid(parts, x0, y0, size, values, options = {}) {
  const { fills = {}, rowLabels = [], columnLabels = [], bold = new Set() } = options;
  values.forEach((row, r) => {
    row.forEach((value, c) => {
      const key = `${r},${c}`;
      parts.push(rect(x0 + c * size, y0 + r * size, size, size, { fill: fills[key] ?? color.background, radius: 0 }));
      parts.push(text(x0 + c * size + size / 2, y0 + r * size + size / 2 + 1, String(value), { anchor: 'middle', size: 13, monospace: true, weight: bold.has(key) ? 'bold' : 'normal' }));
    });
  });
  rowLabels.forEach((label, r) => parts.push(text(x0 - 12, y0 + r * size + size / 2 + 1, label, { anchor: 'middle', size: 13, monospace: true, weight: 'bold', fill: color.muted })));
  columnLabels.forEach((label, c) => parts.push(text(x0 + c * size + size / 2, y0 - 12, label, { anchor: 'middle', size: 13, monospace: true, weight: 'bold', fill: color.muted })));
}

function coinsPicture() {
  const coins = [2, 3, 5];
  const target = 9;
  const best = Array(target + 1).fill(Infinity);
  const ordered = Array(target + 1).fill(0);
  const combos = Array(target + 1).fill(0);
  best[0] = 0;
  ordered[0] = 1;
  combos[0] = 1;
  for (let s = 1; s <= target; s++) {
    for (const c of coins) {
      if (c <= s) {
        best[s] = Math.min(best[s], best[s - c] + 1);
        ordered[s] += ordered[s - c];
      }
    }
  }
  for (const c of coins) for (let s = c; s <= target; s++) combos[s] += combos[s - c];
  const show = (arr) => arr.map((x) => (x === Infinity ? '∞' : String(x)));
  const last = { [target]: color.greenFill };
  return arrayTrace({
    title: 'One state, three questions: coins {2, 3, 5}, sums 0..9',
    subtitle: 'state = "the sum s"; the transition looks at s − c for every coin c; only the loop order and the combining operator change',
    values: show(best),
    steps: [
      { caption: 'min coins', values: show(best), fills: last, note: ['best[s] = min(best[s − c] + 1)', 'loop s outer, coins inner'] },
      { caption: 'ordered ways', values: show(ordered), fills: last, note: ['ways[s] = Σ ways[s − c]', '2+3+2+2 ≠ 2+2+3+2'] },
      { caption: 'combinations', values: show(combos), fills: last, note: ['coins outer, s inner', 'each multiset counted once'] },
    ],
    captionWidth: 130,
    noteWidth: 300,
  });
}

function knapsackPicture() {
  const weights = [4, 8, 5, 3];
  const values = [5, 12, 8, 1];
  const cap = 10;
  let best = Array(cap + 1).fill(0);
  const steps = [{ caption: 'no items', values: best.map(String), note: 'best[c] = 0' }];
  weights.forEach((w, i) => {
    const next = best.slice();
    for (let c = cap; c >= w; c--) next[c] = Math.max(next[c], best[c - w] + values[i]);
    const fills = {};
    next.forEach((x, c) => {
      if (x !== best[c]) fills[c] = color.yellowFill;
    });
    steps.push({ caption: `+ item ${i} (w${w}, v${values[i]})`, values: next.map(String), fills, note: `best[c] = max(best[c], best[c − ${w}] + ${values[i]})` });
    best = next;
  });
  steps[steps.length - 1].fills = { ...steps[steps.length - 1].fills, [cap]: color.greenFill };
  return arrayTrace({
    title: '0/1 knapsack: one row per item, capacities from high to low',
    subtitle: 'iterating c downwards reuses one array without taking an item twice; yellow = improved by the new item',
    values: best.map(String),
    steps,
    captionWidth: 170,
    noteWidth: 330,
    legendItems: [
      { fill: color.yellowFill, label: 'changed by this item' },
      { fill: color.greenFill, label: 'answer best[10] = 13 (items 0 and 2)' },
    ],
  });
}

function lisPicture() {
  const a = [3, 1, 4, 1, 5, 9, 2, 6];
  const tails = [];
  const steps = [];
  for (const x of a) {
    let lo = 0;
    let hi = tails.length;
    while (lo < hi) {
      const mid = (lo + hi) >> 1;
      if (tails[mid] < x) lo = mid + 1;
      else hi = mid;
    }
    const action = lo === tails.length ? `append ${x}` : `tails[${lo}] = ${x} (was ${tails[lo]})`;
    tails[lo] = x;
    const shown = Array(a.length).fill('');
    tails.forEach((t, i) => {
      shown[i] = String(t);
    });
    steps.push({ caption: `read ${x}`, values: shown, fills: { [lo]: color.yellowFill }, note: action });
  }
  steps[steps.length - 1].noteColor = color.green;
  steps[steps.length - 1].note = [steps[steps.length - 1].note, `length = ${tails.length}`];
  return arrayTrace({
    title: 'LIS in O(n log n): tails[k] = smallest end of an increasing run of length k + 1',
    subtitle: 'a = 3 1 4 1 5 9 2 6; binary search the first tail ≥ x and replace it (strict); the array stays sorted',
    values: Array(a.length).fill(''),
    steps,
    captionWidth: 100,
    noteWidth: 290,
  });
}

function lcsPicture() {
  const a = 'AGGTAB';
  const b = 'GXTXAYB';
  const n = a.length;
  const m = b.length;
  const best = Array.from({ length: n + 1 }, () => Array(m + 1).fill(0));
  for (let i = 1; i <= n; i++) for (let j = 1; j <= m; j++) best[i][j] = a[i - 1] === b[j - 1] ? best[i - 1][j - 1] + 1 : Math.max(best[i - 1][j], best[i][j - 1]);
  const fills = {};
  const bold = new Set();
  for (let i = n, j = m; i > 0 && j > 0;) {
    if (a[i - 1] === b[j - 1]) {
      fills[`${i},${j}`] = color.greenFill;
      bold.add(`${i},${j}`);
      i--;
      j--;
    } else {
      fills[`${i},${j}`] = color.yellowFill;
      if (best[i - 1][j] >= best[i][j - 1]) i--;
      else j--;
    }
  }
  const size = 40;
  const width = 860;
  const height = 420;
  const parts = [
    text(24, 28, 'LCS table: best[i][j] = LCS of the first i and first j characters', { size: 18, weight: 'bold' }),
    text(24, 52, 'match → diagonal + 1, otherwise max(up, left); walking back from the corner spells the subsequence (green = matched)', { size: 13, fill: color.muted }),
  ];
  grid(parts, 80, 100, size, best, { fills, bold, rowLabels: ['∅', ...a], columnLabels: ['∅', ...b] });
  const notes = [
    `a = ${a}, b = ${b}`,
    `LCS length = best[${n}][${m}] = ${best[n][m]}`,
    'backtrack: equal characters → go diagonal',
    'otherwise move to the larger neighbour',
    'result read backwards: GTAB',
    '',
    'edit distance uses the same table shape:',
    'd[i][j] = min(d[i−1][j] + 1, d[i][j−1] + 1,',
    '              d[i−1][j−1] + (a_i ≠ b_j))',
  ];
  notes.forEach((line, k) => parts.push(text(450, 120 + k * 24, line, { size: 13, monospace: true, fill: k === 1 || k === 4 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'LCS table');
}

function gridPathsPicture() {
  const g = ['....', '.*..', '...*', '*...'];
  const rows = g.length;
  const cols = g[0].length;
  const ways = Array.from({ length: rows }, () => Array(cols).fill(0));
  for (let r = 0; r < rows; r++) {
    for (let c = 0; c < cols; c++) {
      if (g[r][c] === '*') continue;
      if (r === 0 && c === 0) ways[r][c] = 1;
      else ways[r][c] = (r > 0 ? ways[r - 1][c] : 0) + (c > 0 ? ways[r][c - 1] : 0);
    }
  }
  const values = ways.map((row, r) => row.map((x, c) => (g[r][c] === '*' ? '*' : String(x))));
  const fills = {};
  g.forEach((row, r) => [...row].forEach((ch, c) => {
    if (ch === '*') fills[`${r},${c}`] = color.redFill;
  }));
  fills[`${rows - 1},${cols - 1}`] = color.greenFill;
  fills['0,0'] = color.blueFill;
  const size = 56;
  const width = 760;
  const height = 360;
  const parts = [
    text(24, 28, 'Grid paths: ways[r][c] = ways[r − 1][c] + ways[r][c − 1]', { size: 18, weight: 'bold' }),
    text(24, 52, 'moves go right or down, so cells are filled row by row; a trap (*) holds 0 ways', { size: 13, fill: color.muted }),
  ];
  grid(parts, 60, 90, size, values, { fills });
  [
    'start (0, 0) = 1 way',
    'every other cell: from above + from the left',
    'traps contribute nothing',
    `answer = ways[${rows - 1}][${cols - 1}] = ${ways[rows - 1][cols - 1]}`,
    '',
    'one row of memory is enough:',
    'ways[c] += ways[c − 1] scanning left to right',
  ].forEach((line, k) => parts.push(text(330, 110 + k * 26, line, { size: 13, monospace: true, fill: k === 3 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Grid paths');
}

function intervalPicture() {
  const dims = [10, 30, 5, 60, 10];
  const n = dims.length - 1;
  const cost = Array.from({ length: n }, () => Array(n).fill(0));
  const split = Array.from({ length: n }, () => Array(n).fill(-1));
  for (let len = 2; len <= n; len++) {
    for (let i = 0; i + len <= n; i++) {
      const j = i + len - 1;
      cost[i][j] = Infinity;
      for (let k = i; k < j; k++) {
        const v = cost[i][k] + cost[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1];
        if (v < cost[i][j]) {
          cost[i][j] = v;
          split[i][j] = k;
        }
      }
    }
  }
  const render = (i, j) => (i === j ? `A${i + 1}` : `(${render(i, split[i][j])}${render(split[i][j] + 1, j)})`);
  const rows = [];
  for (let len = 1; len <= n; len++) {
    for (let i = 0; i + len <= n; i++) {
      const j = i + len - 1;
      rows.push([`[${i + 1}, ${j + 1}]`, String(len), len === 1 ? '0' : String(cost[i][j]), len === 1 ? '—' : `k = ${split[i][j] + 1}`, render(i, j)]);
    }
  }
  const fills = {};
  rows.forEach((row, r) => {
    if (row[0] === `[1, ${n}]`) fills[r] = color.greenFill;
  });
  return table({
    title: 'Interval DP: matrix chain, dims 10, 30, 5, 60, 10',
    subtitle: 'cost[i][j] = min over split k of cost[i][k] + cost[k+1][j] + d(i−1)·d(k)·d(j); fill by increasing length',
    columns: ['interval', 'length', 'cost', 'best split', 'order'],
    columnWidths: [110, 80, 100, 120, 220],
    rows,
    rowFills: fills,
  });
}

function dagPicture() {
  const arcs = [[0, 1, 2], [0, 2, 1], [1, 3, 4], [2, 3, 2], [2, 4, 5], [3, 5, 3], [4, 5, 1], [1, 4, 1]];
  const n = 6;
  const best = Array(n).fill(-Infinity);
  const parent = Array(n).fill(-1);
  best[0] = 0;
  for (let v = 0; v < n; v++) {
    if (best[v] === -Infinity) continue;
    for (const [a, b, w] of arcs) {
      if (a === v && best[v] + w > best[b]) {
        best[b] = best[v] + w;
        parent[b] = v;
      }
    }
  }
  const onPath = new Set();
  for (let v = n - 1; v !== -1; v = parent[v]) onPath.add(v);
  const width = 860;
  const height = 350;
  const x = (v) => 80 + v * 140;
  const y = 180;
  const parts = [
    text(24, 28, 'DP on a DAG: process vertices in topological order', { size: 18, weight: 'bold' }),
    text(24, 52, 'every arc u → v is relaxed after u is final; longest path from 0 (labels under each vertex); green = the best route to 5', { size: 13, fill: color.muted }),
  ];
  for (const [a, b, w] of arcs) {
    const x1 = x(a);
    const x2 = x(b);
    const span = b - a;
    const good = onPath.has(a) && onPath.has(b) && parent[b] === a;
    const stroke = { stroke: good ? color.green : color.muted, strokeWidth: good ? 3 : 1.5 };
    const label = { anchor: 'middle', size: 12, monospace: true, weight: 'bold', fill: good ? color.green : color.muted };
    if (span === 1) {
      parts.push(path(`M ${x1 + 18} ${y} L ${x2 - 18} ${y}`, stroke));
      parts.push(text((x1 + x2) / 2, y - 8, String(w), label));
      continue;
    }
    const up = span > 2 || a % 2 === 0;
    const lift = span > 2 ? 150 : 90;
    const sign = up ? -1 : 1;
    parts.push(path(`M ${x1} ${y + sign * 18} Q ${(x1 + x2) / 2} ${y + sign * (18 + lift)} ${x2} ${y + sign * 18}`, stroke));
    parts.push(text((x1 + x2) / 2, y + sign * (18 + lift / 2) + (up ? -6 : 14), String(w), label));
  }
  for (let v = 0; v < n; v++) {
    parts.push(circle(x(v), y, 18, { fill: onPath.has(v) ? color.greenFill : color.background, stroke: onPath.has(v) ? color.green : color.border, strokeWidth: 2 }));
    parts.push(text(x(v), y + 1, String(v), { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
    parts.push(text(x(v), y + 112, `best = ${best[v]}`, { anchor: 'middle', size: 12, monospace: true }));
  }
  parts.push(text(24, 330, `order 0 1 2 3 4 5; best[5] = ${best[5]} via ${[...onPath].reverse().join(' → ')}; counting paths uses the same order with + instead of max`, { size: 13, fill: color.text }));
  return svg(width, height, parts.join('\n'), 'DAG DP');
}

export default {
  [`${base}/01-state-design/images/coin-states.svg`]: coinsPicture(),
  [`${base}/02-knapsack/images/rows.svg`]: knapsackPicture(),
  [`${base}/03-longest-increasing-subsequence/images/tails.svg`]: lisPicture(),
  [`${base}/04-lcs-and-edit-distance/images/table.svg`]: lcsPicture(),
  [`${base}/05-grid-dp/images/paths.svg`]: gridPathsPicture(),
  [`${base}/06-interval-dp/images/matrix-chain.svg`]: intervalPicture(),
  [`${base}/07-dag-dp/images/topological-order.svg`]: dagPicture(),
};
