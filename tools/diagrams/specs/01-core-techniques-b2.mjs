import { arrayTrace, color, line, path, rect, svg, text } from '../lib.mjs';

const base = 'topics/01-core-techniques';

function pairSumTrace() {
  const a = [1, 2, 4, 7, 11, 15];
  const target = 15;
  let i = 0;
  let j = a.length - 1;
  const steps = [];
  while (i < j) {
    const sum = a[i] + a[j];
    const fills = {};
    for (let k = i; k <= j; k++) fills[k] = color.blueFill;
    const done = sum === target;
    steps.push({
      caption: `i=${i}, j=${j}`,
      fills: done ? { [i]: color.greenFill, [j]: color.greenFill } : fills,
      strokes: { [i]: done ? color.green : color.orange, [j]: done ? color.green : color.orange },
      markers: [{ index: i, label: 'i', color: color.orange }, { index: j, label: 'j', color: color.orange }],
      note: done
        ? `${a[i]} + ${a[j]} = ${sum} → found`
        : sum < target
          ? `${a[i]} + ${a[j]} = ${sum} < ${target} → i++ (need bigger)`
          : `${a[i]} + ${a[j]} = ${sum} > ${target} → j-- (need smaller)`,
      noteColor: done ? color.green : color.text,
    });
    if (done) break;
    if (sum < target) i++;
    else j--;
  }
  return arrayTrace({
    title: `Opposite ends: a pair with sum ${target} in a sorted array`,
    subtitle: 'every move throws away one element that cannot be part of any answer, so at most n − 1 moves',
    values: a,
    steps,
    captionWidth: 90,
    noteWidth: 330,
  });
}

function subarraySumWindow() {
  const a = [2, 4, 1, 2, 7, 3, 4];
  const target = 7;
  let left = 0;
  let sum = 0;
  let count = 0;
  const steps = [];
  for (let right = 0; right < a.length; right++) {
    sum += a[right];
    let shrunk = 0;
    while (sum > target && left <= right) {
      sum -= a[left++];
      shrunk++;
    }
    const hit = sum === target && left <= right;
    if (hit) count++;
    const fills = {};
    for (let k = left; k <= right; k++) fills[k] = hit ? color.greenFill : color.blueFill;
    steps.push({
      caption: `right = ${right}`,
      fills,
      markers: [{ index: left, label: 'L', color: color.blue }, { index: right, label: 'R', color: color.orange }],
      note: `${shrunk ? `shrink ×${shrunk}, ` : ''}sum = ${sum}${hit ? ' → count ' + count : ''}`,
      noteColor: hit ? color.green : color.text,
    });
  }
  return arrayTrace({
    title: 'Same direction: count subarrays with sum 7 (positive values)',
    subtitle: 'R always moves right; L only moves right while the sum is too big — both move at most n times',
    values: a,
    steps,
    captionWidth: 90,
    noteWidth: 280,
    legendItems: [
      { label: 'window [L, R]', fill: color.blueFill },
      { label: 'window with sum = 7', fill: color.greenFill },
    ],
  });
}

function windowMaxDeque() {
  const a = [1, 3, -1, -3, 5, 3, 6, 7];
  const k = 3;
  const deque = [];
  const steps = [];
  for (let i = 0; i < a.length; i++) {
    const popped = [];
    while (deque.length && a[deque[deque.length - 1]] <= a[i]) popped.push(deque.pop());
    deque.push(i);
    let expired = null;
    if (deque[0] + k <= i) expired = deque.shift();
    const fills = {};
    for (let x = Math.max(0, i - k + 1); x <= i; x++) fills[x] = color.blueFill;
    const strokes = {};
    for (const d of deque) strokes[d] = color.purple;
    strokes[deque[0]] = color.green;
    const parts = [`deque = [${deque.map((d) => a[d]).join(', ')}]`];
    if (popped.length) parts.push(`popped ${popped.map((d) => a[d]).join(',')}`);
    if (expired !== null) parts.push(`expired ${a[expired]}`);
    steps.push({
      caption: `i = ${i}`,
      fills,
      strokes,
      bold: [i],
      note: [parts.join('; '), i + 1 >= k ? `max = ${a[deque[0]]}` : 'window not full yet'],
      noteColor: i + 1 >= k ? color.text : color.muted,
    });
  }
  return arrayTrace({
    title: 'Sliding window maximum with a monotonic deque (k = 3)',
    subtitle: 'the deque keeps indices with decreasing values; the front is always the maximum of the window',
    values: a,
    steps,
    captionWidth: 70,
    noteWidth: 330,
    legendItems: [
      { label: 'window', fill: color.blueFill },
      { label: 'in the deque', fill: color.background, stroke: color.purple },
      { label: 'deque front = max', fill: color.background, stroke: color.green },
    ],
  });
}

function longestUniqueTrace() {
  const s = 'abcabcbb';
  const values = [...s];
  const nextAllowed = {};
  let left = 0;
  let best = 0;
  const steps = [];
  for (let right = 0; right < s.length; right++) {
    const c = s[right];
    const jumped = nextAllowed[c] !== undefined && nextAllowed[c] > left;
    if (jumped) left = nextAllowed[c];
    nextAllowed[c] = right + 1;
    best = Math.max(best, right - left + 1);
    const fills = {};
    for (let k = left; k <= right; k++) fills[k] = color.blueFill;
    steps.push({
      caption: `right = ${right}`,
      fills,
      markers: [{ index: left, label: 'L', color: color.blue }, { index: right, label: 'R', color: color.orange }],
      note: `${jumped ? `'${c}' repeats → L jumps to ${left}; ` : ''}len = ${right - left + 1}, best = ${best}`,
      noteColor: jumped ? color.orange : color.text,
    });
  }
  return arrayTrace({
    title: 'Longest substring without repeating characters',
    subtitle: 'remember where each character was last seen; on a repeat, L jumps past it in O(1)',
    values,
    steps,
    captionWidth: 90,
    noteWidth: 330,
  });
}

function prefix1d() {
  const a = [3, 2, 4, 5, 1, 1, 5, 3];
  const prefix = [0];
  for (const x of a) prefix.push(prefix[prefix.length - 1] + x);
  const values = prefix.map(String);
  const steps = [
    { caption: 'a[i]', values: [...a.map(String), ''], fills: { 8: color.grayFill }, note: 'input, n = 8' },
    { caption: 'P[i]', values, note: 'P[i] = a[0] + … + a[i−1], P[0] = 0' },
    {
      caption: 'sum(1, 4)',
      values: [...a.map(String), ''],
      fills: { 1: color.greenFill, 2: color.greenFill, 3: color.greenFill, 4: color.greenFill, 8: color.grayFill },
      note: 'a[1] + a[2] + a[3] + a[4]',
    },
    {
      caption: '',
      values,
      strokes: { 5: color.green, 1: color.red },
      fills: { 5: color.greenFill, 1: color.redFill },
      note: `= P[5] − P[1] = ${prefix[5]} − ${prefix[1]} = ${prefix[5] - prefix[1]}`,
      noteColor: color.green,
    },
  ];
  return arrayTrace({
    title: '1D prefix sums: any range sum in O(1)',
    subtitle: 'O(n) preprocessing; sum(l, r) = P[r + 1] − P[l]',
    values,
    steps,
    captionWidth: 90,
    noteWidth: 300,
  });
}

function prefix2d() {
  const width = 820;
  const height = 360;
  const cell = 40;
  const x0 = 40;
  const y0 = 80;
  const rows = 6;
  const cols = 6;
  const query = { r1: 2, c1: 2, r2: 4, c2: 4 };
  const parts = [
    text(24, 28, '2D prefix sums: inclusion–exclusion', { size: 18, weight: 'bold' }),
    text(24, 52, 'S(r, c) = sum of the rectangle (0, 0)…(r, c); any rectangle sum uses four lookups', { size: 13, fill: color.muted }),
  ];
  for (let r = 0; r < rows; r++) {
    for (let c = 0; c < cols; c++) {
      let fill = color.background;
      const inQuery = r >= query.r1 && r <= query.r2 && c >= query.c1 && c <= query.c2;
      const above = r < query.r1 && c <= query.c2;
      const leftOf = c < query.c1 && r <= query.r2;
      if (inQuery) fill = color.greenFill;
      else if (above && leftOf) fill = color.purpleFill;
      else if (above) fill = color.redFill;
      else if (leftOf) fill = color.yellowFill;
      parts.push(rect(x0 + c * cell, y0 + r * cell, cell, cell, { fill, radius: 0 }));
    }
  }
  parts.push(rect(x0 + query.c1 * cell, y0 + query.r1 * cell, 3 * cell, 3 * cell, { fill: 'none', stroke: color.green, strokeWidth: 3, radius: 0 }));
  for (let c = 0; c < cols; c++) parts.push(text(x0 + c * cell + cell / 2, y0 - 10, String(c), { anchor: 'middle', size: 11, fill: color.muted }));
  for (let r = 0; r < rows; r++) parts.push(text(x0 - 12, y0 + r * cell + cell / 2, String(r), { anchor: 'middle', size: 11, fill: color.muted }));
  const tx = x0 + cols * cell + 40;
  const lines = [
    ['sum(2,2 … 4,4) =', color.text, true],
    ['  S(4, 4)', color.text, false],
    ['− S(1, 4)   red + purple (rows above)', color.red, false],
    ['− S(4, 1)   yellow + purple (columns left)', color.orange, false],
    ['+ S(1, 1)   purple was subtracted twice', color.purple, false],
  ];
  lines.forEach(([value, fill, bold], k) => {
    parts.push(text(tx, y0 + 20 + k * 30, value, { monospace: true, size: 14, fill, weight: bold ? 'bold' : 'normal' }));
  });
  parts.push(text(tx, y0 + 20 + 5 * 30 + 10, 'build: S(r,c) = a(r,c) + S(r−1,c) + S(r,c−1) − S(r−1,c−1)', { monospace: true, size: 13, fill: color.muted }));
  return svg(width, height, parts.join('\n'), '2D prefix sums');
}

function differenceTrace() {
  const n = 6;
  const updates = [[1, 3, 2], [0, 1, 5], [3, 4, -1]];
  const diff = new Array(n + 1).fill(0);
  const steps = [{ caption: 'D start', values: diff.map(String), note: 'D = difference array, size n + 1' }];
  for (const [l, r, d] of updates) {
    diff[l] += d;
    diff[r + 1] -= d;
    steps.push({
      caption: `+${d} on [${l},${r}]`.replace('+-', '−'),
      values: diff.map(String),
      strokes: { [l]: color.green, [r + 1]: color.red },
      note: `D[${l}] += ${d}, D[${r + 1}] −= ${d}`,
    });
  }
  const result = [];
  let running = 0;
  for (let i = 0; i < n; i++) {
    running += diff[i];
    result.push(String(running));
  }
  steps.push({
    caption: 'prefix of D',
    values: [...result, ''],
    fills: Object.fromEntries(result.map((_, i) => [i, color.greenFill])),
    note: 'one O(n) pass gives the final array',
    noteColor: color.green,
  });
  return arrayTrace({
    title: 'Difference array: many range additions, then one prefix sum',
    subtitle: 'each update touches 2 cells (O(1)); the array is rebuilt once at the end (O(n))',
    values: diff.map(String),
    steps,
    captionWidth: 110,
    noteWidth: 310,
  });
}

function compressionTrace() {
  const a = [1000000000, -5, 42, -5, 7, 1000000000];
  const sorted = [...new Set(a)].sort((x, y) => x - y);
  const ranks = a.map((x) => sorted.indexOf(x));
  const show = (x) => (x === 1000000000 ? '10⁹' : String(x));
  const steps = [
    { caption: 'values', values: a.map(show), note: 'large / negative / sparse values' },
    {
      caption: 'sorted unique',
      values: [...sorted.map(show), '', ''],
      fills: { 4: color.grayFill, 5: color.grayFill },
      note: 'sort + unique: O(n log n)',
    },
    {
      caption: 'ranks',
      values: ranks.map(String),
      fills: Object.fromEntries(ranks.map((_, i) => [i, color.greenFill])),
      note: 'rank = lower_bound(sorted, value)',
      noteColor: color.green,
    },
  ];
  return arrayTrace({
    title: 'Coordinate compression',
    subtitle: 'replace each value by its position among the distinct values; order and equality are preserved',
    values: a.map(show),
    steps,
    cellWidth: 56,
    captionWidth: 120,
    noteWidth: 280,
  });
}

function unionAreaGrid() {
  const width = 820;
  const height = 380;
  const rectangles = [[1, 1, 4, 3], [2, 2, 7, 5], [8, 1, 9, 6]];
  const unit = 34;
  const x0 = 50;
  const y0 = 320;
  const sx = (x) => x0 + x * unit;
  const sy = (y) => y0 - y * unit;
  const xs = [...new Set(rectangles.flatMap((r) => [r[0], r[2]]))].sort((p, q) => p - q);
  const ys = [...new Set(rectangles.flatMap((r) => [r[1], r[3]]))].sort((p, q) => p - q);
  const parts = [
    text(24, 28, 'Union area on a compressed grid', { size: 18, weight: 'bold' }),
    text(24, 52, 'only the distinct x and y edges matter: 2n × 2n cells, each with a real width and height', { size: 13, fill: color.muted }),
  ];
  let area = 0;
  for (let i = 0; i + 1 < xs.length; i++) {
    for (let j = 0; j + 1 < ys.length; j++) {
      const covered = rectangles.some((r) => r[0] <= xs[i] && xs[i + 1] <= r[2] && r[1] <= ys[j] && ys[j + 1] <= r[3]);
      if (covered) {
        area += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
        parts.push(rect(sx(xs[i]), sy(ys[j + 1]), (xs[i + 1] - xs[i]) * unit, (ys[j + 1] - ys[j]) * unit, { fill: color.greenFill, stroke: color.green, radius: 0 }));
      }
    }
  }
  for (const x of xs) parts.push(line(sx(x), sy(0), sx(x), sy(6.5), { stroke: color.muted, dash: '4 4', strokeWidth: 1 }));
  for (const y of ys) parts.push(line(sx(0), sy(y), sx(10), sy(y), { stroke: color.muted, dash: '4 4', strokeWidth: 1 }));
  const outlines = [color.blue, color.purple, color.orange];
  rectangles.forEach((r, k) => {
    parts.push(rect(sx(r[0]), sy(r[3]), (r[2] - r[0]) * unit, (r[3] - r[1]) * unit, { fill: 'none', stroke: outlines[k], strokeWidth: 2.5, radius: 0 }));
  });
  parts.push(line(sx(0), sy(0), sx(10.3), sy(0), { stroke: color.text, arrow: 'arrow' }));
  parts.push(line(sx(0), sy(0), sx(0), sy(6.8), { stroke: color.text, arrow: 'arrow' }));
  xs.forEach((x) => parts.push(text(sx(x), sy(0) + 16, String(x), { anchor: 'middle', size: 12, monospace: true })));
  ys.forEach((y) => parts.push(text(sx(0) - 12, sy(y), String(y), { anchor: 'middle', size: 12, monospace: true })));
  const tx = sx(10) + 50;
  const notes = [
    `rectangles: ${rectangles.length}`,
    `distinct x: ${xs.join(', ')}`,
    `distinct y: ${ys.join(', ')}`,
    `grid: ${xs.length - 1} × ${ys.length - 1} compressed cells`,
    `covered area = ${area}`,
  ];
  notes.forEach((n, k) => parts.push(text(tx, 110 + k * 30, n, { monospace: true, size: 13, weight: k === 4 ? 'bold' : 'normal', fill: k === 4 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Union area on a compressed grid');
}

function overlapTimeline() {
  const width = 820;
  const height = 330;
  const intervals = [[2, 4], [3, 9], [5, 8], [6, 7]];
  const unit = 56;
  const x0 = 60;
  const sx = (t) => x0 + t * unit;
  const parts = [
    text(24, 28, 'Sweep line over events: maximum overlap', { size: 18, weight: 'bold' }),
    text(24, 52, 'each interval [s, e) becomes +1 at s and −1 at e; sort the events (−1 first on ties) and keep a counter', { size: 13, fill: color.muted }),
  ];
  const fills = [color.blueFill, color.purpleFill, color.yellowFill, color.greenFill];
  const strokes = [color.blue, color.purple, color.orange, color.green];
  intervals.forEach(([s, e], k) => {
    const y = 76 + k * 30;
    parts.push(rect(sx(s), y, (e - s) * unit, 22, { fill: fills[k], stroke: strokes[k], radius: 4 }));
    parts.push(text(sx(s) + 6, y + 11, `[${s}, ${e})`, { size: 12, monospace: true }));
  });
  const axisY = 214;
  parts.push(line(sx(0), axisY, sx(10.4), axisY, { stroke: color.text, arrow: 'arrow' }));
  for (let t = 0; t <= 10; t++) {
    parts.push(line(sx(t), axisY - 4, sx(t), axisY + 4, { stroke: color.text }));
    parts.push(text(sx(t), axisY + 16, String(t), { anchor: 'middle', size: 12, monospace: true }));
  }
  const events = intervals.flatMap(([s, e]) => [[s, 1], [e, -1]]).sort((p, q) => p[0] - q[0] || p[1] - q[1]);
  let active = 0;
  let best = 0;
  const counts = [];
  for (const [t, d] of events) {
    active += d;
    best = Math.max(best, active);
    counts.push([t, d, active]);
  }
  const byTime = new Map();
  for (const [t, d, a] of counts) {
    const list = byTime.get(t) ?? [];
    list.push(`${d > 0 ? '+1' : '−1'}→${a}`);
    byTime.set(t, list);
  }
  for (const [t, list] of byTime) {
    list.forEach((label, k) => parts.push(text(sx(t), axisY + 38 + k * 16, label, { anchor: 'middle', size: 12, monospace: true, fill: label.includes(`→${best}`) ? color.green : color.text })));
  }
  parts.push(text(24, height - 24, `maximum overlap = ${best} (at t = 6: [3,9), [5,8), [6,7))`, { size: 14, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Sweep line maximum overlap');
}

function skylineFigure() {
  const width = 820;
  const height = 340;
  const buildings = [[2, 9, 10], [3, 7, 15], [5, 12, 12], [15, 20, 10], [19, 24, 8]];
  const ux = 28;
  const uy = 13;
  const x0 = 40;
  const y0 = 290;
  const sx = (x) => x0 + x * ux;
  const sy = (y) => y0 - y * uy;
  const parts = [
    text(24, 28, 'Skyline: sweep x, keep the active heights in a multiset', { size: 18, weight: 'bold' }),
    text(24, 52, 'at each event x the outline height is the max active height; emit a point only when it changes', { size: 13, fill: color.muted }),
  ];
  for (const [l, r, h] of buildings) {
    parts.push(rect(sx(l), sy(h), (r - l) * ux, h * uy, { fill: color.blueFill, stroke: color.blue, radius: 0 }));
  }
  const events = buildings.flatMap(([l, r, h]) => [[l, h], [r, -h]]).sort((p, q) => p[0] - q[0]);
  const active = [0];
  const points = [];
  let previous = 0;
  let i = 0;
  while (i < events.length) {
    const x = events[i][0];
    for (; i < events.length && events[i][0] === x; i++) {
      const h = events[i][1];
      if (h > 0) active.push(h);
      else active.splice(active.indexOf(-h), 1);
    }
    const current = Math.max(...active);
    if (current !== previous) {
      points.push([x, current]);
      previous = current;
    }
  }
  let d = `M ${sx(points[0][0])} ${sy(0)}`;
  let lastHeight = 0;
  for (const [x, h] of points) {
    d += ` L ${sx(x)} ${sy(lastHeight)} L ${sx(x)} ${sy(h)}`;
    lastHeight = h;
  }
  parts.push(path(d, { stroke: color.red, strokeWidth: 3 }));
  for (const [x, h] of points) {
    parts.push(`<circle cx="${sx(x)}" cy="${sy(h)}" r="4" fill="${color.red}"/>`);
    parts.push(text(sx(x) + 4, sy(h) - 10, `(${x},${h})`, { size: 11, monospace: true, fill: color.red }));
  }
  parts.push(line(sx(0), y0, sx(25), y0, { stroke: color.text, arrow: 'arrow' }));
  for (let x = 0; x <= 24; x += 4) parts.push(text(sx(x), y0 + 16, String(x), { anchor: 'middle', size: 11, fill: color.muted }));
  return svg(width, height, parts.join('\n'), 'Skyline');
}

export default {
  [`${base}/04-two-pointers/images/pair-sum-trace.svg`]: pairSumTrace(),
  [`${base}/04-two-pointers/images/subarray-sum-window.svg`]: subarraySumWindow(),
  [`${base}/05-sliding-window/images/window-max-deque.svg`]: windowMaxDeque(),
  [`${base}/05-sliding-window/images/longest-unique-substring.svg`]: longestUniqueTrace(),
  [`${base}/06-prefix-sums-and-difference-arrays/images/prefix-1d.svg`]: prefix1d(),
  [`${base}/06-prefix-sums-and-difference-arrays/images/prefix-2d.svg`]: prefix2d(),
  [`${base}/06-prefix-sums-and-difference-arrays/images/difference-array.svg`]: differenceTrace(),
  [`${base}/07-coordinate-compression/images/compression.svg`]: compressionTrace(),
  [`${base}/07-coordinate-compression/images/union-area-grid.svg`]: unionAreaGrid(),
  [`${base}/08-sweep-line/images/overlap-timeline.svg`]: overlapTimeline(),
  [`${base}/08-sweep-line/images/skyline.svg`]: skylineFigure(),
};
