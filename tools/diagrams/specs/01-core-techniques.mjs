import { arrayTrace, circle, color, line, path, rect, svg, text } from '../lib.mjs';

const base = 'topics/01-core-techniques';

function insertionSortTrace() {
  const a = [5, 2, 4, 6, 1, 3];
  const steps = [{
    caption: 'start',
    values: [...a],
    fills: { 0: color.greenFill },
    note: 'a[0..0] is trivially sorted',
  }];
  for (let i = 1; i < a.length; i++) {
    const key = a[i];
    let j = i;
    let shifts = 0;
    while (j > 0 && a[j - 1] > key) {
      a[j] = a[j - 1];
      j--;
      shifts++;
    }
    a[j] = key;
    const fills = {};
    for (let k = 0; k <= i; k++) fills[k] = color.greenFill;
    fills[j] = color.blueFill;
    steps.push({
      caption: `i = ${i}`,
      values: [...a],
      fills,
      strokes: { [j]: color.blue },
      bold: [j],
      note: `insert ${key}: ${shifts} shift${shifts === 1 ? '' : 's'} right`,
    });
  }
  return arrayTrace({
    title: 'Insertion sort',
    subtitle: 'grow a sorted prefix; shift bigger elements right and drop the key into the gap',
    values: a,
    steps,
    captionWidth: 80,
    noteWidth: 250,
    legendItems: [
      { label: 'sorted prefix', fill: color.greenFill },
      { label: 'key just inserted', fill: color.blueFill, stroke: color.blue },
    ],
  });
}

function mergeSortLevels() {
  let a = [38, 27, 43, 3, 9, 82, 10, 15];
  const steps = [];
  const runFills = [color.blueFill, color.yellowFill];
  const fillsFor = (width) => {
    const fills = {};
    for (let i = 0; i < a.length; i++) fills[i] = runFills[Math.floor(i / width) % 2];
    return fills;
  };
  steps.push({ caption: 'runs of 1', values: [...a], fills: fillsFor(1), note: 'every single element is sorted' });
  let total = 0;
  for (let width = 1; width < a.length; width *= 2) {
    const next = [];
    let inversions = 0;
    for (let lo = 0; lo < a.length; lo += 2 * width) {
      const mid = Math.min(lo + width, a.length);
      const hi = Math.min(lo + 2 * width, a.length);
      let i = lo;
      let j = mid;
      while (i < mid && j < hi) {
        if (a[j] < a[i]) {
          inversions += mid - i;
          next.push(a[j++]);
        } else {
          next.push(a[i++]);
        }
      }
      while (i < mid) next.push(a[i++]);
      while (j < hi) next.push(a[j++]);
    }
    a = next;
    total += inversions;
    steps.push({
      caption: `runs of ${width * 2}`,
      values: [...a],
      fills: fillsFor(width * 2),
      note: [`merge neighbours: O(n) work`, `inversions found: ${inversions} (total ${total})`],
    });
  }
  return arrayTrace({
    title: 'Merge sort, level by level',
    subtitle: 'log₂ 8 = 3 merge levels; when a right element jumps ahead, it passes (mid − i) left elements',
    values: a,
    steps,
    captionWidth: 100,
    noteWidth: 320,
    cellHeight: 38,
    legendItems: [
      { label: 'one sorted run', fill: color.blueFill },
      { label: 'the neighbouring run', fill: color.yellowFill },
    ],
  });
}

function threeWayPartitionTrace() {
  const a = [3, 5, 1, 3, 2, 6, 3, 0];
  const pivot = 3;
  let lt = 0;
  let i = 0;
  let gt = a.length;
  const snapshot = (note) => {
    const fills = {};
    for (let k = 0; k < lt; k++) fills[k] = color.blueFill;
    for (let k = lt; k < i; k++) fills[k] = color.yellowFill;
    for (let k = gt; k < a.length; k++) fills[k] = color.purpleFill;
    const markers = [{ index: lt, label: 'lt', color: color.blue }, { index: i, label: 'i', color: color.text }];
    if (gt < a.length) markers.push({ index: gt, label: 'gt', color: color.purple });
    return { values: [...a], fills, markers, note };
  };
  const steps = [{ caption: 'start', ...snapshot(`pivot = ${pivot}, gt = n = ${a.length}`) }];
  while (i < gt) {
    const value = a[i];
    let note;
    if (value < pivot) {
      [a[lt], a[i]] = [a[i], a[lt]];
      lt++;
      i++;
      note = `${value} < ${pivot}: swap a[lt], a[i]; lt++, i++`;
    } else if (value > pivot) {
      gt--;
      [a[i], a[gt]] = [a[gt], a[i]];
      note = `${value} > ${pivot}: swap with a[--gt]`;
    } else {
      i++;
      note = `${value} == ${pivot}: i++`;
    }
    steps.push({ caption: `step ${steps.length}`, ...snapshot(note) });
  }
  steps[steps.length - 1].noteColor = color.green;
  steps[steps.length - 1].note = `done: [0,${lt}) < 3, [${lt},${gt}) == 3, [${gt},8) > 3`;
  return arrayTrace({
    title: 'Three-way partition (Dutch national flag)',
    subtitle: 'one pass splits the range into < pivot | == pivot | > pivot; duplicates never recurse again',
    values: a,
    steps,
    captionWidth: 80,
    noteWidth: 360,
    legendItems: [
      { label: '< pivot', fill: color.blueFill },
      { label: '== pivot', fill: color.yellowFill },
      { label: '> pivot', fill: color.purpleFill },
      { label: 'unknown', fill: color.background },
    ],
  });
}

function radixSortPasses() {
  let a = [170, 45, 75, 90, 802, 24, 2, 66];
  const steps = [{ caption: 'input', values: [...a], note: 'base 10, least significant digit first' }];
  const names = ['ones', 'tens', 'hundreds'];
  for (let pass = 0, place = 1; pass < 3; pass++, place *= 10) {
    const buckets = Array.from({ length: 10 }, () => []);
    for (const x of a) buckets[Math.floor(x / place) % 10].push(x);
    a = buckets.flat();
    const fills = {};
    a.forEach((x, k) => {
      fills[k] = Math.floor(x / place) % 10 % 2 === 0 ? color.blueFill : color.yellowFill;
    });
    steps.push({
      caption: `by ${names[pass]}`,
      values: [...a],
      fills,
      note: `digits: ${a.map((x) => Math.floor(x / place) % 10).join(' ')}`,
    });
  }
  steps[steps.length - 1].noteColor = color.green;
  return arrayTrace({
    title: 'LSD radix sort',
    subtitle: 'a stable bucket pass per digit; stability keeps the order of the previous, less significant digits',
    values: a,
    steps,
    cellWidth: 56,
    captionWidth: 110,
    noteWidth: 250,
  });
}

function lowerBoundTrace() {
  const a = [1, 3, 3, 5, 7, 7, 9, 11];
  const x = 7;
  let lo = 0;
  let hi = a.length;
  const steps = [];
  const range = () => {
    const fills = {};
    for (let k = lo; k < hi; k++) fills[k] = color.blueFill;
    return fills;
  };
  while (lo < hi) {
    const mid = lo + Math.floor((hi - lo) / 2);
    const goRight = a[mid] < x;
    steps.push({
      caption: `[${lo}, ${hi})`,
      fills: range(),
      strokes: { [mid]: color.orange },
      markers: [{ index: lo, label: 'lo' }, { index: mid, label: 'mid', color: color.orange }],
      note: goRight ? `a[${mid}] = ${a[mid]} < ${x} → lo = mid + 1` : `a[${mid}] = ${a[mid]} ≥ ${x} → hi = mid`,
    });
    if (goRight) lo = mid + 1;
    else hi = mid;
  }
  steps.push({
    caption: `[${lo}, ${hi})`,
    fills: { [lo]: color.greenFill },
    strokes: { [lo]: color.green },
    markers: [{ index: lo, label: 'lo = hi', color: color.green }],
    note: `empty range → lower_bound(${x}) = ${lo}`,
    noteColor: color.green,
  });
  return arrayTrace({
    title: `lower_bound(${x}): first index with a[i] ≥ ${x}`,
    subtitle: 'half-open range [lo, hi) always contains the answer; it halves every step',
    values: a,
    steps,
    captionWidth: 80,
    noteWidth: 300,
    legendItems: [
      { label: 'candidate range', fill: color.blueFill },
      { label: 'mid', fill: color.background, stroke: color.orange },
      { label: 'answer', fill: color.greenFill, stroke: color.green },
    ],
  });
}

function answerSpaceTrace() {
  const machines = [3, 2, 5];
  const products = 7;
  const hiBound = Math.min(...machines) * products;
  const made = (t) => machines.reduce((sum, k) => sum + Math.floor(t / k), 0);
  const values = Array.from({ length: hiBound + 1 }, (_, t) => made(t));
  const predicateFills = {};
  values.forEach((v, t) => {
    predicateFills[t] = v >= products ? color.greenFill : color.redFill;
  });
  const steps = [{
    caption: 'made(t)',
    fills: predicateFills,
    note: ['red: made(t) < 7 (false)', 'green: made(t) ≥ 7 (true)'],
  }];
  let lo = 0;
  let hi = hiBound;
  let answer = hi + 1;
  while (lo <= hi) {
    const mid = lo + Math.floor((hi - lo) / 2);
    const ok = values[mid] >= products;
    const fills = {};
    for (let t = lo; t <= hi; t++) fills[t] = color.blueFill;
    steps.push({
      caption: `[${lo}, ${hi}]`,
      fills,
      strokes: { [mid]: color.orange },
      markers: [{ index: mid, label: 'mid', color: color.orange }],
      note: ok ? `made(${mid}) = ${values[mid]} ≥ 7 → ans = ${mid}, hi = ${mid - 1}` : `made(${mid}) = ${values[mid]} < 7 → lo = ${mid + 1}`,
    });
    if (ok) {
      answer = mid;
      hi = mid - 1;
    } else {
      lo = mid + 1;
    }
  }
  steps.push({
    caption: 'answer',
    fills: { [answer]: color.greenFill },
    strokes: { [answer]: color.green },
    note: `first_true = ${answer} seconds`,
    noteColor: color.green,
  });
  return arrayTrace({
    title: 'Binary search on the answer: Factory Machines',
    subtitle: 'machines take 3, 2, 5 s per product; need 7 products. t = time, made(t) = Σ ⌊t / kᵢ⌋ is monotone',
    values,
    indexLabels: values.map((_, t) => `t=${t}`),
    steps,
    cellWidth: 40,
    captionWidth: 80,
    noteWidth: 330,
  });
}

function ternaryThirds() {
  const width = 820;
  const height = 500;
  const f = (x) => ((x - 6.3) ** 2) / 4 + 1;
  const plot = { left: 60, right: 560, top: 80, bottom: 250 };
  const xMin = 0;
  const xMax = 10;
  const yMax = 12;
  const sx = (x) => plot.left + ((x - xMin) / (xMax - xMin)) * (plot.right - plot.left);
  const sy = (y) => plot.bottom - (Math.min(y, yMax) / yMax) * (plot.bottom - plot.top);
  const parts = [
    text(24, 28, 'Ternary search on a unimodal function', { size: 18, weight: 'bold' }),
    text(24, 52, 'compare f(m1) and f(m2), throw away the third that cannot contain the minimum', { size: 13, fill: color.muted }),
    line(plot.left, plot.bottom, plot.right, plot.bottom, { stroke: color.muted }),
    line(plot.left, plot.top, plot.left, plot.bottom, { stroke: color.muted }),
  ];
  const points = [];
  for (let k = 0; k <= 200; k++) {
    const x = xMin + ((xMax - xMin) * k) / 200;
    points.push(`${sx(x).toFixed(1)},${sy(f(x)).toFixed(1)}`);
  }
  parts.push(`<polyline points="${points.join(' ')}" fill="none" stroke="${color.blue}" stroke-width="2.5"/>`);
  for (let x = 0; x <= 10; x += 2) parts.push(text(sx(x), plot.bottom + 14, String(x), { anchor: 'middle', size: 11, fill: color.muted }));
  parts.push(circle(sx(6.3), sy(f(6.3)), 5, { fill: color.green, stroke: color.green }));
  let lo = 0;
  let hi = 10;
  const rowsTop = 290;
  for (let iteration = 0; iteration < 4; iteration++) {
    const m1 = lo + (hi - lo) / 3;
    const m2 = hi - (hi - lo) / 3;
    const y = rowsTop + iteration * 42;
    const keepLeft = f(m1) < f(m2);
    parts.push(rect(sx(lo), y, sx(hi) - sx(lo), 22, { fill: color.blueFill, radius: 3 }));
    if (keepLeft) parts.push(rect(sx(m2), y, sx(hi) - sx(m2), 22, { fill: color.redFill, stroke: color.red, radius: 3, dash: '4 3' }));
    else parts.push(rect(sx(lo), y, sx(m1) - sx(lo), 22, { fill: color.redFill, stroke: color.red, radius: 3, dash: '4 3' }));
    for (const [m, label] of [[m1, 'm1'], [m2, 'm2']]) {
      parts.push(line(sx(m), y - 4, sx(m), y + 26, { stroke: color.orange, strokeWidth: 2 }));
      parts.push(text(sx(m), y - 9, label, { anchor: 'middle', size: 11, weight: 'bold', fill: color.orange }));
    }
    parts.push(text(24, y + 11, `#${iteration + 1}`, { size: 13, weight: 'bold' }));
    const note = keepLeft
      ? `f(${m1.toFixed(2)}) < f(${m2.toFixed(2)}) → hi = m2`
      : `f(${m1.toFixed(2)}) ≥ f(${m2.toFixed(2)}) → lo = m1`;
    parts.push(text(plot.right + 20, y + 11, note, { size: 13, monospace: true }));
    if (keepLeft) hi = m2;
    else lo = m1;
  }
  parts.push(text(plot.right + 20, rowsTop + 4 * 42 + 4, `after 4 steps: [${lo.toFixed(2)}, ${hi.toFixed(2)}]`, { size: 13, monospace: true, weight: 'bold', fill: color.green }));
  parts.push(path(`M ${plot.right + 20} ${plot.top + 20} h 18`, { stroke: color.blue, strokeWidth: 3 }));
  parts.push(text(plot.right + 44, plot.top + 20, 'f(x) = (x − 6.3)² / 4 + 1', { size: 13, monospace: true }));
  parts.push(rect(plot.right + 20, plot.top + 44, 18, 14, { fill: color.redFill, stroke: color.red, dash: '4 3', radius: 3 }));
  parts.push(text(plot.right + 44, plot.top + 51, 'discarded third', { size: 13 }));
  parts.push(circle(plot.right + 29, plot.top + 80, 5, { fill: color.green, stroke: color.green }));
  parts.push(text(plot.right + 44, plot.top + 80, 'minimum at x = 6.3', { size: 13, fill: color.green, weight: 'bold' }));
  parts.push(text(plot.right + 20, plot.top + 110, 'each step keeps 2/3 of the range', { size: 13, fill: color.muted }));
  return svg(width, height, parts.join('\n'), 'Ternary search on a unimodal function');
}

function slopeBinarySearch() {
  const f = (x) => (x - 6) * (x - 6) + 2;
  const xs = Array.from({ length: 12 }, (_, x) => x);
  const values = xs.map(f);
  const predicate = (x) => f(x) <= f(x + 1);
  const predicateFills = {};
  xs.slice(0, -1).forEach((x) => {
    predicateFills[x] = predicate(x) ? color.greenFill : color.redFill;
  });
  const steps = [{
    caption: 'f(x)',
    fills: predicateFills,
    note: ['red: f(x) > f(x+1) (still going down)', 'green: f(x) ≤ f(x+1) (not going down)'],
  }];
  let lo = 0;
  let hi = xs.length - 2;
  let answer = hi + 1;
  while (lo <= hi) {
    const mid = lo + Math.floor((hi - lo) / 2);
    const ok = predicate(mid);
    const fills = {};
    for (let x = lo; x <= hi; x++) fills[x] = color.blueFill;
    steps.push({
      caption: `[${lo}, ${hi}]`,
      fills,
      strokes: { [mid]: color.orange, [mid + 1]: color.orange },
      markers: [{ index: mid, label: 'mid', color: color.orange }],
      note: `f(${mid}) = ${f(mid)} ${ok ? '≤' : '>'} f(${mid + 1}) = ${f(mid + 1)} → ${ok ? `ans = ${mid}, hi = ${mid - 1}` : `lo = ${mid + 1}`}`,
    });
    if (ok) {
      answer = mid;
      hi = mid - 1;
    } else {
      lo = mid + 1;
    }
  }
  steps.push({
    caption: 'argmin',
    fills: { [answer]: color.greenFill },
    strokes: { [answer]: color.green },
    note: `minimum at x = ${answer}, f = ${f(answer)}`,
    noteColor: color.green,
  });
  return arrayTrace({
    title: 'Integer ternary search as a binary search on the slope',
    subtitle: 'for f(x) = (x − 6)² + 2 on x ∈ [0, 11]: the predicate f(x) ≤ f(x+1) is false … false, true … true',
    values,
    indexLabels: xs.map((x) => `x=${x}`),
    steps,
    cellWidth: 44,
    captionWidth: 80,
    noteWidth: 370,
  });
}

export default {
  [`${base}/01-sorting/images/insertion-sort-trace.svg`]: insertionSortTrace(),
  [`${base}/01-sorting/images/merge-sort-levels.svg`]: mergeSortLevels(),
  [`${base}/01-sorting/images/three-way-partition.svg`]: threeWayPartitionTrace(),
  [`${base}/01-sorting/images/radix-sort-passes.svg`]: radixSortPasses(),
  [`${base}/02-binary-search/images/lower-bound-trace.svg`]: lowerBoundTrace(),
  [`${base}/02-binary-search/images/answer-space.svg`]: answerSpaceTrace(),
  [`${base}/03-ternary-search/images/ternary-thirds.svg`]: ternaryThirds(),
  [`${base}/03-ternary-search/images/slope-binary-search.svg`]: slopeBinarySearch(),
};
