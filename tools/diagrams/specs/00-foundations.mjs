import { arrayTrace, circle, color, line, lineChart, path, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/00-foundations';

function kadaneTrace() {
  const values = [-2, 1, -3, 4, -1, 2, 1, -5, 4];
  const steps = [];
  let current = 0;
  let start = 0;
  let best = { sum: -Infinity, left: 0, right: 0 };
  values.forEach((x, i) => {
    let action;
    if (i === 0) {
      current = x;
      action = 'start';
    } else if (current < 0) {
      current = x;
      start = i;
      action = 'restart';
    } else {
      current += x;
      action = 'extend';
    }
    if (current > best.sum) best = { sum: current, left: start, right: i };
    const fills = {};
    for (let k = start; k <= i; k++) fills[k] = color.blueFill;
    const strokes = {};
    for (let k = best.left; k <= best.right; k++) strokes[k] = color.green;
    steps.push({
      caption: `i = ${i}`,
      fills,
      strokes,
      bold: [i],
      note: `${action.padEnd(7)} cur = ${String(current).padStart(2)}   best = ${best.sum}`,
      noteColor: action === 'restart' ? color.orange : color.text,
    });
  });
  return arrayTrace({
    title: "Kadane's algorithm, one pass",
    subtitle: 'cur = best sum of a subarray that ends at i; restart when the running sum is negative',
    values,
    steps,
    captionWidth: 70,
    noteWidth: 300,
    legendItems: [
      { label: 'current window [start..i]', fill: color.blueFill },
      { label: 'best window so far', fill: color.background, stroke: color.green },
    ],
  });
}

function growthChart() {
  return lineChart({
    title: 'How fast each complexity grows',
    subtitle: 'operations for input size n (clipped at 400): exponential leaves the chart almost immediately',
    xMin: 1,
    xMax: 40,
    yMax: 400,
    xLabel: 'n',
    yLabel: 'operations',
    series: [
      { name: 'log n', color: color.green, fn: (n) => Math.log2(n) },
      { name: 'n', color: color.blue, fn: (n) => n },
      { name: 'n log n', color: color.purple, fn: (n) => n * Math.log2(n) },
      { name: 'n²', color: color.orange, fn: (n) => n * n },
      { name: '2ⁿ', color: color.red, fn: (n) => 2 ** n },
    ],
  });
}

function recursionTree() {
  const width = 820;
  const height = 300;
  const left = 40;
  const unit = 68;
  const parts = [
    text(24, 28, 'Divide and conquer: log n levels × O(n) work per level', { size: 18, weight: 'bold' }),
    text(24, 52, 'max subarray on 8 elements: each level scans every element once (best suffix + best prefix)', { size: 13, fill: color.muted }),
  ];
  const fills = [color.blueFill, color.purpleFill, color.yellowFill, color.greenFill];
  for (let level = 0; level < 4; level++) {
    const pieces = 2 ** level;
    const size = 8 / pieces;
    const y = 76 + level * 54;
    for (let p = 0; p < pieces; p++) {
      const x = left + p * size * unit;
      parts.push(rect(x + 3, y, size * unit - 6, 36, { fill: fills[level], radius: 6 }));
      const label = size === 1 ? `[${p}]` : `[${p * size}..${p * size + size - 1}]`;
      parts.push(text(x + (size * unit) / 2, y + 19, label, { anchor: 'middle', size: 13, monospace: true }));
    }
    parts.push(text(left + 8 * unit + 24, y + 19, `level ${level}: ${pieces} × ${size} = 8 work`, { size: 13, monospace: true }));
  }
  parts.push(text(24, 288, 'T(n) = 2·T(n/2) + O(n)  ⇒  O(n log n)', { size: 14, weight: 'bold', monospace: true, fill: color.purple }));
  return svg(width, height, parts.join('\n'), 'Divide and conquer recursion tree');
}

function wraparound() {
  const width = 760;
  const height = 230;
  const values = ['2147483645', '2147483646', '2147483647', '-2147483648', '-2147483647'];
  const cellWidth = 130;
  const x0 = 40;
  const y0 = 100;
  const parts = [
    text(24, 28, 'Signed 32-bit overflow wraps around', { size: 18, weight: 'bold' }),
    text(24, 52, 'INT_MAX + 1 has no room in 32 bits: the bit pattern becomes INT_MIN (undefined behaviour in C++)', { size: 13, fill: color.muted }),
  ];
  values.forEach((value, i) => {
    const fill = i === 2 ? color.yellowFill : i === 3 ? color.redFill : color.background;
    parts.push(rect(x0 + i * cellWidth, y0, cellWidth, 40, { fill, radius: 0 }));
    parts.push(text(x0 + i * cellWidth + cellWidth / 2, y0 + 21, value, { anchor: 'middle', monospace: true }));
  });
  parts.push(path(`M ${x0 + 2.5 * cellWidth} ${y0} C ${x0 + 2.7 * cellWidth} ${y0 - 40}, ${x0 + 3.3 * cellWidth} ${y0 - 40}, ${x0 + 3.5 * cellWidth} ${y0 - 2}`, { stroke: color.red, strokeWidth: 2, arrow: 'arrow-red' }));
  parts.push(text(x0 + 3 * cellWidth, y0 - 38, '+1', { anchor: 'middle', weight: 'bold', fill: color.red }));
  parts.push(text(x0 + 2.5 * cellWidth, y0 + 58, 'INT_MAX', { anchor: 'middle', size: 12, fill: color.muted }));
  parts.push(text(x0 + 3.5 * cellWidth, y0 + 58, 'INT_MIN', { anchor: 'middle', size: 12, fill: color.muted }));
  parts.push(text(24, 205, 'fix: do the arithmetic in 64 bits (long long / long) before the value can exceed 2³¹ − 1', { size: 13, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Signed overflow wraps around');
}

function truncationVsFloor() {
  const width = 760;
  const height = 250;
  const x0 = 60;
  const unit = 64;
  const axisY = 140;
  const sx = (v) => x0 + (v + 5) * unit;
  const parts = [
    text(24, 28, 'Integer division truncates toward zero', { size: 18, weight: 'bold' }),
    text(24, 52, '-7 / 2 = -3.5 → C++, C#, Java give -3 (truncate). Floor is -4, ceil is -3.', { size: 13, fill: color.muted }),
    line(sx(-5), axisY, sx(5), axisY, { stroke: color.muted }),
  ];
  for (let v = -5; v <= 5; v++) {
    parts.push(line(sx(v), axisY - 6, sx(v), axisY + 6, { stroke: color.muted }));
    parts.push(text(sx(v), axisY + 22, String(v), { anchor: 'middle', size: 13, monospace: true }));
  }
  parts.push(line(sx(0), axisY - 14, sx(0), axisY + 14, { stroke: color.text, strokeWidth: 2 }));
  parts.push(circle(sx(-3.5), axisY, 7, { fill: color.purple, stroke: color.purple }));
  parts.push(text(sx(-3.5), axisY - 26, '-3.5', { anchor: 'middle', weight: 'bold', fill: color.purple, monospace: true }));
  parts.push(path(`M ${sx(-3.5)} ${axisY + 40} L ${sx(-4) + 4} ${axisY + 40}`, { stroke: color.red, strokeWidth: 2.5, arrow: 'arrow-red' }));
  parts.push(text(sx(-4) - 6, axisY + 64, 'floor = -4', { anchor: 'middle', weight: 'bold', fill: color.red }));
  parts.push(path(`M ${sx(-3.5)} ${axisY + 40} L ${sx(-3) - 4} ${axisY + 40}`, { stroke: color.blue, strokeWidth: 2.5, arrow: 'arrow-blue' }));
  parts.push(text(sx(-3) + 20, axisY + 64, 'truncate = ceil = -3', { anchor: 'start', weight: 'bold', fill: color.blue }));
  parts.push(circle(sx(3.5), axisY, 7, { fill: color.purple, stroke: color.purple }));
  parts.push(text(sx(3.5), axisY - 26, '+3.5 → truncate = floor = 3', { anchor: 'middle', size: 13, fill: color.purple }));
  return svg(width, height, parts.join('\n'), 'Truncation versus floor division');
}

function modClock() {
  const width = 820;
  const height = 350;
  const cx = 200;
  const cy = 200;
  const radius = 110;
  const m = 7;
  const position = (k) => {
    const angle = -Math.PI / 2 + (2 * Math.PI * k) / m;
    return [cx + radius * Math.cos(angle), cy + radius * Math.sin(angle)];
  };
  const parts = [
    text(24, 28, 'Negative remainders on the modular clock (m = 7)', { size: 18, weight: 'bold' }),
    text(24, 52, 'walking 3 steps backwards from 0 lands on 4, but the % operator returns -3', { size: 13, fill: color.muted }),
    circle(cx, cy, radius, { fill: 'none', stroke: color.border, strokeWidth: 2 }),
  ];
  for (let k = 1; k <= 3; k++) {
    const [x1, y1] = position(-(k - 1));
    const [x2, y2] = position(-k);
    const mx = (x1 + x2) / 2;
    const my = (y1 + y2) / 2;
    const ox = cx + (mx - cx) * 1.35;
    const oy = cy + (my - cy) * 1.35;
    parts.push(path(`M ${x1.toFixed(1)} ${y1.toFixed(1)} Q ${ox.toFixed(1)} ${oy.toFixed(1)} ${x2.toFixed(1)} ${y2.toFixed(1)}`, { stroke: color.orange, strokeWidth: 2, arrow: 'arrow' }));
  }
  for (let k = 0; k < m; k++) {
    const [x, y] = position(k);
    const fill = k === 4 ? color.greenFill : k === 0 ? color.blueFill : color.background;
    const stroke = k === 4 ? color.green : k === 0 ? color.blue : color.border;
    parts.push(circle(x, y, 22, { fill, stroke, strokeWidth: 2 }));
    parts.push(text(x, y + 1, String(k), { anchor: 'middle', size: 16, weight: 'bold', monospace: true }));
  }
  const lines = [
    ['-3 % 7', '== -3', color.red],
    ['((-3 % 7) + 7) % 7', '== 4', color.green],
    ['Math.floorMod(-3, 7)', '== 4', color.green],
    ['(a - b) % m', 'can be negative', color.red],
    ['(a - b + m) % m', 'safe when 0 ≤ a, b < m', color.green],
  ];
  lines.forEach(([code, result, fill], i) => {
    parts.push(text(400, 130 + i * 34, code, { monospace: true, size: 14 }));
    parts.push(text(590, 130 + i * 34, result, { monospace: true, size: 14, weight: 'bold', fill }));
  });
  return svg(width, height, parts.join('\n'), 'Modular clock');
}

function fastReaderTrace() {
  const values = ['␣', '␣', '1', '2', '␣', '-', '5', '\\n'];
  const steps = [
    { caption: 'skip', fills: { 0: color.grayFill, 1: color.grayFill }, markers: [{ index: 2, label: 'pos' }], note: 'skip bytes ≤ " " (spaces, \\n, \\r, \\t)' },
    { caption: "read '1'", fills: { 2: color.blueFill }, markers: [{ index: 3, label: 'pos' }], note: 'value = 0·10 − 1 = −1' },
    { caption: "read '2'", fills: { 2: color.blueFill, 3: color.blueFill }, markers: [{ index: 4, label: 'pos' }], note: 'value = −1·10 − 2 = −12' },
    { caption: 'stop', fills: { 2: color.greenFill, 3: color.greenFill }, markers: [{ index: 4, label: 'pos' }], note: 'not a digit → return −value = 12', noteColor: color.green },
    { caption: "read '-'", fills: { 4: color.grayFill, 5: color.yellowFill }, markers: [{ index: 6, label: 'pos' }], note: 'negative = true' },
    { caption: "read '5'", fills: { 5: color.yellowFill, 6: color.blueFill }, markers: [{ index: 7, label: 'pos' }], note: 'value = 0·10 − 5 = −5' },
    { caption: 'stop', fills: { 5: color.greenFill, 6: color.greenFill }, markers: [{ index: 7, label: 'pos' }], note: 'negative → return value = −5', noteColor: color.green },
  ];
  return arrayTrace({
    title: 'A fast reader parsing "  12 -5\\n" from its byte buffer',
    subtitle: 'digits are accumulated as a negative number so that −9223372036854775808 never overflows',
    values,
    steps,
    captionWidth: 90,
    noteWidth: 330,
    legendItems: [
      { label: 'skipped', fill: color.grayFill },
      { label: 'digits of the current number', fill: color.blueFill },
      { label: 'sign', fill: color.yellowFill },
      { label: 'number returned', fill: color.greenFill },
    ],
  });
}

function stressRun() {
  let state = 12345;
  const next = () => {
    state = (state * 1103515245 + 12345) % 2147483648;
    return state;
  };
  const brute = (a) => {
    let best = -Infinity;
    for (let l = 0; l < a.length; l++) {
      let sum = 0;
      for (let r = l; r < a.length; r++) {
        sum += a[r];
        best = Math.max(best, sum);
      }
    }
    return best;
  };
  const wrong = (a) => {
    let current = 0;
    let best = 0;
    for (const x of a) {
      current = Math.max(0, current + x);
      best = Math.max(best, current);
    }
    return best;
  };
  const rows = [];
  const rowFills = {};
  for (let seed = 1; seed <= 200; seed++) {
    const n = 1 + ((next() >> 16) % 4);
    const a = Array.from({ length: n }, () => ((next() >> 16) % 21) - 10);
    const expected = brute(a);
    const actual = wrong(a);
    const ok = expected === actual;
    rows.push([String(seed), `[${a.join(', ')}]`, String(expected), String(actual), ok ? 'OK' : 'MISMATCH → stop']);
    if (!ok) {
      rowFills[rows.length - 1] = color.redFill;
      break;
    }
  }
  return table({
    title: 'A stress run catching the "best = 0" Kadane bug',
    subtitle: 'random small inputs, brute force O(n³) vs candidate, stop at the first difference',
    columns: ['test', 'input', 'brute', 'candidate', 'verdict'],
    columnWidths: [70, 220, 90, 110, 180],
    rows,
    rowFills,
  });
}

export default {
  [`${base}/01-complexity-analysis/images/growth-rates.svg`]: growthChart(),
  [`${base}/01-complexity-analysis/images/kadane-trace.svg`]: kadaneTrace(),
  [`${base}/01-complexity-analysis/images/divide-and-conquer-levels.svg`]: recursionTree(),
  [`${base}/02-integer-overflow-and-modular-basics/images/int32-wraparound.svg`]: wraparound(),
  [`${base}/02-integer-overflow-and-modular-basics/images/truncation-vs-floor.svg`]: truncationVsFloor(),
  [`${base}/02-integer-overflow-and-modular-basics/images/modular-clock.svg`]: modClock(),
  [`${base}/03-fast-io-and-contest-templates/images/fast-reader-trace.svg`]: fastReaderTrace(),
  [`${base}/04-stress-testing/images/stress-run.svg`]: stressRun(),
};
