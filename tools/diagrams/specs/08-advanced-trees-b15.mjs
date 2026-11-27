import { arrayTrace, circle, color, line, path, svg, table, text } from '../lib.mjs';

const base = 'topics/08-advanced-trees';
const parent = [-1, 0, 0, 1, 1, 3, 3, 5, 2, 8, 8, 10, 10, 12, 4];
const n = parent.length;
const children = Array.from({ length: n }, () => []);
parent.forEach((p, v) => {
  if (p >= 0) children[p].push(v);
});
const depth = Array(n).fill(0);
for (let v = 1; v < n; v++) depth[v] = depth[parent[v]] + 1;
const adjacency = Array.from({ length: n }, () => []);
parent.forEach((p, v) => {
  if (p >= 0) {
    adjacency[p].push(v);
    adjacency[v].push(p);
  }
});

function layout(top, gap, width, left) {
  const slot = {};
  let next = 0;
  const assign = (v) => {
    if (!children[v].length) {
      slot[v] = next++;
      return slot[v];
    }
    const xs = children[v].map(assign);
    slot[v] = (xs[0] + xs[xs.length - 1]) / 2;
    return slot[v];
  };
  assign(0);
  const span = width / Math.max(1, next - 1);
  return (v) => [left + slot[v] * span, top + depth[v] * gap];
}

function centroidPicture() {
  const removed = Array(n).fill(false);
  const level = Array(n).fill(0);
  const order = [];
  const pending = [[0, 0]];
  while (pending.length) {
    const [start, lvl] = pending.pop();
    const comp = [start];
    const par = { [start]: -1 };
    for (let i = 0; i < comp.length; i++) {
      for (const c of adjacency[comp[i]]) {
        if (!removed[c] && c !== par[comp[i]]) {
          par[c] = comp[i];
          comp.push(c);
        }
      }
    }
    const size = {};
    for (const v of comp) size[v] = 1;
    for (let i = comp.length - 1; i > 0; i--) size[par[comp[i]]] += size[comp[i]];
    let c = start;
    for (let moved = true; moved;) {
      moved = false;
      for (const x of adjacency[c]) {
        if (!removed[x] && x !== par[c] && size[x] * 2 > comp.length) {
          c = x;
          moved = true;
          break;
        }
      }
    }
    level[c] = lvl;
    order.push([c, lvl, comp.length]);
    removed[c] = true;
    for (const x of adjacency[c]) if (!removed[x]) pending.push([x, lvl + 1]);
  }
  const fills = [[color.redFill, color.red], [color.blueFill, color.blue], [color.greenFill, color.green], [color.yellowFill, color.orange], [color.purpleFill, color.purple]];
  const place = layout(100, 58, 560, 60);
  const width = 860;
  const height = 470;
  const parts = [
    text(24, 28, 'Centroid decomposition: remove a centroid, recurse on the pieces', { size: 18, weight: 'bold' }),
    text(24, 52, 'a centroid leaves pieces of size ≤ half; colour = level in the centroid tree, at most ⌊log₂ n⌋ + 1 levels', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v < n; v++) {
    const [x1, y1] = place(parent[v]);
    const [x2, y2] = place(v);
    parts.push(line(x1, y1, x2, y2, { stroke: color.border, strokeWidth: 1.5 }));
  }
  for (let v = 0; v < n; v++) {
    const [x, y] = place(v);
    const [fill, stroke] = fills[level[v] % fills.length];
    parts.push(circle(x, y, 17, { fill, stroke, strokeWidth: level[v] === 0 ? 3 : 1.5 }));
    parts.push(text(x, y + 1, String(v), { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
  }
  const maxLevel = Math.max(...level);
  const legendX = 660;
  parts.push(text(legendX, 100, 'levels', { size: 13, weight: 'bold' }));
  for (let l = 0; l <= maxLevel; l++) {
    const [fill, stroke] = fills[l % fills.length];
    const members = order.filter(([, lvl]) => lvl === l).map(([c, , size]) => `${c}(${size})`);
    const y = 126 + l * 68;
    parts.push(circle(legendX + 10, y, 9, { fill, stroke, strokeWidth: 1.5 }));
    parts.push(text(legendX + 26, y - 6, `level ${l}`, { size: 12, weight: 'bold' }));
    for (let i = 0; i < members.length; i += 3) parts.push(text(legendX + 26, y + 10 + (i / 3) * 15, members.slice(i, i + 3).join(' '), { size: 11, monospace: true, fill: color.muted }));
  }
  parts.push(text(24, 430, `centroid(component size): the root centroid ${order[0][0]} splits ${n} vertices into pieces of size ≤ ${Math.floor(n / 2)}`, { size: 13, fill: color.text }));
  parts.push(text(24, 452, 'a path u–v passes through the highest-level centroid separating u and v: count paths centroid by centroid', { size: 13, fill: color.text }));
  return svg(width, height, parts.join('\n'), 'Centroid decomposition');
}

function virtualTreePicture() {
  const keys = [7, 6, 11, 13, 14];
  const tin = Array(n).fill(0);
  const tout = Array(n).fill(0);
  let timer = 0;
  const walk = (v) => {
    tin[v] = timer++;
    for (const c of children[v]) walk(c);
    tout[v] = timer - 1;
  };
  walk(0);
  const lca = (a, b) => {
    while (a !== b) {
      if (depth[a] >= depth[b]) a = parent[a];
      else b = parent[b];
    }
    return a;
  };
  const sorted = [...keys].sort((a, b) => tin[a] - tin[b]);
  const all = new Set(sorted);
  for (let i = 0; i + 1 < sorted.length; i++) all.add(lca(sorted[i], sorted[i + 1]));
  const vertices = [...all].sort((a, b) => tin[a] - tin[b]);
  const vparent = {};
  const stack = [];
  for (const v of vertices) {
    while (stack.length && !(tin[stack[stack.length - 1]] <= tin[v] && tout[v] <= tout[stack[stack.length - 1]])) stack.pop();
    vparent[v] = stack.length ? stack[stack.length - 1] : -1;
    stack.push(v);
  }
  const place = layout(100, 58, 560, 60);
  const width = 860;
  const height = 470;
  const parts = [
    text(24, 28, 'Virtual tree: the keys plus the LCAs of neighbours in DFS order', { size: 18, weight: 'bold' }),
    text(24, 52, `keys ${keys.join(', ')}: sort by entry time, add lca of each adjacent pair; ≤ 2k − 1 vertices keep every branching point`, { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v < n; v++) {
    const [x1, y1] = place(parent[v]);
    const [x2, y2] = place(v);
    parts.push(line(x1, y1, x2, y2, { stroke: color.border, strokeWidth: 1.5 }));
  }
  for (const v of vertices) {
    if (vparent[v] < 0) continue;
    const [x1, y1] = place(vparent[v]);
    const [x2, y2] = place(v);
    const mx = (x1 + x2) / 2 - 26;
    const my = (y1 + y2) / 2;
    parts.push(path(`M ${x1} ${y1} Q ${mx} ${my} ${x2} ${y2}`, { stroke: color.purple, strokeWidth: 2.5, dash: '7 4' }));
  }
  for (let v = 0; v < n; v++) {
    const [x, y] = place(v);
    const isKey = keys.includes(v);
    const added = !isKey && all.has(v);
    parts.push(circle(x, y, 17, {
      fill: isKey ? color.yellowFill : added ? color.blueFill : color.background,
      stroke: isKey ? color.orange : added ? color.blue : color.border,
      strokeWidth: isKey || added ? 2.5 : 1,
    }));
    parts.push(text(x, y + 1, String(v), { anchor: 'middle', size: 13, weight: 'bold', monospace: true, fill: isKey || added ? color.text : color.muted }));
  }
  const legendX = 660;
  parts.push(circle(legendX + 10, 110, 9, { fill: color.yellowFill, stroke: color.orange, strokeWidth: 2 }));
  parts.push(text(legendX + 26, 111, 'key vertex', { size: 12 }));
  parts.push(circle(legendX + 10, 140, 9, { fill: color.blueFill, stroke: color.blue, strokeWidth: 2 }));
  parts.push(text(legendX + 26, 141, 'added LCA', { size: 12 }));
  parts.push(line(legendX, 170, legendX + 20, 170, { stroke: color.purple, strokeWidth: 2.5, dash: '7 4' }));
  parts.push(text(legendX + 26, 171, 'virtual edge', { size: 12 }));
  parts.push(text(24, 430, `DFS order of keys: ${sorted.join(', ')}; added: ${vertices.filter((v) => !keys.includes(v)).join(', ')}`, { size: 13, monospace: true }));
  parts.push(text(24, 452, `virtual edges: ${vertices.filter((v) => vparent[v] >= 0).map((v) => `${vparent[v]}→${v}`).join('  ')}`, { size: 13, monospace: true, fill: color.purple }));
  return svg(width, height, parts.join('\n'), 'Virtual tree');
}

function treapPicture() {
  const start = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'];
  const l = 2;
  const r = 6;
  const zone = (i) => (i < l ? color.grayFill : i < r ? color.yellowFill : color.blueFill);
  const fills = Object.fromEntries(start.map((_, i) => [i, zone(i)]));
  const reversed = [...start.slice(0, l), ...start.slice(l, r).reverse(), ...start.slice(r)];
  return arrayTrace({
    title: 'Implicit treap: reverse(2, 6) with two splits, a tag and two merges',
    subtitle: 'keys are positions (subtree sizes), not stored values; split by count, flip a lazy flag, merge back: O(log n) expected',
    values: start,
    steps: [
      { caption: 'sequence', values: start, note: 'the treap stores a b c d e f g h in order' },
      { caption: 'split(t, 2)', values: start, fills: Object.fromEntries(start.map((_, i) => [i, i < l ? color.grayFill : color.background])), note: ['A = first 2, rest = the others'] },
      { caption: 'split(rest, 4)', values: start, fills, note: ['B = positions [2, 6), C = the tail'] },
      { caption: 'B.reversed ^= 1', values: start, fills, note: ['O(1): swap children lazily on push'], noteColor: color.orange },
      { caption: 'merge(A, B, C)', values: reversed, fills, note: ['a b f e d c g h'], noteColor: color.green },
    ],
    captionWidth: 150,
    noteWidth: 330,
    legendItems: [
      { fill: color.grayFill, label: 'A' },
      { fill: color.yellowFill, label: 'B (reversed)' },
      { fill: color.blueFill, label: 'C' },
    ],
  });
}

function splayTable() {
  return table({
    title: 'Splay: rotate x to the root, two levels at a time',
    subtitle: 'p = parent of x, g = grandparent; zig-zig rotates p first, which halves the depth of the whole access path (amortised O(log n))',
    columns: ['case', 'shape', 'rotations', 'effect'],
    columnWidths: [140, 340, 270, 310],
    rows: [
      ['zig', 'p is the root', 'rotate(x)', 'last step only'],
      ['zig-zig', 'x, p both left (or both right) children', 'rotate(p), then rotate(x)', 'the path folds: depths roughly halve'],
      ['zig-zag', 'x left child of a right child, or mirror', 'rotate(x), then rotate(x)', 'x jumps between p and g'],
      ['find / insert', 'the last node visited', 'splay(it)', 'recent keys sit near the root'],
      ['erase(x)', 'splay x, detach both subtrees', 'splay max of left, attach right', 'one join, O(log n) amortised'],
    ],
    rowFills: { 1: color.greenFill, 2: color.blueFill },
  });
}

function linkCutTable() {
  return table({
    title: 'Link-cut tree: preferred paths stored in splay trees keyed by depth',
    subtitle: 'access(v) makes the root → v path one splay tree; every other operation is a few accesses: O(log n) amortised',
    columns: ['operation', 'how', 'result'],
    columnWidths: [150, 520, 330],
    rows: [
      ['access(v)', 'splay(v), drop the deeper part, splice up through path-parents', 'root → v is one splay tree, v at its top'],
      ['make_root(v)', 'access(v), flip the reversal tag of v', 'depths reversed: v becomes the root'],
      ['find_root(v)', 'access(v), walk to the leftmost node, splay it', 'the root of the tree holding v'],
      ['link(u, v)', 'make_root(u); parent[u] = v (if not connected)', 'adds the edge u–v'],
      ['cut(u, v)', 'make_root(u); access(v); edge iff left(v) = u and right(u) empty', 'removes the edge u–v'],
      ['path_sum(u, v)', 'make_root(u); access(v); read the aggregate of v', 'sum over the path u … v'],
      ['lca(r, u, v)', 'make_root(r); access(u); the last node touched by access(v)', 'lowest common ancestor with root r'],
    ],
    rowFills: { 0: color.yellowFill },
  });
}

export default {
  [`${base}/06-centroid-decomposition/images/levels.svg`]: centroidPicture(),
  [`${base}/07-virtual-tree/images/keys-and-lcas.svg`]: virtualTreePicture(),
  [`${base}/08-implicit-treap/images/reverse.svg`]: treapPicture(),
  [`${base}/09-splay-tree/images/rotations.svg`]: splayTable(),
  [`${base}/10-link-cut-tree/images/operations.svg`]: linkCutTable(),
};
