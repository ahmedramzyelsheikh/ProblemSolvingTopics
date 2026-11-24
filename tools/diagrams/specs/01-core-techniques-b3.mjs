import { arrayTrace, color, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/01-core-techniques';

function activitySelection() {
  const intervals = [[1, 4], [3, 5], [0, 6], [5, 7], [3, 9], [5, 9], [6, 10], [8, 11], [8, 12], [2, 14], [12, 16]];
  const sorted = intervals.map((iv, k) => ({ start: iv[0], end: iv[1], id: k })).sort((a, b) => a.end - b.end);
  const width = 840;
  const rowHeight = 28;
  const top = 76;
  const unit = 34;
  const x0 = 60;
  const sx = (t) => x0 + t * unit;
  const height = top + sorted.length * rowHeight + 70;
  const parts = [
    text(24, 28, 'Activity selection: always keep the interval that ends first', { size: 18, weight: 'bold' }),
    text(24, 52, 'sorted by end time; take an interval if it starts after the last taken one ends', { size: 13, fill: color.muted }),
  ];
  let freeFrom = -Infinity;
  let taken = 0;
  sorted.forEach((iv, row) => {
    const y = top + row * rowHeight;
    const ok = iv.start >= freeFrom;
    if (ok) {
      taken++;
      freeFrom = iv.end;
    }
    parts.push(rect(sx(iv.start), y, (iv.end - iv.start) * unit, 20, {
      fill: ok ? color.greenFill : color.redFill,
      stroke: ok ? color.green : color.red,
      radius: 4,
      dash: ok ? undefined : '4 3',
    }));
    parts.push(text(sx(iv.start) + 6, y + 10, `[${iv.start}, ${iv.end})`, { size: 11, monospace: true }));
    parts.push(text(sx(17) + 10, y + 10, ok ? `take (free from ${iv.end})` : `skip: starts before ${freeFrom}`, {
      size: 12, monospace: true, fill: ok ? color.green : color.red,
    }));
  });
  const axisY = top + sorted.length * rowHeight + 10;
  parts.push(line(sx(0), axisY, sx(16.6), axisY, { stroke: color.text, arrow: 'arrow' }));
  for (let t = 0; t <= 16; t += 2) parts.push(text(sx(t), axisY + 16, String(t), { anchor: 'middle', size: 11, monospace: true, fill: color.muted }));
  parts.push(text(24, height - 18, `${taken} intervals taken — the maximum possible`, { size: 14, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Activity selection');
}

function coinCounterexample() {
  const fewest = (coins, amount) => {
    const best = Array(amount + 1).fill(Infinity);
    const choice = Array(amount + 1).fill(0);
    best[0] = 0;
    for (let v = 1; v <= amount; v++) {
      for (const c of coins) {
        if (c <= v && best[v - c] + 1 < best[v]) {
          best[v] = best[v - c] + 1;
          choice[v] = c;
        }
      }
    }
    const used = [];
    for (let v = amount; v > 0; v -= choice[v]) used.push(choice[v]);
    return used;
  };
  const greedy = (coins, amount) => {
    const used = [];
    for (const c of [...coins].sort((a, b) => b - a)) {
      while (amount >= c) {
        used.push(c);
        amount -= c;
      }
    }
    return used;
  };
  const cases = [[[1, 5, 10, 25], 63], [[1, 5, 10, 25], 41], [[1, 3, 4], 6], [[1, 15, 25], 30], [[1, 7, 10], 14]];
  const rows = [];
  const rowFills = {};
  cases.forEach(([coins, amount], k) => {
    const g = greedy(coins, amount);
    const o = fewest(coins, amount);
    rows.push([`{${coins.join(', ')}}`, String(amount), `${g.join('+')} (${g.length})`, `${o.join('+')} (${o.length})`, g.length === o.length ? 'optimal' : 'WRONG']);
    if (g.length !== o.length) rowFills[k] = color.redFill;
  });
  return table({
    title: 'Greedy coin change: correct only for some coin systems',
    subtitle: 'largest coin first is optimal for canonical systems (like 1, 5, 10, 25) and fails for others',
    columns: ['coins', 'amount', 'greedy', 'optimal', 'verdict'],
    columnWidths: [130, 80, 200, 170, 100],
    rows,
    rowFills,
  });
}

function bitTricks() {
  const width8 = (x) => (x & 0xff).toString(2).padStart(8, '0').split('');
  const x = 0b10110100;
  const rowsSpec = [
    ['x', x, 'x = 180'],
    ['x − 1', x - 1, 'lowest 1 becomes 0, the zeros below become 1'],
    ['x & (x − 1)', x & (x - 1), 'clears the lowest set bit (popcount loop)'],
    ['−x = ~x + 1', -x, "two's complement: flip everything, add 1"],
    ['x & −x', x & -x, 'isolates the lowest set bit (= 4)'],
    ['x | (x + 1)', x | (x + 1), 'sets the lowest zero bit'],
  ];
  const steps = rowsSpec.map(([caption, value, note]) => {
    const bits = width8(value);
    const fills = {};
    bits.forEach((b, i) => {
      if (b === '1') fills[i] = color.blueFill;
    });
    return { caption, values: bits, fills, note };
  });
  steps[2].fills = Object.fromEntries(Object.entries(steps[2].fills).map(([k]) => [k, color.greenFill]));
  steps[4].fills = Object.fromEntries(Object.entries(steps[4].fills).map(([k]) => [k, color.greenFill]));
  return arrayTrace({
    title: 'Bit tricks around the lowest set bit',
    subtitle: 'shown on 8 bits; the same identities hold for 32- and 64-bit integers',
    values: width8(x),
    indexLabels: [7, 6, 5, 4, 3, 2, 1, 0].map((b) => `b${b}`),
    steps,
    cellWidth: 36,
    captionWidth: 130,
    noteWidth: 390,
  });
}

function submaskTrace() {
  const mask = 0b1011;
  const bits = (v) => v.toString(2).padStart(4, '0').split('');
  const steps = [];
  for (let sub = mask; ; sub = (sub - 1) & mask) {
    const fills = {};
    bits(sub).forEach((b, i) => {
      if (b === '1') fills[i] = color.greenFill;
    });
    bits(mask).forEach((b, i) => {
      if (b === '0') fills[i] = color.grayFill;
    });
    const next = (sub - 1) & mask;
    steps.push({
      caption: `sub = ${sub}`,
      values: bits(sub),
      fills,
      note: sub === 0 ? 'sub = 0 → stop' : `(${sub} − 1) & ${mask} = ${((sub - 1) >>> 0).toString(2).slice(-4).padStart(4, '0')} & 1011 = ${next.toString(2).padStart(4, '0')}`,
      noteColor: sub === 0 ? color.green : color.text,
    });
    if (sub === 0) break;
  }
  return arrayTrace({
    title: 'Enumerating the submasks of 1011',
    subtitle: 'sub = (sub − 1) & mask visits every submask exactly once, in decreasing order; grey bits are never set',
    values: bits(mask),
    indexLabels: ['b3', 'b2', 'b1', 'b0'],
    steps,
    cellWidth: 40,
    captionWidth: 100,
    noteWidth: 360,
  });
}

function subsetsTree() {
  const a = [1, 2, 3];
  const width = 860;
  const height = 360;
  const parts = [
    text(24, 28, 'Backtracking tree for the subsets of [1, 2, 3]', { size: 18, weight: 'bold' }),
    text(24, 52, 'each level decides one element: skip it (left) or take it (right); every leaf is one subset', { size: 13, fill: color.muted }),
  ];
  const levelY = (d) => 90 + d * 76;
  const nodes = [];
  const walk = (depth, index, path, xLeft, xRight) => {
    const x = (xLeft + xRight) / 2;
    nodes.push({ depth, x, path: [...path] });
    if (depth === a.length) return x;
    const mid = (xLeft + xRight) / 2;
    const lx = walk(depth + 1, index * 2, path, xLeft, mid);
    path.push(a[depth]);
    const rx = walk(depth + 1, index * 2 + 1, path, mid, xRight);
    path.pop();
    parts.push(line(x, levelY(depth) + 16, lx, levelY(depth + 1) - 16, { stroke: color.muted }));
    parts.push(line(x, levelY(depth) + 16, rx, levelY(depth + 1) - 16, { stroke: color.blue }));
    parts.push(text((x + lx) / 2 - 18, (levelY(depth) + levelY(depth + 1)) / 2, `skip ${a[depth]}`, { anchor: 'middle', size: 11, fill: color.muted }));
    parts.push(text((x + rx) / 2 + 18, (levelY(depth) + levelY(depth + 1)) / 2, `take ${a[depth]}`, { anchor: 'middle', size: 11, fill: color.blue }));
    return x;
  };
  walk(0, 0, [], 20, width - 20);
  for (const node of nodes) {
    const leaf = node.depth === a.length;
    const label = `{${node.path.join(',')}}`;
    const w = Math.max(44, label.length * 9 + 12);
    parts.push(rect(node.x - w / 2, levelY(node.depth) - 15, w, 30, {
      fill: leaf ? color.greenFill : color.background,
      stroke: leaf ? color.green : color.border,
      radius: 6,
    }));
    parts.push(text(node.x, levelY(node.depth) + 1, label, { anchor: 'middle', size: 13, monospace: true }));
  }
  parts.push(text(24, height - 14, '2³ = 8 leaves, 2⁴ − 1 = 15 calls: O(2ⁿ · n) to output all subsets', { size: 13, weight: 'bold', fill: color.purple }));
  return svg(width, height, parts.join('\n'), 'Subsets recursion tree');
}

function fourQueens() {
  const n = 4;
  const states = [];
  const board = [];
  const safe = (row, col) => board.every((c, r) => c !== col && Math.abs(c - col) !== row - r);
  const solve = (row) => {
    if (row === n) {
      states.push({ board: [...board], kind: 'solution' });
      return true;
    }
    for (let col = 0; col < n; col++) {
      if (!safe(row, col)) continue;
      board.push(col);
      states.push({ board: [...board], kind: 'place' });
      if (solve(row + 1)) return true;
      board.pop();
      states.push({ board: [...board], kind: 'backtrack', removed: [row, col] });
    }
    if (row < n) states.push({ board: [...board], kind: 'dead', row });
    return false;
  };
  solve(0);
  const shown = states.filter((s) => s.kind !== 'dead');
  const cell = 18;
  const boardSize = cell * n;
  const perRow = 6;
  const gapX = 128;
  const gapY = 132;
  const width = 40 + perRow * gapX;
  const rows = Math.ceil(shown.length / perRow);
  const height = 80 + rows * gapY + 10;
  const parts = [
    text(24, 28, 'Backtracking on 4 queens', { size: 18, weight: 'bold' }),
    text(24, 52, 'place a queen in the first safe column of each row; when a row has no safe column, undo the previous queen', { size: 13, fill: color.muted }),
  ];
  shown.forEach((state, k) => {
    const ox = 30 + (k % perRow) * gapX;
    const oy = 74 + Math.floor(k / perRow) * gapY;
    for (let r = 0; r < n; r++) {
      for (let c = 0; c < n; c++) {
        const dark = (r + c) % 2 === 1;
        parts.push(rect(ox + c * cell, oy + r * cell, cell, cell, { fill: dark ? color.grayFill : color.background, radius: 0 }));
      }
    }
    state.board.forEach((c, r) => {
      const last = r === state.board.length - 1 && state.kind === 'place';
      parts.push(text(ox + c * cell + cell / 2, oy + r * cell + cell / 2 + 1, '♛', { anchor: 'middle', size: 14, fill: state.kind === 'solution' ? color.green : last ? color.blue : color.text }));
    });
    if (state.kind === 'backtrack') {
      const [r, c] = state.removed;
      parts.push(text(ox + c * cell + cell / 2, oy + r * cell + cell / 2 + 1, '✕', { anchor: 'middle', size: 14, fill: color.red }));
    }
    const label = state.kind === 'place' ? `${k + 1}. place row ${state.board.length - 1}` : state.kind === 'backtrack' ? `${k + 1}. undo row ${state.removed[0]}` : `${k + 1}. solution`;
    parts.push(text(ox, oy + boardSize + 16, label, { size: 11, monospace: true, fill: state.kind === 'backtrack' ? color.red : state.kind === 'solution' ? color.green : color.text }));
  });
  return svg(width, height, parts.join('\n'), 'Four queens backtracking');
}

function mitmHalves() {
  const a = [3, 5, 2, 7];
  const target = 10;
  const sums = (xs) => {
    const out = [0];
    for (const x of xs) {
      const size = out.length;
      for (let k = 0; k < size; k++) out.push(out[k] + x);
    }
    return out.sort((p, q) => p - q);
  };
  const left = sums(a.slice(0, 2));
  const right = sums(a.slice(2));
  const steps = [];
  steps.push({ caption: 'left sums', values: [...left.map(String), ''], fills: Object.fromEntries(left.map((_, i) => [i, color.blueFill])), note: `all subsets of [${a.slice(0, 2).join(', ')}], sorted` });
  steps.push({ caption: 'right sums', values: [...right.map(String), ''], fills: Object.fromEntries(right.map((_, i) => [i, color.yellowFill])), note: `all subsets of [${a.slice(2).join(', ')}], sorted` });
  let i = 0;
  let j = right.length - 1;
  let found = 0;
  while (i < left.length && j >= 0) {
    const sum = left[i] + right[j];
    const hit = sum === target;
    if (hit) found++;
    steps.push({
      caption: `L[${i}] + R[${j}]`,
      values: [String(left[i]), '+', String(right[j]), '=', String(sum)],
      fills: { 0: color.blueFill, 2: color.yellowFill, 4: hit ? color.greenFill : color.background },
      note: hit ? `= ${target} → count ${found}, move both` : sum < target ? `< ${target} → i++` : `> ${target} → j--`,
      noteColor: hit ? color.green : color.text,
    });
    if (hit) {
      i++;
      j--;
    } else if (sum < target) {
      i++;
    } else {
      j--;
    }
  }
  return arrayTrace({
    title: `Meet in the middle: subsets of [${a.join(', ')}] with sum ${target}`,
    subtitle: 'enumerate each half (2^(n/2) sums), sort, then combine the halves with two pointers or binary search',
    values: [...left.map(String), ''],
    indexLabels: [...left.map((_, k) => String(k)), ''],
    steps,
    cellWidth: 44,
    captionWidth: 120,
    noteWidth: 300,
  });
}

function mitmCost() {
  const rows = [20, 30, 40, 50].map((n) => {
    const full = 2 ** n;
    const half = 2 * 2 ** (n / 2) * (n / 2);
    const fmt = (v) => (v >= 1e6 ? v.toExponential(1).replace('e+', ' · 10^') : String(v));
    return [String(n), fmt(full), fmt(half), full > 1e9 ? 'too slow' : 'fast', half > 1e9 ? 'too slow' : 'fast'];
  });
  return table({
    title: 'Why splitting in half works: 2ⁿ versus 2 · 2^(n/2) · n/2',
    subtitle: 'brute force over all subsets vs meet in the middle (enumerate + sort both halves)',
    columns: ['n', '2ⁿ', 'MITM ≈ 2^(n/2+1) · n/2', 'brute force', 'meet in the middle'],
    columnWidths: [60, 160, 210, 120, 160],
    rows,
    rowFills: { 2: color.greenFill },
  });
}

export default {
  [`${base}/09-greedy/images/activity-selection.svg`]: activitySelection(),
  [`${base}/09-greedy/images/coin-counterexample.svg`]: coinCounterexample(),
  [`${base}/10-bit-manipulation/images/bit-tricks.svg`]: bitTricks(),
  [`${base}/10-bit-manipulation/images/submask-enumeration.svg`]: submaskTrace(),
  [`${base}/11-recursion-and-backtracking/images/subsets-tree.svg`]: subsetsTree(),
  [`${base}/11-recursion-and-backtracking/images/four-queens.svg`]: fourQueens(),
  [`${base}/12-meet-in-the-middle/images/halves.svg`]: mitmHalves(),
  [`${base}/12-meet-in-the-middle/images/cost.svg`]: mitmCost(),
};
