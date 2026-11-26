import { arrayTrace, cells, color, legend, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/07-range-queries';
const values = [5, 2, 8, 1, 9, 3, 7, 4];

function sparseTablePicture() {
  const levels = [values];
  for (let k = 1; 1 << k <= values.length; k++) {
    const prev = levels[k - 1];
    const half = 1 << (k - 1);
    levels.push(prev.slice(0, values.length - (1 << k) + 1).map((x, i) => Math.min(x, prev[i + half])));
  }
  const left = 1;
  const right = 7;
  const k = Math.floor(Math.log2(right - left));
  const steps = levels.map((row, level) => {
    const padded = values.map((_, i) => (i < row.length ? String(row[i]) : ''));
    const fills = {};
    const strokes = {};
    if (level === k) {
      fills[left] = color.greenFill;
      fills[right - (1 << k)] = color.blueFill;
      strokes[left] = color.green;
      strokes[right - (1 << k)] = color.blue;
    }
    return {
      caption: `k = ${level} (len ${1 << level})`,
      values: padded,
      fills,
      strokes,
      note: level === 0 ? 'the array itself' : `min of a[i .. i + ${(1 << level) - 1}]`,
    };
  });
  steps.push({
    caption: `query [${left}, ${right})`,
    values: values.map(String),
    fills: Object.fromEntries(values.map((_, i) => [i, i >= left && i < right ? (i < left + (1 << k) && i >= right - (1 << k) ? color.yellowFill : i < left + (1 << k) ? color.greenFill : color.blueFill) : color.background])),
    note: [`k = ⌊log₂ ${right - left}⌋ = ${k}`, `min(t[${k}][${left}], t[${k}][${right - (1 << k)}]) = ${Math.min(levels[k][left], levels[k][right - (1 << k)])}`],
    noteColor: color.green,
  });
  return arrayTrace({
    title: 'Sparse table for range minimum: O(n log n) build, O(1) query',
    subtitle: 'level k stores the minimum of every window of length 2ᵏ; a query covers [l, r) with two overlapping windows',
    values: values.map(String),
    steps,
    captionWidth: 150,
    noteWidth: 360,
    legendItems: [
      { fill: color.greenFill, label: 'window from l' },
      { fill: color.blueFill, label: 'window ending at r' },
      { fill: color.yellowFill, label: 'overlap (harmless for min)' },
    ],
  });
}

function fenwickPicture() {
  const n = 8;
  const a = values;
  const tree = Array(n + 1).fill(0);
  for (let i = 1; i <= n; i++) for (let j = i; j <= n; j += j & -j) tree[j] += a[i - 1];
  const width = 860;
  const height = 420;
  const cell = 70;
  const x0 = 110;
  const parts = [
    text(24, 28, 'Fenwick tree: tree[i] stores the sum of (i − lowbit(i), i]', { size: 18, weight: 'bold' }),
    text(24, 52, 'prefix sum walks down by i −= lowbit(i); an update walks up by i += lowbit(i); both touch O(log n) cells', { size: 13, fill: color.muted }),
  ];
  parts.push(text(24, 98, 'a (1-based)', { size: 12, weight: 'bold' }));
  parts.push(cells(x0, 80, a.map(String), { width: cell, height: 34 }));
  for (let i = 1; i <= n; i++) parts.push(text(x0 + (i - 1) * cell + cell / 2, 128, String(i), { anchor: 'middle', size: 11, monospace: true, fill: color.muted }));
  const queryPath = [7, 6, 4];
  const updatePath = [3, 4, 8];
  for (let i = 1; i <= n; i++) {
    const low = i & -i;
    const level = Math.log2(low);
    const y = 150 + level * 46;
    const xStart = x0 + (i - low) * cell + 4;
    const w = low * cell - 8;
    const inQuery = queryPath.includes(i);
    const inUpdate = updatePath.includes(i);
    const fill = inQuery && inUpdate ? color.yellowFill : inQuery ? color.greenFill : inUpdate ? color.blueFill : color.grayFill;
    parts.push(rect(xStart, y, w, 32, { fill, stroke: inQuery ? color.green : inUpdate ? color.blue : color.border, strokeWidth: inQuery || inUpdate ? 2 : 1 }));
    parts.push(text(xStart + w / 2, y + 17, low === 1 ? `t${i}=${tree[i]}` : `tree[${i}] = ${tree[i]}`, { anchor: 'middle', size: 12, monospace: true }));
  }
  parts.push(text(24, 370, `prefix_sum(7) = tree[7] + tree[6] + tree[4] = ${tree[7]} + ${tree[6]} + ${tree[4]} = ${tree[7] + tree[6] + tree[4]}`, { size: 13, monospace: true, fill: color.green }));
  parts.push(text(24, 394, 'add(3, Δ) updates tree[3], tree[4], tree[8]', { size: 13, monospace: true, fill: color.blue }));
  return svg(width, height, parts.join('\n'), 'Fenwick tree');
}

function segmentTreePicture() {
  const n = 8;
  const tree = Array(2 * n).fill(0);
  for (let i = 0; i < n; i++) tree[n + i] = values[i];
  for (let i = n - 1; i >= 1; i--) tree[i] = tree[2 * i] + tree[2 * i + 1];
  const used = new Set();
  for (let l = n + 2, r = n + 7; l < r; l >>= 1, r >>= 1) {
    if (l & 1) used.add(l++);
    if (r & 1) used.add(--r);
  }
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Segment tree over 8 values: query [2, 7) uses O(log n) nodes', { size: 18, weight: 'bold' }),
    text(24, 52, 'node i has children 2i and 2i + 1; leaves sit at n + i; the green nodes exactly cover positions 2..6', { size: 13, fill: color.muted }),
  ];
  const position = (i) => {
    const depth = Math.floor(Math.log2(i));
    const first = 1 << depth;
    const count = first;
    const slot = i - first;
    const span = 760 / count;
    return [50 + span * slot + span / 2, 90 + depth * 72];
  };
  for (let i = 2; i < 2 * n; i++) {
    const [x1, y1] = position(Math.floor(i / 2));
    const [x2, y2] = position(i);
    parts.push(line(x1, y1 + 16, x2, y2 - 16, { stroke: color.border }));
  }
  for (let i = 1; i < 2 * n; i++) {
    const [x, y] = position(i);
    const depth = Math.floor(Math.log2(i));
    const lo = (i - (1 << depth)) * (n >> depth);
    const hi = lo + (n >> depth);
    const on = used.has(i);
    parts.push(rect(x - 34, y - 16, 68, 32, { fill: on ? color.greenFill : color.background, stroke: on ? color.green : color.border, strokeWidth: on ? 2.5 : 1 }));
    parts.push(text(x, y - 3, String(tree[i]), { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
    parts.push(text(x, y + 10, `[${lo},${hi})`, { anchor: 'middle', size: 10, monospace: true, fill: color.muted }));
  }
  const total = [...used].reduce((s, i) => s + tree[i], 0);
  parts.push(text(24, 380, `sum[2, 7) = ${[...used].sort((a, b) => a - b).map((i) => tree[i]).join(' + ')} = ${total}`, { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Segment tree query');
}

function lazyTable() {
  const rows = [
    ['range_add(1, 7, +5)', 'covering nodes get tag add = 5, sum += 5 · length', 'O(log n) tagged nodes'],
    ['query(3, 5)', 'passing a tagged node pushes its tag to both children', 'tags move only when needed'],
    ['range_assign(0, 4, 2)', 'node becomes sum = 2 · len, min = max = 2, add cleared', 'assign overrides add'],
    ['range_add(2, 6, +1)', 'assign 2 then add 1 on one node = "set to 2, then +1"', 'assign first, then add'],
    ['push(v)', 'apply the (assign, add) of v to both children, clear v', 'new tag ∘ old tag'],
  ];
  return table({
    title: 'Lazy propagation: postpone updates as tags on covering nodes',
    subtitle: 'each node stores (sum, min, max) plus tags; an update or query touches O(log n) nodes and pushes tags on the way down',
    columns: ['operation', 'what happens', 'rule'],
    columnWidths: [200, 450, 240],
    rows,
  });
}

function sqrtPicture() {
  const a = [4, 1, 7, 3, 8, 2, 6, 5, 9, 2, 7, 1];
  const block = 3;
  const left = 2;
  const right = 11;
  const fills = {};
  const strokes = {};
  for (let i = 0; i < a.length; i++) {
    if (i < left || i >= right) continue;
    const fullBlock = Math.floor(i / block) * block >= left && Math.floor(i / block) * block + block <= right;
    fills[i] = fullBlock ? color.blueFill : color.yellowFill;
  }
  const sums = [];
  for (let b = 0; b < a.length / block; b++) sums.push(a.slice(b * block, b * block + block).reduce((x, y) => x + y, 0));
  return arrayTrace({
    title: 'Sqrt decomposition: blocks of size √n',
    subtitle: 'a range is at most two partial blocks (element by element) plus whole blocks (one stored value each): O(√n) per query',
    values: a.map(String),
    steps: [
      { caption: 'array', values: a.map(String), fills, strokes, note: [`blocks of ${block}: sums ${sums.join(', ')}`, `range [${left}, ${right})`] },
      {
        caption: 'work',
        values: a.map((_, i) => (i < left || i >= right ? '' : fills[i] === color.blueFill ? (i % block === 0 ? 'B' : '·') : 'e')),
        fills,
        note: ['e = single element (partial block)', 'B = whole block from its stored sum'],
        noteColor: color.blue,
      },
    ],
    captionWidth: 90,
    noteWidth: 330,
    legendItems: [
      { fill: color.yellowFill, label: 'partial block: touch elements' },
      { fill: color.blueFill, label: 'full block: use its summary (+ lazy tag)' },
    ],
  });
}

function orderedSetTable() {
  const universe = 8;
  const counts = [0, 2, 0, 1, 3, 0, 1, 1];
  const tree = Array(universe + 1).fill(0);
  for (let i = 1; i <= universe; i++) for (let j = i; j <= universe; j += j & -j) tree[j] += counts[i - 1];
  let target = 5 + 1;
  let position = 0;
  const rows = [];
  for (let step = 8; step > 0; step >>= 1) {
    const next = position + step;
    if (next <= universe && tree[next] < target) {
      rows.push([`step ${step}`, `tree[${next}] = ${tree[next]} < ${target}`, `skip: position = ${next}, remaining ${target - tree[next]}`]);
      position = next;
      target -= tree[next];
    } else {
      rows.push([`step ${step}`, next <= universe ? `tree[${next}] = ${tree[next]} ≥ ${target}` : `${next} beyond the universe`, 'go left (keep position)']);
    }
  }
  rows.push(['answer', `kth(5) = value ${position}`, 'sorted multiset: 1 1 3 4 4 4 6 7 → index 5 is 4']);
  return table({
    title: 'Ordered multiset on a Fenwick tree of counts: kth by binary descent',
    subtitle: 'counts over the values 0..7 = [0, 2, 0, 1, 3, 0, 1, 1]; find the smallest value whose prefix count exceeds k = 5',
    columns: ['step', 'check', 'decision'],
    columnWidths: [110, 280, 420],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

export default {
  [`${base}/01-sparse-table/images/levels-and-query.svg`]: sparseTablePicture(),
  [`${base}/02-fenwick-tree/images/responsibility.svg`]: fenwickPicture(),
  [`${base}/03-segment-tree/images/query-cover.svg`]: segmentTreePicture(),
  [`${base}/04-lazy-propagation/images/tags.svg`]: lazyTable(),
  [`${base}/05-sqrt-decomposition/images/blocks.svg`]: sqrtPicture(),
  [`${base}/06-ordered-sets/images/kth-descent.svg`]: orderedSetTable(),
};
