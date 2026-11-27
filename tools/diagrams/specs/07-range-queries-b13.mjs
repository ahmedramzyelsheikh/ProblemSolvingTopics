import { arrayTrace, color, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/07-range-queries';
const values = [5, 2, 8, 1, 9, 3, 7, 4];

function moTable() {
  const queries = [[0, 5], [7, 12], [1, 11], [3, 7], [6, 12], [2, 4], [9, 12], [4, 10]];
  const block = 3;
  const order = queries.map((_, i) => i).sort((a, b) => {
    const ba = Math.floor(queries[a][0] / block);
    const bb = Math.floor(queries[b][0] / block);
    if (ba !== bb) return ba - bb;
    return ba % 2 === 1 ? queries[b][1] - queries[a][1] : queries[a][1] - queries[b][1];
  });
  const cost = (sequence) => {
    let l = 0;
    let r = 0;
    let total = 0;
    for (const i of sequence) {
      total += Math.abs(queries[i][0] - l) + Math.abs(queries[i][1] - r);
      [l, r] = queries[i];
    }
    return total;
  };
  let l = 0;
  let r = 0;
  const rows = order.map((i, step) => {
    const [ql, qr] = queries[i];
    const moves = Math.abs(ql - l) + Math.abs(qr - r);
    const row = [String(step + 1), `q${i} = [${ql}, ${qr})`, String(Math.floor(ql / block)), `${l} → ${ql}`, `${r} → ${qr}`, String(moves)];
    [l, r] = [ql, qr];
    return row;
  });
  rows.push(['', 'total', '', '', '', `${cost(order)} (input order: ${cost(queries.map((_, i) => i))})`]);
  const fills = {};
  order.forEach((i, step) => {
    if (Math.floor(queries[i][0] / block) % 2 === 1) fills[step] = color.blueFill;
  });
  fills[rows.length - 1] = color.greenFill;
  return table({
    title: "Mo's algorithm: sort offline queries so the window moves little",
    subtitle: 'n = 12, block = 3; sort by block of l, then r ascending in even blocks and descending in odd blocks (blue rows)',
    columns: ['#', 'query', 'block', 'L moves', 'R moves', 'pointer steps'],
    columnWidths: [50, 150, 70, 110, 110, 300],
    rows,
    rowFills: fills,
  });
}

function treeLayout(depthCount, width, top, gap) {
  return (depth, slot) => {
    const span = width / (1 << depth);
    return [40 + span * slot + span / 2, top + depth * gap];
  };
}

function persistentPicture() {
  const a = [5, 2, 8, 1];
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Persistent segment tree: an update copies one root-to-leaf path', { size: 18, weight: 'bold' }),
    text(24, 52, 'version 1 = version 0 with a[2] set to 6; the new nodes (orange) point to the untouched subtrees of version 0', { size: 13, fill: color.muted }),
  ];
  const old = {
    root: { x: 230, y: 110, label: String(a.reduce((s, v) => s + v, 0)), range: '[0,4)' },
    left: { x: 130, y: 200, label: String(a[0] + a[1]), range: '[0,2)' },
    right: { x: 330, y: 200, label: String(a[2] + a[3]), range: '[2,4)' },
    l0: { x: 80, y: 290, label: String(a[0]), range: '[0,1)' },
    l1: { x: 180, y: 290, label: String(a[1]), range: '[1,2)' },
    l2: { x: 280, y: 290, label: String(a[2]), range: '[2,3)' },
    l3: { x: 380, y: 290, label: String(a[3]), range: '[3,4)' },
  };
  const fresh = {
    root: { x: 620, y: 110, label: String(a[0] + a[1] + 6 + a[3]), range: '[0,4)' },
    right: { x: 620, y: 200, label: String(6 + a[3]), range: '[2,4)' },
    l2: { x: 560, y: 290, label: '6', range: '[2,3)' },
  };
  const edge = (p, q, options) => parts.push(line(p.x, p.y + 18, q.x, q.y - 18, options));
  edge(old.root, old.left, { stroke: color.border });
  edge(old.root, old.right, { stroke: color.border });
  edge(old.left, old.l0, { stroke: color.border });
  edge(old.left, old.l1, { stroke: color.border });
  edge(old.right, old.l2, { stroke: color.border });
  edge(old.right, old.l3, { stroke: color.border });
  edge(fresh.root, fresh.right, { stroke: color.orange, strokeWidth: 2 });
  edge(fresh.right, fresh.l2, { stroke: color.orange, strokeWidth: 2 });
  edge(fresh.root, old.left, { stroke: color.blue, strokeWidth: 2, dash: '6 4' });
  edge(fresh.right, old.l3, { stroke: color.blue, strokeWidth: 2, dash: '6 4' });
  const node = (n, fill, stroke) => {
    parts.push(rect(n.x - 32, n.y - 18, 64, 36, { fill, stroke, strokeWidth: 2 }));
    parts.push(text(n.x, n.y - 3, n.label, { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
    parts.push(text(n.x, n.y + 11, n.range, { anchor: 'middle', size: 10, monospace: true, fill: color.muted }));
  };
  Object.values(old).forEach((n) => node(n, color.background, color.border));
  Object.values(fresh).forEach((n) => node(n, color.yellowFill, color.orange));
  parts.push(text(old.root.x, 76, 'root[0]', { anchor: 'middle', size: 13, weight: 'bold' }));
  parts.push(text(fresh.root.x, 76, 'root[1]', { anchor: 'middle', size: 13, weight: 'bold', fill: color.orange }));
  parts.push(text(24, 350, 'set(root[0], 2, 6) creates log₂ n + 1 = 3 nodes; every other node is shared (blue dashed edges)', { size: 13, fill: color.text }));
  parts.push(text(24, 374, 'query(root[0], 0, 4) = 16 and query(root[1], 0, 4) = 14 both stay answerable forever', { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Persistent segment tree path copying');
}

function dynamicPicture() {
  const width = 860;
  const height = 432;
  const size = 16;
  const points = { 3: 2, 12: 5 };
  const parts = [
    text(24, 28, 'Dynamic segment tree: create nodes only on the paths you touch', { size: 18, weight: 'bold' }),
    text(24, 52, 'coordinates [0, 16); add(3, +2) and add(12, +5) create 1 + 4 + 4 = 9 nodes instead of 31; dashed slots never exist', { size: 13, fill: color.muted }),
  ];
  const position = treeLayout(5, 780, 96, 62);
  const created = new Map();
  for (const [p, d] of Object.entries(points)) {
    for (let depth = 0; depth <= 4; depth++) {
      const slot = Math.floor(Number(p) / (size >> depth));
      const key = `${depth},${slot}`;
      created.set(key, (created.get(key) ?? 0) + d);
    }
  }
  for (let depth = 1; depth <= 4; depth++) {
    for (let slot = 0; slot < 1 << depth; slot++) {
      const [x1, y1] = position(depth - 1, slot >> 1);
      const [x2, y2] = position(depth, slot);
      const on = created.has(`${depth},${slot}`);
      parts.push(line(x1, y1 + 14, x2, y2 - 14, { stroke: on ? color.green : color.border, strokeWidth: on ? 2 : 1, dash: on ? undefined : '3 4' }));
    }
  }
  for (let depth = 0; depth <= 4; depth++) {
    for (let slot = 0; slot < 1 << depth; slot++) {
      const [x, y] = position(depth, slot);
      const key = `${depth},${slot}`;
      const on = created.has(key);
      const w = depth === 4 ? 40 : 60;
      parts.push(rect(x - w / 2, y - 14, w, 28, { fill: on ? color.greenFill : color.background, stroke: on ? color.green : color.border, strokeWidth: on ? 2 : 1, dash: on ? undefined : '3 3' }));
      if (on) parts.push(text(x, y + 1, String(created.get(key)), { anchor: 'middle', size: 12, weight: 'bold', monospace: true }));
      if (depth < 3) {
        const lo = slot * (size >> depth);
        parts.push(text(x, y + 26, `[${lo},${lo + (size >> depth)})`, { anchor: 'middle', size: 10, monospace: true, fill: color.muted }));
      }
    }
  }
  parts.push(text(24, 410, 'nodes = O(updates · log(range)); with coordinates up to 10¹⁸ each update creates about 60 nodes', { size: 13, fill: color.text }));
  return svg(width, height, parts.join('\n'), 'Dynamic segment tree');
}

function mergingTable() {
  const rows = [
    ['[0, 8)', 'yes', 'yes', 'both exist: recurse into both halves'],
    ['[0, 4)', 'yes', 'yes', 'both exist: recurse'],
    ['[0, 2)', 'yes', 'yes', 'both exist: recurse'],
    ['[0, 1)', '—', '—', 'both empty: nothing'],
    ['[1, 2)', 'count 2', 'count 1', 'leaf in both: count = 3'],
    ['[2, 4)', '—', '—', 'both empty: nothing'],
    ['[4, 8)', 'yes', 'yes', 'both exist: recurse'],
    ['[4, 6)', 'yes (value 5)', '—', 'only A: reuse A’s subtree, O(1)'],
    ['[6, 8)', '—', 'yes (value 6)', 'only B: reuse B’s subtree, O(1)'],
  ];
  return table({
    title: 'Segment tree merging: A = {1, 1, 5}, B = {1, 6} over values [0, 8)',
    subtitle: 'merge(a, b) recurses only where both trees have a node; each such node is then dropped, so all merges together cost O(n log n)',
    columns: ['node', 'in A', 'in B', 'action'],
    columnWidths: [110, 150, 150, 440],
    rows,
    rowFills: { 4: color.greenFill, 7: color.blueFill, 8: color.blueFill },
  });
}

function beatsTable() {
  const rows = [
    ['max1 ≤ x', 'nothing is above x', 'return: the update does nothing here'],
    ['max2 < x < max1', 'only the max1 copies change', 'tag: sum −= (max1 − x) · cnt, max1 = x'],
    ['x ≤ max2', 'two or more distinct values change', 'push, recurse into both children, pull'],
    ['example node [7, 7, 4, 2]', 'max1 = 7 (cnt 2), max2 = 4, sum = 20', ''],
    ['chmin(5)', '4 < 5 < 7: tag case', 'sum = 20 − 2 · 2 = 16, max1 = 5'],
    ['chmin(3)', '3 ≤ max2 = 4: recurse', 'distinct values merge: amortised cost'],
  ];
  return table({
    title: 'Segment tree beats: range chmin with the second maximum',
    subtitle: 'every node keeps max1, max2 (strict second max) and the count of max1; chmax mirrors it with min1, min2',
    columns: ['case', 'meaning', 'action'],
    columnWidths: [220, 300, 380],
    rows,
    rowFills: { 0: color.grayFill, 1: color.greenFill, 2: color.yellowFill, 4: color.greenFill, 5: color.yellowFill },
  });
}

function mergeSortTreePicture() {
  const n = values.length;
  const width = 860;
  const height = 420;
  const left = 1;
  const right = 7;
  const x = 5;
  const parts = [
    text(24, 28, `Merge sort tree: count values < ${x} in [${left}, ${right})`, { size: 18, weight: 'bold' }),
    text(24, 52, 'each node keeps its range sorted; a query binary-searches the O(log n) covering nodes: O(log² n)', { size: 13, fill: color.muted }),
  ];
  const position = treeLayout(4, 780, 96, 82);
  const cover = [];
  const visit = (depth, slot) => {
    const lo = slot * (n >> depth);
    const hi = lo + (n >> depth);
    if (hi <= left || right <= lo) return;
    if (left <= lo && hi <= right) {
      cover.push(`${depth},${slot}`);
      return;
    }
    visit(depth + 1, 2 * slot);
    visit(depth + 1, 2 * slot + 1);
  };
  visit(0, 0);
  for (let depth = 1; depth <= 3; depth++) {
    for (let slot = 0; slot < 1 << depth; slot++) {
      const [x1, y1] = position(depth - 1, slot >> 1);
      const [x2, y2] = position(depth, slot);
      parts.push(line(x1, y1 + 15, x2, y2 - 15, { stroke: color.border }));
    }
  }
  let total = 0;
  const pieces = [];
  for (let depth = 0; depth <= 3; depth++) {
    for (let slot = 0; slot < 1 << depth; slot++) {
      const [cx, cy] = position(depth, slot);
      const lo = slot * (n >> depth);
      const sorted = values.slice(lo, lo + (n >> depth)).sort((p, q) => p - q);
      const on = cover.includes(`${depth},${slot}`);
      const w = Math.max(44, sorted.length * 20 + 16);
      parts.push(rect(cx - w / 2, cy - 15, w, 30, { fill: on ? color.greenFill : color.background, stroke: on ? color.green : color.border, strokeWidth: on ? 2 : 1 }));
      parts.push(text(cx, cy + 1, sorted.join(' '), { anchor: 'middle', size: 13, monospace: true, weight: on ? 'bold' : 'normal' }));
      parts.push(text(cx, cy + 27, `[${lo},${lo + (n >> depth)})`, { anchor: 'middle', size: 10, monospace: true, fill: color.muted }));
      if (on) {
        const c = sorted.filter((v) => v < x).length;
        total += c;
        pieces.push(c);
      }
    }
  }
  parts.push(text(24, 396, `lower_bound(${x}) in each green node: ${pieces.join(' + ')} = ${total}`, { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Merge sort tree');
}

function waveletPicture() {
  const bits = 4;
  let current = values.slice();
  let l = 1;
  let r = 6;
  let k = 2;
  const steps = [];
  let answer = 0;
  for (let level = bits - 1; level >= 0; level--) {
    const bit = (v) => (v >> level) & 1;
    const fills = {};
    const strokes = {};
    current.forEach((v, i) => {
      fills[i] = bit(v) ? color.blueFill : color.greenFill;
      if (i >= l && i < r) strokes[i] = color.orange;
    });
    const zeros = current.filter((v) => !bit(v)).length;
    const zl = current.slice(0, l).filter((v) => !bit(v)).length;
    const zr = current.slice(0, r).filter((v) => !bit(v)).length;
    const inside = zr - zl;
    let note;
    if (k < inside) {
      note = [`bit ${level}: ${inside} zeros in [${l},${r}) > k = ${k}`, `go to zeros → [${zl},${zr})`];
      [l, r] = [zl, zr];
    } else {
      note = [`bit ${level}: ${inside} zeros in [${l},${r}) ≤ k = ${k}`, `answer bit 1, k = ${k - inside} → ones`];
      k -= inside;
      answer |= 1 << level;
      [l, r] = [zeros + (l - zl), zeros + (r - zr)];
    }
    steps.push({ caption: `level ${level}`, values: current.map((v) => `${v}:${bit(v)}`), fills, strokes, note });
    current = [...current.filter((v) => !bit(v)), ...current.filter((v) => bit(v))];
  }
  steps.push({ caption: 'result', values: current.map(String), note: [`kth_smallest(1, 6, 2) = ${answer}`, 'sorted [2, 8, 1, 9, 3] → 1 2 3 8 9'], noteColor: color.green });
  return arrayTrace({
    title: 'Wavelet matrix: one stable 0/1 partition per bit, top bit first',
    subtitle: 'cell = value:bit; zeros (green) move to the front keeping order; orange border = where the query range [1, 6) lands',
    values: values.map(String),
    steps,
    cellWidth: 52,
    captionWidth: 90,
    noteWidth: 340,
    legendItems: [
      { fill: color.greenFill, label: 'bit 0 → goes to the zero part' },
      { fill: color.blueFill, label: 'bit 1 → goes to the one part' },
    ],
  });
}

export default {
  [`${base}/07-mo-algorithm/images/query-order.svg`]: moTable(),
  [`${base}/08-persistent-segment-tree/images/path-copy.svg`]: persistentPicture(),
  [`${base}/09-dynamic-segment-tree/images/created-nodes.svg`]: dynamicPicture(),
  [`${base}/10-segment-tree-merging/images/merge-walk.svg`]: mergingTable(),
  [`${base}/11-segment-tree-beats/images/chmin-cases.svg`]: beatsTable(),
  [`${base}/12-merge-sort-tree/images/count-less.svg`]: mergeSortTreePicture(),
  [`${base}/13-wavelet-tree/images/levels.svg`]: waveletPicture(),
};
