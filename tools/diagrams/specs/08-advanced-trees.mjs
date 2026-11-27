import { arrayTrace, circle, color, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/08-advanced-trees';

function rooted(parent) {
  const n = parent.length;
  const children = Array.from({ length: n }, () => []);
  parent.forEach((p, v) => {
    if (p >= 0) children[p].push(v);
  });
  const depth = Array(n).fill(0);
  const order = [];
  const stack = [0];
  while (stack.length) {
    const v = stack.pop();
    order.push(v);
    for (let i = children[v].length - 1; i >= 0; i--) {
      depth[children[v][i]] = depth[v] + 1;
      stack.push(children[v][i]);
    }
  }
  const size = Array(n).fill(1);
  for (let i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
  return { children, depth, order, size };
}

function lcaTable() {
  const parent = [-1, 0, 0, 1, 1, 3, 2, 5];
  const { depth } = rooted(parent);
  const levels = 3;
  const up = [parent.map((p, v) => (p < 0 ? v : p))];
  for (let k = 1; k < levels; k++) up.push(up[k - 1].map((x) => up[k - 1][x]));
  const rows = [];
  for (let k = 0; k < levels; k++) rows.push([`up[${k}] (${1 << k} step${k ? 's' : ''})`, up[k].join('  '), k === 0 ? 'parent (root points to itself)' : `up[${k}][v] = up[${k - 1}][up[${k - 1}][v]]`]);
  let u = 7;
  let v = 6;
  const diff = depth[u] - depth[v];
  let lifted = u;
  const jumps = [];
  for (let j = 0; j < levels; j++) {
    if ((diff >> j) & 1) {
      jumps.push(`up[${j}][${lifted}] = ${up[j][lifted]}`);
      lifted = up[j][lifted];
    }
  }
  rows.push(['equalise depths', `u = ${u} (depth ${depth[u]}), v = ${v} (depth ${depth[v]})`, `lift u by ${diff} = ${diff.toString(2)}₂: ${jumps.join(', ')}`]);
  u = lifted;
  for (let j = levels - 1; j >= 0; j--) {
    if (up[j][u] !== up[j][v]) {
      rows.push([`j = ${j}`, `up[${j}][${u}] = ${up[j][u]}, up[${j}][${v}] = ${up[j][v]}`, 'different: jump both']);
      u = up[j][u];
      v = up[j][v];
    } else {
      rows.push([`j = ${j}`, `up[${j}][${u}] = up[${j}][${v}] = ${up[j][u]}`, 'same: too far, keep u and v']);
    }
  }
  rows.push(['answer', `u = ${u}, v = ${v} are children of the LCA`, `lca(7, 6) = up[0][${u}] = ${up[0][u]}`]);
  return table({
    title: 'Binary lifting: jump tables and lca(7, 6)',
    subtitle: 'parents = [−, 0, 0, 1, 1, 3, 2, 5]; columns of up[k] are vertices 0..7',
    columns: ['row', 'values', 'meaning'],
    columnWidths: [200, 330, 380],
    rows,
    rowFills: { 3: color.blueFill, [rows.length - 1]: color.greenFill },
  });
}

function moTreePicture() {
  const flat = [0, 1, 2, 2, 3, 3, 1, 4, 5, 5, 4, 0];
  const first = {};
  const last = {};
  flat.forEach((v, i) => {
    if (first[v] === undefined) first[v] = i;
    last[v] = i;
  });
  const window = (l, r) => {
    const counts = {};
    for (let i = l; i <= r; i++) counts[flat[i]] = (counts[flat[i]] ?? 0) + 1;
    const fills = {};
    for (let i = 0; i < flat.length; i++) {
      if (i < l || i > r) continue;
      fills[i] = counts[flat[i]] === 1 ? color.greenFill : color.grayFill;
    }
    const once = Object.keys(counts).filter((v) => counts[v] === 1).map(Number);
    return { fills, once };
  };
  const a = window(last[2], first[5]);
  const b = window(first[1], first[3]);
  return arrayTrace({
    title: 'Mo on trees: a path is a range of the entry/exit order',
    subtitle: 'edges 0–1, 1–2, 1–3, 0–4, 4–5; every vertex appears at entry and at exit; inside the range, vertices seen once lie on the path',
    values: flat.map(String),
    steps: [
      { caption: 'order', values: flat.map(String), note: ['in(v) = first index, out(v) = last index'] },
      { caption: 'path 2 → 5', values: flat.map(String), fills: a.fills, note: [`range [out(2), in(5)] = [${last[2]}, ${first[5]}]`, `once: ${a.once.join(', ')} + lca 0 (outside)`], noteColor: color.green },
      { caption: 'path 1 → 3', values: flat.map(String), fills: b.fills, note: [`1 is an ancestor: [in(1), in(3)] = [${first[1]}, ${first[3]}]`, `once: ${b.once.join(', ')} (lca included)`], noteColor: color.green },
    ],
    captionWidth: 110,
    noteWidth: 360,
    legendItems: [
      { fill: color.greenFill, label: 'seen once → on the path' },
      { fill: color.grayFill, label: 'seen twice → entered and left, ignore' },
    ],
  });
}

function rerootingTable() {
  const parent = [-1, 0, 0, 2, 2, 2];
  const { depth, order, size } = rooted(parent);
  const n = parent.length;
  const down = Array(n).fill(0);
  for (let i = n - 1; i >= 0; i--) {
    const v = order[i];
    if (parent[v] >= 0) down[parent[v]] += down[v] + size[v];
  }
  const answer = Array(n).fill(0);
  answer[0] = down[0];
  for (const v of order) if (parent[v] >= 0) answer[v] = answer[parent[v]] + n - 2 * size[v];
  const rows = order.map((v) => [
    String(v),
    parent[v] < 0 ? '—' : String(parent[v]),
    String(size[v]),
    String(down[v]),
    parent[v] < 0 ? `${answer[v]} (= down)` : `${answer[parent[v]]} + ${n} − 2·${size[v]} = ${answer[v]}`,
  ]);
  return table({
    title: 'Rerooting: sum of distances from every vertex in two passes',
    subtitle: 'edges 0–1, 0–2, 2–3, 2–4, 2–5; pass 1 (bottom-up) at root 0, pass 2 (top-down) moves the root across each edge',
    columns: ['v', 'parent', 'size', 'down = Σ dist in subtree', 'answer = ans(parent) + n − 2·size'],
    columnWidths: [60, 90, 70, 250, 360],
    rows,
    rowFills: { 0: color.blueFill },
  });
}

function smallToLargeTable() {
  const parent = [-1, 0, 0, 0, 1, 1, 1, 2, 4, 4];
  const colours = [1, 2, 3, 1, 2, 4, 5, 3, 6, 2];
  const { order } = rooted(parent);
  const sets = colours.map((c) => new Set([c]));
  const rows = [];
  let moved = 0;
  let naive = 0;
  for (let i = order.length - 1; i > 0; i--) {
    const v = order[i];
    const p = parent[v];
    const small = sets[v].size <= sets[p].size;
    const from = small ? sets[v] : sets[p];
    const into = small ? sets[p] : sets[v];
    const before = `{${[...into].sort((x, y) => x - y).join(',')}}`;
    for (const c of from) into.add(c);
    moved += from.size;
    naive += sets[v].size;
    rows.push([`${v} → ${p}`, `${sets[v].size} vs ${sets[p].size}`, small ? 'child into parent' : 'swap, parent into child', `${from.size}`, `${before} ∪ {${[...from].sort((x, y) => x - y).join(',')}}`]);
    sets[p] = into;
  }
  rows.push(['total', '', '', `${moved} moved`, `always moving the child set: ${naive}`]);
  return table({
    title: 'Small-to-large: insert the smaller set into the larger one',
    subtitle: 'an element moves only into a set at least as large, so its set doubles each time: O(n log n) moves overall',
    columns: ['merge', 'sizes', 'direction', 'moved', 'larger set ∪ moved elements'],
    columnWidths: [90, 110, 210, 90, 380],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function hldPicture() {
  const parent = [-1, 0, 0, 0, 1, 1, 2, 3, 4, 4, 6, 6, 9];
  const { children, depth, size } = rooted(parent);
  const n = parent.length;
  const heavy = children.map((list) => list.reduce((best, c) => (best < 0 || size[c] > size[best] ? c : best), -1));
  const head = Array(n).fill(0);
  const pos = Array(n).fill(0);
  let next = 0;
  const heads = [0];
  while (heads.length) {
    const h = heads.pop();
    for (let v = h; v >= 0; v = heavy[v]) {
      head[v] = h;
      pos[v] = next++;
      for (const c of children[v]) if (c !== heavy[v]) heads.push(c);
    }
  }
  const segments = [];
  let a = 12;
  let b = 11;
  while (head[a] !== head[b]) {
    if (depth[head[a]] < depth[head[b]]) [a, b] = [b, a];
    segments.push([pos[head[a]], pos[a] + 1]);
    a = parent[head[a]];
  }
  if (depth[a] > depth[b]) [a, b] = [b, a];
  segments.push([pos[a], pos[b] + 1]);
  const onPath = new Set();
  for (const [l, r] of segments) for (let i = l; i < r; i++) onPath.add(i);
  const leafX = {};
  let slot = 0;
  const assign = (v) => {
    if (!children[v].length) {
      leafX[v] = slot++;
      return leafX[v];
    }
    const xs = children[v].map(assign);
    leafX[v] = (xs[0] + xs[xs.length - 1]) / 2;
    return leafX[v];
  };
  assign(0);
  const width = 860;
  const height = 470;
  const span = 520 / Math.max(1, slot - 1);
  const place = (v) => [60 + leafX[v] * span, 100 + depth[v] * 72];
  const chainColour = {};
  const palette = [[color.greenFill, color.green], [color.blueFill, color.blue], [color.purpleFill, color.purple], [color.yellowFill, color.orange], [color.redFill, color.red], [color.grayFill, color.muted]];
  let used = 0;
  for (let v = 0; v < n; v++) if (head[v] === v) chainColour[v] = palette[used++ % palette.length];
  const parts = [
    text(24, 28, 'Heavy-light decomposition: chains of heavy edges get consecutive positions', { size: 18, weight: 'bold' }),
    text(24, 52, 'heavy child = largest subtree (thick edges); a root path crosses O(log n) light edges, so a path is O(log n) ranges', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v < n; v++) {
    const [x1, y1] = place(parent[v]);
    const [x2, y2] = place(v);
    const isHeavy = heavy[parent[v]] === v;
    parts.push(line(x1, y1, x2, y2, { stroke: isHeavy ? chainColour[head[v]][1] : color.border, strokeWidth: isHeavy ? 5 : 1.5, dash: isHeavy ? undefined : '5 4' }));
  }
  for (let v = 0; v < n; v++) {
    const [x, y] = place(v);
    const [fill, stroke] = chainColour[head[v]];
    parts.push(circle(x, y, 18, { fill, stroke: onPath.has(pos[v]) ? color.text : stroke, strokeWidth: onPath.has(pos[v]) ? 3 : 1.5 }));
    parts.push(text(x, y + 1, String(v), { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
    parts.push(text(x + 22, y - 14, `p${pos[v]}`, { size: 10, monospace: true, fill: color.muted }));
  }
  const tableX = 640;
  parts.push(text(tableX, 100, 'positions', { size: 13, weight: 'bold' }));
  const byPos = Array(n);
  for (let v = 0; v < n; v++) byPos[pos[v]] = v;
  byPos.forEach((v, i) => {
    const [fill] = chainColour[head[v]];
    const y = 112 + i * 24;
    parts.push(rect(tableX, y, 44, 22, { fill, stroke: onPath.has(i) ? color.text : color.border, strokeWidth: onPath.has(i) ? 2 : 1, radius: 2 }));
    parts.push(text(tableX + 22, y + 12, String(v), { anchor: 'middle', size: 12, monospace: true }));
    parts.push(text(tableX + 52, y + 12, `p${i}`, { size: 11, monospace: true, fill: color.muted }));
  });
  parts.push(text(24, 440, `path 12 → 11 = ranges ${segments.map(([l, r]) => `[${l}, ${r})`).join(' + ')} (bold outlines)`, { size: 13, monospace: true, fill: color.text }));
  return svg(width, height, parts.join('\n'), 'Heavy-light decomposition');
}

export default {
  [`${base}/01-lca-and-binary-lifting/images/lifting-table.svg`]: lcaTable(),
  [`${base}/02-mo-on-trees/images/path-ranges.svg`]: moTreePicture(),
  [`${base}/03-rerooting/images/two-passes.svg`]: rerootingTable(),
  [`${base}/04-small-to-large/images/merges.svg`]: smallToLargeTable(),
  [`${base}/05-heavy-light-decomposition/images/chains.svg`]: hldPicture(),
};
