import { arrayTrace, color, line, path, svg, table, text } from '../lib.mjs';

const base = 'topics/09-dynamic-programming';

function monotonicQueuePicture() {
  const a = [1, -1, -2, 4, -7, 3, 2];
  const k = 2;
  const best = Array(a.length).fill(0);
  const window = [0];
  best[0] = a[0];
  const show = (upto) => a.map((_, i) => (i <= upto ? String(best[i]) : ''));
  const steps = [{ caption: 'i = 0', values: show(0), fills: { 0: color.greenFill }, note: [`best = ${best[0]}`, 'deque [0]'] }];
  for (let i = 1; i < a.length; i++) {
    while (window[0] < i - k) window.shift();
    const front = window[0];
    best[i] = a[i] + best[front];
    while (window.length && best[window[window.length - 1]] <= best[i]) window.pop();
    window.push(i);
    const fills = {};
    for (let j = Math.max(0, i - k); j < i; j++) fills[j] = color.blueFill;
    fills[i] = color.yellowFill;
    steps.push({ caption: `i = ${i}`, values: show(i), fills, note: [`best = ${a[i]} + best[${front}] = ${best[i]}`, `deque [${window.join(', ')}]`] });
  }
  return arrayTrace({
    title: 'Monotonic queue DP: best[i] = a[i] + max(best[i−k .. i−1])',
    subtitle: 'a = 1 −1 −2 4 −7 3 2, k = 2; the deque keeps indices with decreasing best values; its front is the window maximum',
    values: a.map(String),
    steps,
    captionWidth: 80,
    noteWidth: 300,
    legendItems: [
      { fill: color.blueFill, label: 'window i−k .. i−1' },
      { fill: color.yellowFill, label: 'computed now' },
    ],
  });
}

function hullPicture() {
  const lines = [[-3, 30], [-1, 18], [0, 12], [1, 4], [2, -2], [-2, 26]];
  const width = 940;
  const height = 420;
  const plot = { left: 70, right: 560, top: 80, bottom: 360 };
  const xMin = 0;
  const xMax = 12;
  const yMin = -5;
  const yMax = 32;
  const sx = (x) => plot.left + ((x - xMin) / (xMax - xMin)) * (plot.right - plot.left);
  const sy = (y) => plot.bottom - ((y - yMin) / (yMax - yMin)) * (plot.bottom - plot.top);
  const parts = [
    text(24, 28, 'Convex hull trick: the minimum of lines is a lower envelope', { size: 18, weight: 'bold' }),
    text(24, 52, 'dp[j] = min_i (m_i · x_j + b_i): each earlier state is a line, each query a vertical cut; only envelope lines matter', { size: 13, fill: color.muted }),
    line(plot.left, plot.bottom, plot.right, plot.bottom, { stroke: color.border }),
    line(plot.left, plot.top, plot.left, plot.bottom, { stroke: color.border }),
  ];
  const palette = [color.blue, color.purple, color.orange, color.red, color.muted, color.green];
  lines.forEach(([m, b], i) => {
    parts.push(line(sx(xMin), sy(m * xMin + b), sx(xMax), sy(m * xMax + b), { stroke: palette[i], strokeWidth: 1.2, dash: '5 4' }));
    parts.push(text(plot.right + 8, sy(Math.max(yMin, Math.min(yMax, m * xMax + b))) + 4, `${m}x ${b < 0 ? '−' : '+'} ${Math.abs(b)}`, { size: 11, monospace: true, fill: palette[i] }));
  });
  let d = '';
  for (let x = xMin; x <= xMax; x += 0.05) {
    const y = Math.min(...lines.map(([m, b]) => m * x + b));
    d += `${d ? 'L' : 'M'} ${sx(x).toFixed(1)} ${sy(y).toFixed(1)} `;
  }
  parts.push(path(d, { stroke: color.green, strokeWidth: 3.5 }));
  const qx = 7;
  const qy = Math.min(...lines.map(([m, b]) => m * qx + b));
  parts.push(line(sx(qx), plot.top, sx(qx), plot.bottom, { stroke: color.text, strokeWidth: 1, dash: '2 3' }));
  parts.push(text(sx(qx) + 6, sy(qy) - 8, `query x = ${qx}: ${qy}`, { size: 12, monospace: true, weight: 'bold' }));
  [
    'Li Chao tree: any order of lines',
    'and queries, O(log C) each',
    '',
    'monotone hull: slopes sorted and',
    'queries sorted → deque, O(1) amortised',
    '',
    'green = lower envelope',
  ].forEach((t, k) => parts.push(text(650, 110 + k * 22, t, { size: 13, fill: k === 6 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Convex hull trick');
}

function divideConquerTable() {
  const a = [2, 3, 1, 2, 2, 3, 4, 1];
  const n = a.length;
  const prefix = [0];
  for (const x of a) prefix.push(prefix[prefix.length - 1] + x);
  const cost = (i, j) => (prefix[j] - prefix[i]) ** 2;
  const previous = Array.from({ length: n + 1 }, (_, j) => cost(0, j));
  const rows = [];
  const solve = (lo, hi, optLo, optHi, depth) => {
    if (lo > hi) return;
    const mid = (lo + hi) >> 1;
    let best = Infinity;
    let split = optLo;
    for (let i = optLo; i <= Math.min(mid - 1, optHi); i++) {
      const c = previous[i] + cost(i, mid);
      if (c < best) {
        best = c;
        split = i;
      }
    }
    rows.push([`${'· '.repeat(depth)}[${lo}, ${hi}]`, String(mid), `[${optLo}, ${Math.min(mid - 1, optHi)}]`, String(split), String(best)]);
    solve(lo, mid - 1, optLo, split, depth + 1);
    solve(mid + 1, hi, split, optHi, depth + 1);
  };
  solve(2, n, 1, n - 1, 0);
  return table({
    title: 'Divide and conquer DP: second layer of "2 groups" on 2 3 1 2 2 3 4 1',
    subtitle: 'solve the middle j first; its best split bounds the left half from above and the right half from below',
    columns: ['j range', 'mid j', 'splits tried', 'best split', 'dp[2][j]'],
    columnWidths: [190, 90, 160, 120, 120],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[1] === String(n) ? color.greenFill : color.background])),
  });
}

function knuthTable() {
  const piles = [4, 1, 1, 4, 2];
  const n = piles.length;
  const prefix = [0];
  for (const x of piles) prefix.push(prefix[prefix.length - 1] + x);
  const cost = Array.from({ length: n }, () => Array(n).fill(0));
  const opt = Array.from({ length: n }, (_, i) => Array(n).fill(i));
  const rows = [];
  for (let len = 2; len <= n; len++) {
    for (let i = 0; i + len <= n; i++) {
      const j = i + len - 1;
      let best = Infinity;
      const from = opt[i][j - 1];
      const to = Math.min(j - 1, opt[i + 1][j]);
      for (let k = from; k <= to; k++) {
        const c = cost[i][k] + cost[k + 1][j];
        if (c < best) {
          best = c;
          opt[i][j] = k;
        }
      }
      cost[i][j] = best + prefix[j + 1] - prefix[i];
      rows.push([`[${i}, ${j}]`, `opt[${i}][${j - 1}] = ${from} .. opt[${i + 1}][${j}] = ${opt[i + 1][j]}`, `${to - from + 1} of ${j - i}`, String(opt[i][j]), String(cost[i][j])]);
    }
  }
  return table({
    title: 'Knuth optimisation: merging piles 4 1 1 4 2',
    subtitle: 'opt[i][j − 1] ≤ opt[i][j] ≤ opt[i + 1][j]; each diagonal scans O(n) splits in total, so O(n²) overall',
    columns: ['interval', 'search range for k', 'tried', 'opt', 'cost'],
    columnWidths: [100, 300, 100, 70, 80],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function aliensTable() {
  const a = [5, -2, 3, -10, 4, -1, 6];
  const k = 2;
  const solve = (penalty) => {
    let out = [0, 0];
    let inn = null;
    const better = (x, y) => x[0] > y[0] || (x[0] === y[0] && x[1] < y[1]);
    for (const x of a) {
      const start = [out[0] + x - penalty, out[1] + 1];
      const nextIn = inn && better([inn[0] + x, inn[1]], start) ? [inn[0] + x, inn[1]] : start;
      const nextOut = inn && better(inn, out) ? inn : out;
      inn = nextIn;
      out = nextOut;
    }
    return inn && better(inn, out) ? inn : out;
  };
  const rows = [];
  for (const penalty of [0, 1, 2, 3, 4, 6]) {
    const [value, count] = solve(penalty);
    rows.push([String(penalty), String(value), String(count), String(value + penalty * k), count <= k ? 'count ≤ 2' : 'too many']);
  }
  const fills = {};
  const first = rows.findIndex((r) => r[4] === 'count ≤ 2');
  fills[first] = color.greenFill;
  return table({
    title: 'Aliens trick (λ-optimisation): at most 2 subarrays of 5 −2 3 −10 4 −1 6',
    subtitle: 'charge λ per subarray, solve with no limit, find the smallest λ using ≤ k; answer = value + λ·k',
    columns: ['λ', 'best value − λ·count', 'count', 'value + λ·2', 'verdict'],
    columnWidths: [60, 220, 90, 140, 160],
    rows,
    rowFills: fills,
  });
}

function slopeTable() {
  const a = [3, 1, 2, 5, 4];
  const left = [];
  const right = [];
  let min = 0;
  const rows = [];
  const fmt = (xs, desc) => `{${[...xs].sort((p, q) => (desc ? q - p : p - q)).join(', ')}}`;
  for (const x of a) {
    const topL = left.length ? Math.max(...left) : -Infinity;
    min += Math.max(0, topL - x);
    left.push(x);
    const l = Math.max(...left);
    left.splice(left.indexOf(l), 1);
    right.push(l);
    const topR = right.length ? Math.min(...right) : Infinity;
    min += Math.max(0, x - topR);
    right.push(x);
    const r = Math.min(...right);
    right.splice(right.indexOf(r), 1);
    left.push(r);
    rows.push([`+ |x − ${x}|`, fmt(left, true), fmt(right, false), String(min)]);
    right.length = 0;
    rows.push(['prefix min', fmt(left, true), '{}', String(min)]);
  }
  return table({
    title: 'Slope trick: make 3 1 2 5 4 non-decreasing with minimum total change',
    subtitle: 'breakpoints in two heaps: L left of the minimum, R right of it; plus the minimum value',
    columns: ['operation', 'L (max-heap)', 'R (min-heap)', 'min f'],
    columnWidths: [160, 200, 170, 100],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

export default {
  [`${base}/14-monotonic-queue-dp/images/window.svg`]: monotonicQueuePicture(),
  [`${base}/15-convex-hull-trick/images/envelope.svg`]: hullPicture(),
  [`${base}/16-divide-and-conquer-dp/images/recursion.svg`]: divideConquerTable(),
  [`${base}/17-knuth-optimization/images/opt-ranges.svg`]: knuthTable(),
  [`${base}/18-aliens-trick/images/lambda-search.svg`]: aliensTable(),
  [`${base}/19-slope-trick/images/heaps.svg`]: slopeTable(),
};
