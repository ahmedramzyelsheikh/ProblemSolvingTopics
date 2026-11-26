import { cells, circle, color, legend, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/04-trees-dsu-tries';

function layout(children, root, { x0, y0, dx, dy }) {
  const position = new Map();
  let slot = 0;
  const place = (u, depth) => {
    const kids = children.get(u) ?? [];
    if (kids.length === 0) {
      position.set(u, [x0 + slot * dx, y0 + depth * dy]);
      slot++;
      return;
    }
    kids.forEach((v) => place(v, depth + 1));
    const xs = kids.map((v) => position.get(v)[0]);
    position.set(u, [(Math.min(...xs) + Math.max(...xs)) / 2, y0 + depth * dy]);
  };
  place(root, 0);
  return position;
}

function drawTree(parts, children, position, options = {}) {
  const { fills = {}, strokes = {}, edgeColors = {}, labels = {}, notes = {}, radius = 20, noteColor = color.muted } = options;
  for (const [u, kids] of children) {
    const [x1, y1] = position.get(u);
    for (const v of kids) {
      const [x2, y2] = position.get(v);
      const key = `${u}-${v}`;
      parts.push(line(x1, y1, x2, y2, { stroke: edgeColors[key] ?? color.border, strokeWidth: edgeColors[key] ? 3 : 1.5 }));
    }
  }
  for (const [u, [x, y]] of position) {
    parts.push(circle(x, y, radius, { fill: fills[u] ?? color.background, stroke: strokes[u] ?? color.muted, strokeWidth: strokes[u] ? 2.5 : 1.5 }));
    parts.push(text(x, y + 1, labels[u] ?? String(u), { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
    if (notes[u]) {
      const w = notes[u].length * 6.8 + 6;
      parts.push(rect(x - w / 2, y + radius + 5, w, 16, { fill: color.background, stroke: color.background, radius: 3 }));
      parts.push(text(x, y + radius + 13, notes[u], { anchor: 'middle', size: 11, monospace: true, fill: noteColor }));
    }
  }
}

function childrenFrom(pairs) {
  const children = new Map();
  for (const [p, c] of pairs) {
    if (!children.has(p)) children.set(p, []);
    if (!children.has(c)) children.set(c, []);
    children.get(p).push(c);
  }
  return children;
}

function traversalOrders() {
  const children = childrenFrom([['A', 'B'], ['A', 'C'], ['B', 'D'], ['B', 'E'], ['C', 'F'], ['E', 'G']]);
  const position = layout(children, 'A', { x0: 60, y0: 110, dx: 92, dy: 70 });
  const pre = [];
  const ino = [];
  const post = [];
  const walk = (u) => {
    if (!u) return;
    const [l, r] = u === 'C' ? [null, 'F'] : children.get(u);
    pre.push(u);
    walk(l);
    ino.push(u);
    walk(r);
    post.push(u);
  };
  walk('A');
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Depth-first orders of a binary tree', { size: 18, weight: 'bold' }),
    text(24, 52, 'the same walk visits each node three times; the order depends on when the node is written down', { size: 13, fill: color.muted }),
  ];
  position.set('F', [position.get('C')[0] + 46, position.get('F')[1]]);
  const notes = {};
  for (const u of pre) notes[u] = `${pre.indexOf(u) + 1}/${ino.indexOf(u) + 1}/${post.indexOf(u) + 1}`;
  drawTree(parts, children, position, { notes, noteColor: color.blue });
  const tx = 430;
  const rows = [
    ['preorder (node, left, right)', pre.join(' '), color.blue],
    ['inorder (left, node, right)', ino.join(' '), color.green],
    ['postorder (left, right, node)', post.join(' '), color.purple],
  ];
  rows.forEach(([label, order, c], k) => {
    parts.push(text(tx, 120 + k * 70, label, { size: 13, weight: 'bold', fill: c }));
    parts.push(text(tx, 146 + k * 70, order, { size: 18, monospace: true, weight: 'bold' }));
  });
  parts.push(text(tx, 340, 'numbers under a node: its position in pre / in / post order', { size: 12, fill: color.muted }));
  return svg(width, height, parts.join('\n'), 'Binary tree traversal orders');
}

function rootingTable() {
  const edges = [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5]];
  const n = 6;
  const adjacency = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    adjacency[u].push(v);
    adjacency[v].push(u);
  }
  const parent = Array(n).fill(-1);
  const depth = Array(n).fill(0);
  const size = Array(n).fill(1);
  const order = [];
  const stack = [0];
  const rows = [];
  while (stack.length) {
    const u = stack.pop();
    order.push(u);
    const pushed = [];
    for (const v of [...adjacency[u]].reverse()) {
      if (v === parent[u]) continue;
      parent[v] = u;
      depth[v] = depth[u] + 1;
      stack.push(v);
      pushed.push(v);
    }
    rows.push([`pop ${u}`, `parent ${parent[u]}, depth ${depth[u]}`, pushed.length ? `push ${pushed.join(', ')}` : 'leaf', `[${stack.join(', ')}]`]);
  }
  for (let i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
  rows.push(['sizes', 'size[parent] += size[child]', 'reverse preorder', `[${size.join(', ')}]`]);
  return table({
    title: 'Rooting a tree at 0 with an explicit stack',
    subtitle: 'edges 0–1, 0–2, 1–3, 1–4, 2–5; skip the parent instead of keeping a visited array; preorder = order of pops',
    columns: ['step', 'node', 'children', 'stack after'],
    columnWidths: [100, 300, 180, 200],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function bstPanels() {
  const keys = [50, 30, 70, 20, 40, 60, 80, 65];
  const build = (list) => {
    const root = { key: list[0], left: null, right: null };
    for (const key of list.slice(1)) {
      let u = root;
      while (true) {
        const side = key < u.key ? 'left' : 'right';
        if (!u[side]) {
          u[side] = { key, left: null, right: null };
          break;
        }
        u = u[side];
      }
    }
    return root;
  };
  const toChildren = (root) => {
    const children = new Map();
    const visit = (u) => {
      children.set(u.key, []);
      for (const side of ['left', 'right']) {
        if (u[side]) {
          children.get(u.key).push(u[side].key);
          visit(u[side]);
        }
      }
    };
    visit(root);
    return children;
  };
  const width = 900;
  const height = 380;
  const parts = [
    text(24, 28, 'Deleting a key with two children from a binary search tree', { size: 18, weight: 'bold' }),
    text(24, 52, 'replace 50 by its in-order successor 60 (the minimum of the right subtree), then unlink 60, whose right child 65 moves up', { size: 13, fill: color.muted }),
  ];
  const before = build(keys);
  const beforeChildren = toChildren(before);
  const beforePosition = layout(beforeChildren, 50, { x0: 50, y0: 110, dx: 50, dy: 70 });
  drawTree(parts, beforeChildren, beforePosition, {
    fills: { 50: color.redFill, 60: color.greenFill },
    strokes: { 50: color.red, 60: color.green },
    edgeColors: { '50-70': color.green, '70-60': color.green },
  });
  parts.push(text(200, 360, 'before: search right once, then left as far as possible', { anchor: 'middle', size: 12, fill: color.muted }));
  parts.push(line(420, 200, 480, 200, { stroke: color.text, strokeWidth: 2, arrow: 'arrow' }));
  const after = build([60, 30, 70, 20, 40, 65, 80]);
  const afterChildren = toChildren(after);
  const afterPosition = layout(afterChildren, 60, { x0: 520, y0: 110, dx: 55, dy: 70 });
  drawTree(parts, afterChildren, afterPosition, { fills: { 60: color.greenFill, 65: color.blueFill }, strokes: { 60: color.green, 65: color.blue } });
  parts.push(text(690, 360, 'after: in-order sequence still sorted', { anchor: 'middle', size: 12, fill: color.muted }));
  return svg(width, height, parts.join('\n'), 'Binary search tree deletion');
}

function diameterPicture() {
  const edges = [[0, 1], [1, 2], [2, 3], [1, 4], [4, 5], [5, 6], [0, 7], [4, 8]];
  const n = 9;
  const adjacency = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    adjacency[u].push(v);
    adjacency[v].push(u);
  }
  const bfs = (s) => {
    const d = Array(n).fill(-1);
    const parent = Array(n).fill(-1);
    d[s] = 0;
    const q = [s];
    while (q.length) {
      const u = q.shift();
      for (const v of adjacency[u]) {
        if (d[v] >= 0) continue;
        d[v] = d[u] + 1;
        parent[v] = u;
        q.push(v);
      }
    }
    return { d, parent };
  };
  const first = bfs(0);
  const a = first.d.indexOf(Math.max(...first.d));
  const second = bfs(a);
  const b = second.d.indexOf(Math.max(...second.d));
  const path = [];
  for (let v = b; v !== -1; v = second.parent[v]) path.push(v);
  const children = childrenFrom([[0, 1], [0, 7], [1, 2], [1, 4], [2, 3], [4, 5], [4, 8], [5, 6]]);
  const width = 900;
  const height = 420;
  const parts = [
    text(24, 28, `Tree diameter by two searches: farthest from 0 is ${a}, farthest from ${a} is ${b}`, { size: 18, weight: 'bold' }),
    text(24, 52, 'numbers under a node: distance from 0 · distance from the first endpoint; the green path is a longest path', { size: 13, fill: color.muted }),
  ];
  const position = layout(children, 0, { x0: 60, y0: 100, dx: 84, dy: 66 });
  const edgeColors = {};
  for (let i = 1; i < path.length; i++) {
    edgeColors[`${path[i - 1]}-${path[i]}`] = color.green;
    edgeColors[`${path[i]}-${path[i - 1]}`] = color.green;
  }
  const notes = {};
  for (let v = 0; v < n; v++) notes[v] = `${first.d[v]} · ${second.d[v]}`;
  const fills = {};
  for (const v of path) fills[v] = color.greenFill;
  drawTree(parts, children, position, { notes, edgeColors, fills, strokes: { [a]: color.orange, [b]: color.orange } });
  const tx = 560;
  [
    `1. search from any vertex (0)`,
    `   farthest vertex a = ${a} (distance ${first.d[a]})`,
    `2. search from a = ${a}`,
    `   farthest vertex b = ${b} (distance ${second.d[b]})`,
    `3. diameter = ${second.d[b]} edges`,
    `   path ${path.join(' – ')}`,
    `   centre = middle of the path: ${path[Math.floor((path.length - 1) / 2)]}${path.length % 2 === 0 ? ` and ${path[path.length / 2]}` : ''}`,
  ].forEach((line_, k) => parts.push(text(tx, 120 + k * 30, line_, { size: 13, monospace: true, weight: line_.startsWith('3') ? 'bold' : 'normal', fill: line_.startsWith('3') ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Tree diameter');
}

function centreLayers() {
  const edges = [[0, 1], [1, 2], [2, 3], [1, 4], [4, 5], [5, 6], [0, 7], [4, 8]];
  const n = 9;
  const adjacency = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    adjacency[u].push(v);
    adjacency[v].push(u);
  }
  const degree = adjacency.map((x) => x.length);
  let layer = [];
  for (let v = 0; v < n; v++) if (degree[v] === 1) layer.push(v);
  let remaining = n;
  const rows = [];
  let round = 1;
  while (remaining > 2) {
    remaining -= layer.length;
    const next = [];
    for (const leaf of layer) for (const v of adjacency[leaf]) if (--degree[v] === 1) next.push(v);
    rows.push([`round ${round++}`, layer.join(', '), String(remaining), next.join(', ')]);
    layer = next;
  }
  rows.push(['centre', layer.sort((x, y) => x - y).join(', '), '', 'stop when ≤ 2 vertices remain']);
  return table({
    title: 'Finding the centre by peeling leaves layer by layer',
    subtitle: 'same tree; every round removes all current leaves; the last 1 or 2 vertices minimise the eccentricity',
    columns: ['round', 'leaves removed', 'vertices left', 'new leaves'],
    columnWidths: [110, 220, 150, 290],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function eulerTourPicture() {
  const pairs = [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [4, 6]];
  const children = childrenFrom(pairs);
  const order = [];
  const tin = {};
  const tout = {};
  const walk = (u) => {
    tin[u] = order.length;
    order.push(u);
    for (const v of children.get(u)) walk(v);
    tout[u] = order.length - 1;
  };
  walk(0);
  const width = 860;
  const height = 480;
  const parts = [
    text(24, 28, 'Euler tour: entry and exit times turn every subtree into a contiguous range', { size: 18, weight: 'bold' }),
    text(24, 52, 'tin = position in preorder, tout = last position inside the subtree; v is in subtree(u) ⇔ tin[u] ≤ tin[v] ≤ tout[u]', { size: 13, fill: color.muted }),
  ];
  const position = layout(children, 0, { x0: 70, y0: 105, dx: 75, dy: 66 });
  const notes = {};
  for (const u of order) notes[u] = `[${tin[u]}, ${tout[u]}]`;
  const highlight = {};
  for (let i = tin[1]; i <= tout[1]; i++) highlight[order[i]] = color.blueFill;
  drawTree(parts, children, position, { notes, fills: highlight, strokes: { 1: color.blue }, noteColor: color.blue });
  const ax = 130;
  const ay = 380;
  parts.push(text(24, ay + 18, 'order', { size: 13, weight: 'bold' }));
  const fills = {};
  for (let i = tin[1]; i <= tout[1]; i++) fills[i] = color.blueFill;
  parts.push(cells(ax, ay, order.map(String), { width: 56, height: 36, fills }));
  order.forEach((_, i) => parts.push(text(ax + i * 56 + 28, ay - 10, String(i), { anchor: 'middle', size: 11, monospace: true, fill: color.muted })));
  parts.push(line(ax + tin[1] * 56 + 4, ay + 48, ax + (tout[1] + 1) * 56 - 4, ay + 48, { stroke: color.blue, strokeWidth: 3 }));
  parts.push(text(ax + ((tin[1] + tout[1] + 1) / 2) * 56, ay + 66, `subtree of 1 = order[${tin[1]} .. ${tout[1]}]`, { anchor: 'middle', size: 12, fill: color.blue }));
  parts.push(text(560, 150, 'subtree sum of u =', { size: 13, monospace: true }));
  parts.push(text(560, 174, 'prefix[tout[u] + 1] − prefix[tin[u]]', { size: 13, monospace: true, fill: color.green }));
  parts.push(text(560, 214, 'ancestor test in O(1):', { size: 13, monospace: true }));
  parts.push(text(560, 238, 'tin[u] ≤ tin[v] and tout[v] ≤ tout[u]', { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Euler tour ranges');
}

function dsuTable() {
  const n = 8;
  const parent = Array.from({ length: n }, (_, i) => i);
  const size = Array(n).fill(1);
  const find = (x) => {
    let root = x;
    while (parent[root] !== root) root = parent[root];
    const compressed = [];
    while (parent[x] !== root) {
      const next = parent[x];
      if (parent[x] !== root) compressed.push(x);
      parent[x] = root;
      x = next;
    }
    return { root, compressed };
  };
  const rows = [];
  const fills = {};
  const ops = [['unite', 0, 1], ['unite', 2, 3], ['unite', 1, 3], ['unite', 4, 5], ['unite', 6, 7], ['unite', 5, 7], ['find', 3], ['unite', 3, 7], ['find', 6]];
  for (const op of ops) {
    if (op[0] === 'find') {
      const { root, compressed } = find(op[1]);
      rows.push([`find(${op[1]})`, `root ${root}`, compressed.length ? `compress ${compressed.join(', ')} → parent ${root}` : 'already short', `[${parent.join(' ')}]`]);
      fills[rows.length - 1] = color.yellowFill;
    } else {
      const a = find(op[1]).root;
      const b = find(op[2]).root;
      let note;
      if (a === b) note = 'same set';
      else {
        const [big, small] = size[a] >= size[b] ? [a, b] : [b, a];
        parent[small] = big;
        size[big] += size[small];
        note = `attach root ${small} under ${big} (size ${size[big]})`;
      }
      rows.push([`unite(${op[1]}, ${op[2]})`, `roots ${a}, ${b}`, note, `[${parent.join(' ')}]`]);
    }
  }
  return table({
    title: 'Disjoint set union with union by size and path compression',
    subtitle: 'parent array for 8 elements; a root points to itself; yellow rows show path compression flattening a find path',
    columns: ['operation', 'roots', 'effect', 'parent[0..7]'],
    columnWidths: [130, 130, 330, 230],
    rows,
    rowFills: fills,
  });
}

function dsuForest() {
  const width = 860;
  const height = 300;
  const parts = [
    text(24, 28, 'Path compression: one find makes every vertex on the path point to the root', { size: 18, weight: 'bold' }),
    text(24, 52, 'find(6) walks 6 → 5 → 4 → 0; afterwards 6, 5 and 4 are children of the root, so later finds take one step', { size: 13, fill: color.muted }),
  ];
  const before = childrenFrom([[0, 1], [0, 4], [1, 2], [4, 5], [5, 6], [4, 3]]);
  const beforePosition = layout(before, 0, { x0: 70, y0: 100, dx: 70, dy: 52 });
  drawTree(parts, before, beforePosition, { fills: { 6: color.yellowFill, 5: color.yellowFill, 4: color.yellowFill }, edgeColors: { '0-4': color.orange, '4-5': color.orange, '5-6': color.orange } });
  parts.push(line(400, 170, 460, 170, { stroke: color.text, strokeWidth: 2, arrow: 'arrow' }));
  const after = childrenFrom([[0, 1], [0, 4], [0, 5], [0, 6], [1, 2], [4, 3]]);
  const afterPosition = layout(after, 0, { x0: 520, y0: 100, dx: 66, dy: 60 });
  drawTree(parts, after, afterPosition, { fills: { 6: color.greenFill, 5: color.greenFill, 4: color.greenFill } });
  return svg(width, height, parts.join('\n'), 'Path compression');
}

function rollbackTable() {
  const n = 5;
  const parent = Array.from({ length: n }, (_, i) => i);
  const size = Array(n).fill(1);
  const history = [];
  const find = (x) => {
    while (parent[x] !== x) x = parent[x];
    return x;
  };
  const rows = [];
  const fills = {};
  const unite = (a, b) => {
    let ra = find(a);
    let rb = find(b);
    if (ra === rb) {
      history.push(-1);
      rows.push([`unite(${a}, ${b})`, 'same set: push −1', `[${history.join(', ')}]`, `[${parent.join(' ')}]`]);
      return;
    }
    if (size[ra] < size[rb]) [ra, rb] = [rb, ra];
    parent[rb] = ra;
    size[ra] += size[rb];
    history.push(rb);
    rows.push([`unite(${a}, ${b})`, `attach ${rb} under ${ra}`, `[${history.join(', ')}]`, `[${parent.join(' ')}]`]);
  };
  const rollback = (snapshot) => {
    const undone = [];
    while (history.length > snapshot) {
      const b = history.pop();
      if (b < 0) continue;
      const a = parent[b];
      size[a] -= size[b];
      parent[b] = b;
      undone.push(b);
    }
    rows.push([`rollback(${snapshot})`, `detach ${undone.join(', ')}`, `[${history.join(', ')}]`, `[${parent.join(' ')}]`]);
    fills[rows.length - 1] = color.yellowFill;
  };
  unite(0, 1);
  rows.push(['snapshot()', 'remember history size 1', `[${history.join(', ')}]`, `[${parent.join(' ')}]`]);
  fills[rows.length - 1] = color.blueFill;
  unite(2, 3);
  unite(1, 0);
  unite(3, 1);
  rollback(1);
  unite(3, 4);
  return table({
    title: 'Rollback DSU: undo unions in stack order',
    subtitle: 'no path compression (it would change many parents); union by size keeps every find O(log n); each union pushes what it changed',
    columns: ['operation', 'change', 'history stack', 'parent[0..4]'],
    columnWidths: [140, 230, 200, 200],
    rows,
    rowFills: fills,
  });
}

function weightedTable() {
  const rows = [
    ['unite(0, 1, +5)', 'value[1] − value[0] = 5', 'offset[1] = 5, parent 0', 'new relation'],
    ['unite(1, 2, −2)', 'value[2] − value[1] = −2', 'offset[2] = 5 − 2 = 3, parent 0', 'new relation'],
    ['difference(0, 2)', 'offset[2] − offset[0]', '3 − 0 = 3', 'known'],
    ['unite(0, 2, +3)', 'same root, check 3 = 3', 'no change', 'consistent'],
    ['unite(0, 2, +4)', 'same root, check 3 = 4', 'no change', 'CONTRADICTION'],
  ];
  return table({
    title: 'Weighted (potential) DSU: keep value[v] − value[root] on every vertex',
    subtitle: 'offsets add up along the path to the root; path compression sums them; a cycle must close with total difference 0',
    columns: ['operation', 'meaning', 'stored offsets', 'result'],
    columnWidths: [160, 240, 280, 150],
    rows,
    rowFills: { 4: color.redFill },
  });
}

function triePicture() {
  const words = ['tea', 'ten', 'to', 'inn', 'in', 'tea'];
  const nodes = [{ id: 0, label: '·', pass: 0, end: 0, children: new Map() }];
  for (const word of words) {
    let u = nodes[0];
    u.pass++;
    for (const ch of word) {
      if (!u.children.has(ch)) {
        const created = { id: nodes.length, label: ch, pass: 0, end: 0, children: new Map() };
        nodes.push(created);
        u.children.set(ch, created);
      }
      u = u.children.get(ch);
      u.pass++;
    }
    u.end++;
  }
  const children = new Map();
  for (const node of nodes) children.set(node.id, [...node.children.values()].map((c) => c.id));
  const position = layout(children, 0, { x0: 80, y0: 100, dx: 90, dy: 66 });
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Trie of tea, ten, to, inn, in, tea', { size: 18, weight: 'bold' }),
    text(24, 52, 'each edge is one letter; pass = words through the node (prefix count), end = words ending there', { size: 13, fill: color.muted }),
  ];
  const labels = {};
  const notes = {};
  const fills = {};
  for (const node of nodes) {
    labels[node.id] = node.label;
    notes[node.id] = `p${node.pass}${node.end ? ` e${node.end}` : ''}`;
    if (node.end) fills[node.id] = color.greenFill;
  }
  drawTree(parts, children, position, { labels, notes, fills, noteColor: color.blue });
  const tx = 560;
  [
    ['count("tea")', 'end at t→e→a = 2'],
    ['count_prefix("te")', 'pass at t→e = 3'],
    ['count_prefix("i")', 'pass at i = 2'],
    ['count("te")', 'end at t→e = 0'],
  ].forEach(([q, a], k) => {
    parts.push(text(tx, 120 + k * 48, q, { size: 13, monospace: true, weight: 'bold' }));
    parts.push(text(tx, 140 + k * 48, a, { size: 13, monospace: true, fill: color.green }));
  });
  parts.push(legend(24, height - 22, [{ fill: color.greenFill, label: 'a word ends here' }]));
  return svg(width, height, parts.join('\n'), 'Trie');
}

function binaryTriePicture() {
  const values = [3, 5, 6, 1];
  const bits = 3;
  const x = 2;
  const nodes = [{ id: 0, label: '·', children: [null, null] }];
  for (const v of values) {
    let u = nodes[0];
    for (let b = bits - 1; b >= 0; b--) {
      const bit = (v >> b) & 1;
      if (!u.children[bit]) {
        const created = { id: nodes.length, label: String(bit), children: [null, null] };
        nodes.push(created);
        u.children[bit] = created;
      }
      u = u.children[bit];
    }
    u.value = v;
  }
  const highlight = new Set([0]);
  const edges = {};
  let u = nodes[0];
  let result = 0;
  const steps = [];
  for (let b = bits - 1; b >= 0; b--) {
    const want = ((x >> b) & 1) ^ 1;
    let next = u.children[want];
    if (next) {
      result |= 1 << b;
      steps.push(`bit ${b}: x has ${want ^ 1}, take ${want} → xor bit 1`);
    } else {
      next = u.children[want ^ 1];
      steps.push(`bit ${b}: x has ${want ^ 1}, only ${want ^ 1} exists → xor bit 0`);
    }
    edges[`${u.id}-${next.id}`] = color.green;
    highlight.add(next.id);
    u = next;
  }
  const children = new Map();
  for (const node of nodes) children.set(node.id, node.children.filter(Boolean).map((c) => c.id));
  const position = layout(children, 0, { x0: 60, y0: 100, dx: 80, dy: 70 });
  const width = 860;
  const height = 370;
  const parts = [
    text(24, 28, `Binary trie of {${values.join(', ')}} (3 bits): maximum XOR with x = ${x} = 010₂`, { size: 18, weight: 'bold' }),
    text(24, 52, 'walk from the highest bit and take the opposite bit whenever it exists — a greedy that is exact for XOR', { size: 13, fill: color.muted }),
  ];
  const labels = {};
  const notes = {};
  const fills = {};
  for (const node of nodes) {
    labels[node.id] = node.label;
    if (node.value !== undefined) notes[node.id] = `${node.value} = ${node.value.toString(2).padStart(bits, '0')}`;
    if (highlight.has(node.id)) fills[node.id] = color.greenFill;
  }
  drawTree(parts, children, position, { labels, notes, fills, edgeColors: edges, radius: 17 });
  const tx = 470;
  steps.forEach((s, k) => parts.push(text(tx, 130 + k * 32, s, { size: 13, monospace: true })));
  parts.push(text(tx, 130 + steps.length * 32 + 10, `best partner = ${u.value}, ${x} xor ${u.value} = ${result}`, { size: 14, monospace: true, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Binary trie maximum XOR');
}

export default {
  [`${base}/01-tree-traversals/images/binary-tree-orders.svg`]: traversalOrders(),
  [`${base}/01-tree-traversals/images/rooting-with-a-stack.svg`]: rootingTable(),
  [`${base}/02-binary-search-trees/images/bst-delete.svg`]: bstPanels(),
  [`${base}/03-tree-diameter-and-centre/images/two-searches.svg`]: diameterPicture(),
  [`${base}/03-tree-diameter-and-centre/images/peeling-leaves.svg`]: centreLayers(),
  [`${base}/04-euler-tour/images/subtree-ranges.svg`]: eulerTourPicture(),
  [`${base}/05-disjoint-set-union/images/union-find-trace.svg`]: dsuTable(),
  [`${base}/05-disjoint-set-union/images/path-compression.svg`]: dsuForest(),
  [`${base}/06-dsu-variants/images/rollback.svg`]: rollbackTable(),
  [`${base}/06-dsu-variants/images/weighted.svg`]: weightedTable(),
  [`${base}/07-tries/images/trie.svg`]: triePicture(),
  [`${base}/08-binary-trie/images/max-xor.svg`]: binaryTriePicture(),
};
