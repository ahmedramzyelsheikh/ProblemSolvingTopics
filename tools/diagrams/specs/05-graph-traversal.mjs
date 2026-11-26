import { cells, circle, color, legend, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/05-graph-traversal';

function drawGraph(parts, nodes, edges, options = {}) {
  const { directed = false, radius = 20, fills = {}, strokes = {}, notes = {}, edgeStyle = () => ({}), noteColor = color.blue } = options;
  for (const [u, v] of edges) {
    const [x1, y1] = nodes[u];
    const [x2, y2] = nodes[v];
    const dx = x2 - x1;
    const dy = y2 - y1;
    const length = Math.hypot(dx, dy) || 1;
    const style = edgeStyle(u, v);
    const stroke = style.stroke ?? color.border;
    const arrow = directed ? (stroke === color.red ? 'arrow-red' : stroke === color.blue ? 'arrow-blue' : 'arrow') : null;
    parts.push(line(x1 + (dx / length) * radius, y1 + (dy / length) * radius, x2 - (dx / length) * (radius + (directed ? 3 : 0)), y2 - (dy / length) * (radius + (directed ? 3 : 0)), {
      stroke: directed && stroke === color.border ? color.muted : stroke,
      strokeWidth: style.width ?? 1.6,
      dash: style.dash,
      arrow,
    }));
  }
  for (const [id, [x, y]] of Object.entries(nodes)) {
    parts.push(circle(x, y, radius, { fill: fills[id] ?? color.background, stroke: strokes[id] ?? color.muted, strokeWidth: strokes[id] ? 2.5 : 1.5 }));
    parts.push(text(x, y + 1, id, { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
    if (notes[id]) {
      const w = notes[id].length * 6.8 + 6;
      parts.push(rect(x - w / 2, y + radius + 5, w, 16, { fill: color.background, stroke: color.background, radius: 3 }));
      parts.push(text(x, y + radius + 13, notes[id], { anchor: 'middle', size: 11, monospace: true, fill: noteColor }));
    }
  }
}

function adjacencyOf(n, edges, directed) {
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    adj[u].push(v);
    if (!directed) adj[v].push(u);
  }
  return adj;
}

function representations() {
  const n = 5;
  const edges = [[0, 1], [0, 2], [1, 2], [2, 3], [3, 1], [3, 4]];
  const nodes = { 0: [80, 120], 1: [200, 90], 2: [140, 220], 3: [270, 210], 4: [330, 120] };
  const width = 900;
  const height = 360;
  const parts = [
    text(24, 28, 'One directed graph, three representations', { size: 18, weight: 'bold' }),
    text(24, 52, 'adjacency lists are the default; a matrix answers "is there an edge?" in O(1) but costs n²; an edge list feeds sorting and DSU', { size: 13, fill: color.muted }),
  ];
  drawGraph(parts, nodes, edges, { directed: true });
  const adj = adjacencyOf(n, edges, true);
  parts.push(text(400, 86, 'adjacency lists', { size: 13, weight: 'bold' }));
  adj.forEach((list, u) => parts.push(text(400, 112 + u * 26, `${u}: [${list.join(', ')}]`, { size: 13, monospace: true })));
  parts.push(text(580, 86, 'adjacency matrix', { size: 13, weight: 'bold' }));
  for (let u = 0; u < n; u++) {
    const row = Array.from({ length: n }, (_, v) => (adj[u].includes(v) ? '1' : '0'));
    const fills = {};
    row.forEach((x, v) => {
      if (x === '1') fills[v] = color.blueFill;
    });
    parts.push(cells(600, 98 + u * 28, row, { width: 28, height: 28, fills, size: 13 }));
    parts.push(text(588, 112 + u * 28, String(u), { anchor: 'end', size: 11, monospace: true, fill: color.muted }));
  }
  for (let v = 0; v < n; v++) parts.push(text(614 + v * 28, 252, String(v), { anchor: 'middle', size: 11, monospace: true, fill: color.muted }));
  parts.push(text(780, 86, 'edge list', { size: 13, weight: 'bold' }));
  edges.forEach(([u, v], k) => parts.push(text(780, 112 + k * 22, `${u} → ${v}`, { size: 13, monospace: true })));
  parts.push(text(24, 300, 'memory: lists O(n + m) · matrix O(n²) · edge list O(m)', { size: 13, monospace: true, fill: color.green }));
  parts.push(text(24, 326, 'neighbours of u: lists O(deg u) · matrix O(n) · edge list O(m)', { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Graph representations');
}

function compressedRows() {
  const n = 5;
  const edges = [[0, 1], [0, 2], [1, 2], [2, 3], [3, 1], [3, 4]];
  const start = Array(n + 1).fill(0);
  for (const [u] of edges) start[u + 1]++;
  for (let i = 1; i <= n; i++) start[i] += start[i - 1];
  const fill = start.slice(0, n);
  const target = Array(edges.length);
  for (const [u, v] of edges) target[fill[u]++] = v;
  const width = 820;
  const height = 262;
  const parts = [
    text(24, 28, 'Compressed sparse rows: every adjacency list in one array', { size: 18, weight: 'bold' }),
    text(24, 52, 'neighbours of u are target[start[u] .. start[u+1]); two counting passes build it, with no per-vertex vectors', { size: 13, fill: color.muted }),
  ];
  parts.push(text(24, 110, 'start', { size: 13, weight: 'bold' }));
  parts.push(cells(110, 92, start.map(String), { width: 52, height: 36 }));
  start.forEach((_, i) => parts.push(text(136 + i * 52, 82, String(i), { anchor: 'middle', size: 11, monospace: true, fill: color.muted })));
  parts.push(text(24, 190, 'target', { size: 13, weight: 'bold' }));
  const fills = {};
  for (let i = start[3]; i < start[4]; i++) fills[i] = color.greenFill;
  parts.push(cells(110, 172, target.map(String), { width: 52, height: 36, fills }));
  target.forEach((_, i) => parts.push(text(136 + i * 52, 162, String(i), { anchor: 'middle', size: 11, monospace: true, fill: color.muted })));
  parts.push(line(136 + 3 * 52, 128, 110 + start[3] * 52 + 10, 172, { stroke: color.green, strokeWidth: 2, arrow: 'arrow' }));
  parts.push(line(136 + 4 * 52, 128, 110 + start[4] * 52 + 4, 172, { stroke: color.green, strokeWidth: 2, arrow: 'arrow', dash: '4 3' }));
  parts.push(text(110, 236, `neighbours of 3 = target[${start[3]} .. ${start[4]}) = [${target.slice(start[3], start[4]).join(', ')}]`, { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Compressed sparse rows');
}

function bfsLayers() {
  const n = 8;
  const edges = [[0, 1], [0, 2], [1, 3], [2, 3], [2, 4], [3, 5], [4, 5], [5, 6], [4, 7]];
  const adj = adjacencyOf(n, edges, false);
  const distance = Array(n).fill(-1);
  const parent = Array(n).fill(-1);
  distance[0] = 0;
  const queue = [0];
  const rows = [];
  let head = 0;
  while (head < queue.length) {
    const u = queue[head++];
    const discovered = [];
    for (const v of adj[u]) {
      if (distance[v] !== -1) continue;
      distance[v] = distance[u] + 1;
      parent[v] = u;
      queue.push(v);
      discovered.push(`${v} (d=${distance[v]})`);
    }
    rows.push([`pop ${u}`, `d = ${distance[u]}`, discovered.length ? discovered.join(', ') : '—', `[${queue.slice(head).join(', ')}]`]);
  }
  const nodes = { 0: [70, 200], 1: [170, 120], 2: [170, 280], 3: [290, 160], 4: [290, 300], 5: [410, 220], 6: [520, 160], 7: [410, 340] };
  const layerFill = [color.greenFill, color.blueFill, color.yellowFill, color.purpleFill, color.redFill];
  const fills = {};
  const notes = {};
  for (let v = 0; v < n; v++) {
    fills[v] = layerFill[distance[v]];
    notes[v] = `d=${distance[v]}`;
  }
  const width = 600;
  const height = 400;
  const parts = [
    text(24, 28, 'BFS from 0: vertices are finished in layers of equal distance', { size: 18, weight: 'bold' }),
    text(24, 52, 'bold edges form the BFS tree; following parents from any vertex gives a shortest path', { size: 13, fill: color.muted }),
  ];
  drawGraph(parts, nodes, edges, {
    fills,
    notes,
    edgeStyle: (u, v) => (parent[v] === u || parent[u] === v ? { stroke: color.green, width: 3 } : {}),
  });
  return {
    picture: svg(width, height, parts.join('\n'), 'BFS layers'),
    trace: table({
      title: 'The queue during BFS from 0',
      subtitle: 'a vertex gets its distance when it is discovered (pushed), never later; each vertex enters the queue once',
      columns: ['step', 'distance', 'newly discovered', 'queue after'],
      columnWidths: [100, 120, 300, 200],
      rows,
    }),
  };
}

function dfsPicture() {
  const n = 6;
  const edges = [[0, 1], [1, 2], [2, 0], [1, 3], [0, 3], [4, 3], [4, 5]];
  const adj = adjacencyOf(n, edges, true);
  const tin = Array(n).fill(-1);
  const tout = Array(n).fill(-1);
  const parent = Array(n).fill(-1);
  let timer = 0;
  const visit = (u) => {
    tin[u] = timer++;
    for (const v of adj[u]) {
      if (tin[v] !== -1) continue;
      parent[v] = u;
      visit(v);
    }
    tout[u] = timer++;
  };
  for (let v = 0; v < n; v++) if (tin[v] === -1) visit(v);
  const kind = (u, v) => {
    if (parent[v] === u) return 'tree';
    if (tin[v] <= tin[u] && tout[u] <= tout[v]) return 'back';
    if (tin[u] < tin[v] && tout[v] < tout[u]) return 'forward';
    return 'cross';
  };
  const styles = { tree: { stroke: color.green, width: 2 }, back: { stroke: color.red, width: 2, dash: '6 4' }, forward: { stroke: color.blue, width: 2, dash: '2 3' }, cross: { stroke: color.muted, width: 1.6, dash: '6 3' } };
  const nodes = { 0: [90, 120], 1: [230, 120], 2: [160, 250], 3: [370, 200], 4: [500, 120], 5: [560, 250] };
  const notes = {};
  for (let v = 0; v < n; v++) notes[v] = `[${tin[v]}, ${tout[v]}]`;
  const width = 860;
  const height = 360;
  const parts = [
    text(24, 28, 'Directed DFS: entry/exit times and the four edge types', { size: 18, weight: 'bold' }),
    text(24, 52, 'intervals [tin, tout] are nested or disjoint; an edge into a vertex that is still open (on the stack) is a back edge = a cycle', { size: 13, fill: color.muted }),
  ];
  drawGraph(parts, nodes, edges, { directed: true, notes, edgeStyle: (u, v) => styles[kind(u, v)] });
  const tx = 640;
  const rows = edges.map(([u, v]) => `${u} → ${v}: ${kind(u, v)}`);
  rows.forEach((r, k) => parts.push(text(tx, 110 + k * 26, r, { size: 13, monospace: true, fill: styles[r.split(': ')[1]].stroke })));
  parts.push(legend(24, height - 24, [
    { fill: color.greenFill, stroke: color.green, label: 'tree' },
    { fill: color.redFill, stroke: color.red, label: 'back (cycle)' },
    { fill: color.blueFill, stroke: color.blue, label: 'forward' },
    { fill: color.grayFill, stroke: color.muted, label: 'cross' },
  ]));
  return svg(width, height, parts.join('\n'), 'DFS edge types');
}

function gridPicture() {
  const grid = ['S..#....', '.#.#.##.', '.#...#..', '.####.#.', '......#T'];
  const rows = grid.length;
  const cols = grid[0].length;
  const distance = grid.map((r) => Array(r.length).fill(-1));
  const queue = [[0, 0]];
  distance[0][0] = 0;
  const step = [[-1, 0], [1, 0], [0, -1], [0, 1]];
  for (let h = 0; h < queue.length; h++) {
    const [r, c] = queue[h];
    for (const [dr, dc] of step) {
      const nr = r + dr;
      const nc = c + dc;
      if (nr < 0 || nc < 0 || nr >= rows || nc >= cols || grid[nr][nc] === '#' || distance[nr][nc] !== -1) continue;
      distance[nr][nc] = distance[r][c] + 1;
      queue.push([nr, nc]);
    }
  }
  const path = new Set();
  let [r, c] = [rows - 1, cols - 1];
  path.add(`${r},${c}`);
  while (distance[r][c] > 0) {
    for (const [dr, dc] of step) {
      const nr = r + dr;
      const nc = c + dc;
      if (nr < 0 || nc < 0 || nr >= rows || nc >= cols || distance[nr][nc] !== distance[r][c] - 1) continue;
      r = nr;
      c = nc;
      path.add(`${r},${c}`);
      break;
    }
  }
  const size = 46;
  const x0 = 40;
  const y0 = 80;
  const width = 40 + cols * size + 300;
  const height = y0 + rows * size + 60;
  const parts = [
    text(24, 28, 'BFS on a grid: each open cell is a vertex with up to 4 neighbours', { size: 18, weight: 'bold' }),
    text(24, 52, 'numbers = distance from S; walls are skipped; walking back along decreasing distances gives a shortest path', { size: 13, fill: color.muted }),
  ];
  for (let i = 0; i < rows; i++) {
    for (let j = 0; j < cols; j++) {
      const wall = grid[i][j] === '#';
      const onPath = path.has(`${i},${j}`);
      parts.push(rect(x0 + j * size, y0 + i * size, size, size, { fill: wall ? '#57606a' : onPath ? color.greenFill : color.background, radius: 0 }));
      if (!wall) {
        const label = grid[i][j] === 'S' ? 'S' : grid[i][j] === 'T' ? `T ${distance[i][j]}` : distance[i][j] === -1 ? '∞' : String(distance[i][j]);
        parts.push(text(x0 + j * size + size / 2, y0 + i * size + size / 2 + 1, label, { anchor: 'middle', size: 13, monospace: true, weight: onPath ? 'bold' : 'normal' }));
      }
    }
  }
  const tx = x0 + cols * size + 30;
  [
    'dr = {−1, 1, 0, 0}',
    'dc = { 0, 0, −1, 1}',
    'check 0 ≤ r < R, 0 ≤ c < C',
    'skip walls and seen cells',
    `shortest path S → T: ${distance[rows - 1][cols - 1]} moves`,
  ].forEach((line_, k) => parts.push(text(tx, y0 + 20 + k * 30, line_, { size: 13, monospace: true, fill: k === 4 ? color.green : color.text, weight: k === 4 ? 'bold' : 'normal' })));
  return svg(width, height, parts.join('\n'), 'Grid BFS');
}

function zeroOneTrace() {
  const n = 5;
  const edges = [[0, 1, 1], [0, 2, 0], [2, 1, 0], [1, 3, 1], [2, 3, 1], [3, 4, 0], [1, 4, 1]];
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v, w] of edges) adj[u].push([v, w]);
  const d = Array(n).fill(Infinity);
  const done = Array(n).fill(false);
  d[0] = 0;
  const deque = [0];
  const rows = [];
  while (deque.length) {
    const u = deque.shift();
    if (done[u]) {
      rows.push([`pop ${u}`, 'already final, skip', '', `[${deque.join(', ')}]`]);
      continue;
    }
    done[u] = true;
    const notes = [];
    for (const [v, w] of adj[u]) {
      if (d[u] + w >= d[v]) continue;
      d[v] = d[u] + w;
      if (w === 0) deque.unshift(v);
      else deque.push(v);
      notes.push(`${v}: d=${d[v]} → ${w === 0 ? 'front' : 'back'}`);
    }
    rows.push([`pop ${u}`, `d[${u}] = ${d[u]}`, notes.join(', ') || '—', `[${deque.join(', ')}]`]);
  }
  rows.push(['result', d.map((x) => (x === Infinity ? '∞' : x)).join(' '), '', '']);
  return table({
    title: '0-1 BFS: weight-0 edges go to the front of the deque, weight-1 edges to the back',
    subtitle: 'edges 0→1 (1), 0→2 (0), 2→1 (0), 1→3 (1), 2→3 (1), 3→4 (0), 1→4 (1); the deque always holds at most two distance values',
    columns: ['step', 'vertex', 'relaxations', 'deque after'],
    columnWidths: [100, 190, 340, 190],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function kahnTrace() {
  const n = 6;
  const edges = [[5, 2], [5, 0], [4, 0], [4, 1], [2, 3], [3, 1]];
  const adj = adjacencyOf(n, edges, true);
  const degree = Array(n).fill(0);
  for (const [, v] of edges) degree[v]++;
  const ready = [];
  for (let v = 0; v < n; v++) if (degree[v] === 0) ready.push(v);
  const rows = [['start', '', `[${degree.join(' ')}]`, `[${ready.join(', ')}]`, '']];
  const order = [];
  while (ready.length) {
    const u = ready.shift();
    order.push(u);
    const freed = [];
    for (const v of adj[u]) {
      degree[v]--;
      if (degree[v] === 0) {
        ready.push(v);
        freed.push(v);
      }
    }
    rows.push([`take ${u}`, freed.length ? `free ${freed.join(', ')}` : '—', `[${degree.join(' ')}]`, `[${ready.join(', ')}]`, order.join(' ')]);
  }
  return table({
    title: "Kahn's algorithm: repeatedly output a vertex with in-degree 0",
    subtitle: 'edges 5→2, 5→0, 4→0, 4→1, 2→3, 3→1; if the output has fewer than n vertices, the rest lie on cycles',
    columns: ['step', 'effect', 'in-degree[0..5]', 'ready queue', 'order so far'],
    columnWidths: [110, 130, 180, 160, 200],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function cycleColours() {
  const nodes = { 0: [90, 150], 1: [220, 110], 2: [350, 150], 3: [300, 280], 4: [160, 280], 5: [480, 260] };
  const edges = [[0, 1], [1, 2], [2, 3], [3, 4], [4, 1], [2, 5]];
  const width = 860;
  const height = 380;
  const parts = [
    text(24, 28, 'Directed cycle detection with three colours', { size: 18, weight: 'bold' }),
    text(24, 52, 'white = unvisited, grey = on the current DFS path, black = finished; reaching a grey vertex closes a cycle', { size: 13, fill: color.muted }),
  ];
  const fills = { 0: '#d0d7de', 1: '#d0d7de', 2: '#d0d7de', 3: '#d0d7de', 4: '#d0d7de', 5: '#57606a' };
  drawGraph(parts, nodes, edges, {
    directed: true,
    fills,
    strokes: { 1: color.red },
    edgeStyle: (u, v) => (u === 4 && v === 1 ? { stroke: color.red, width: 3 } : ['0-1', '1-2', '2-3', '3-4'].includes(`${u}-${v}`) ? { stroke: color.green, width: 2.5 } : {}),
  });
  parts.push(text(480, 300, '5 finished (black)', { anchor: 'middle', size: 11, fill: color.muted }));
  const tx = 560;
  [
    'DFS from 0: 0 → 1 → 2',
    '2 → 5: 5 has no edges, turns black',
    '2 → 3 → 4 (path stays grey)',
    '4 → 1: 1 is GREY → back edge',
    'cycle = path from 1 to 4, then 4 → 1',
    '      = 1 → 2 → 3 → 4 → 1',
  ].forEach((line_, k) => parts.push(text(tx, 110 + k * 30, line_, { size: 13, monospace: true, fill: k >= 3 ? color.red : color.text, weight: k === 3 ? 'bold' : 'normal' })));
  parts.push(legend(24, height - 24, [
    { fill: '#d0d7de', label: 'grey: on the stack' },
    { fill: '#57606a', label: 'black: finished' },
    { fill: color.background, label: 'white: not visited' },
  ]));
  return svg(width, height, parts.join('\n'), 'Cycle detection colours');
}

function bipartitePicture() {
  const width = 940;
  const height = 360;
  const parts = [
    text(24, 28, 'Bipartite check: BFS two-colouring or an odd cycle', { size: 18, weight: 'bold' }),
    text(24, 52, 'colour each layer alternately; an edge inside one layer (same colour) closes an odd cycle through the BFS tree', { size: 13, fill: color.muted }),
  ];
  const left = { 0: [80, 120], 1: [80, 220], 2: [80, 320], 3: [260, 120], 4: [260, 220], 5: [260, 320] };
  const leftEdges = [[0, 3], [0, 4], [1, 3], [1, 5], [2, 4], [2, 5]];
  const blue = { 0: color.blueFill, 1: color.blueFill, 2: color.blueFill, 3: color.yellowFill, 4: color.yellowFill, 5: color.yellowFill };
  drawGraph(parts, Object.fromEntries(Object.entries(left).map(([k, [x, y]]) => [k, [x, y - 20]])), leftEdges, { fills: blue });
  parts.push(text(170, 340, 'bipartite: every edge joins the two colours', { anchor: 'middle', size: 12, fill: color.green }));
  const right = { 0: [560, 100], 1: [480, 190], 2: [640, 190], 3: [480, 290], 4: [640, 290] };
  const rightEdges = [[0, 1], [0, 2], [1, 3], [2, 4], [3, 4]];
  drawGraph(parts, right, rightEdges, {
    fills: { 0: color.blueFill, 1: color.yellowFill, 2: color.yellowFill, 3: color.blueFill, 4: color.blueFill },
    notes: { 0: 'd=0', 1: 'd=1', 2: 'd=1', 3: 'd=2', 4: 'd=2' },
    edgeStyle: (u, v) => (u === 3 && v === 4 ? { stroke: color.red, width: 3 } : { stroke: color.green, width: 2 }),
  });
  parts.push(text(740, 150, 'edge 3–4 joins two', { size: 13, monospace: true, fill: color.red }));
  parts.push(text(740, 172, 'vertices at depth 2', { size: 13, monospace: true, fill: color.red }));
  parts.push(text(740, 214, 'climb parents until', { size: 13, monospace: true }));
  parts.push(text(740, 236, 'they meet at 0:', { size: 13, monospace: true }));
  parts.push(text(740, 268, '0–1–3–4–2–0', { size: 14, monospace: true, weight: 'bold', fill: color.red }));
  parts.push(text(740, 292, 'odd cycle of length 5', { size: 13, monospace: true, fill: color.red }));
  return svg(width, height, parts.join('\n'), 'Bipartite check');
}

const layers = bfsLayers();

export default {
  [`${base}/01-graph-representations/images/three-representations.svg`]: representations(),
  [`${base}/01-graph-representations/images/compressed-rows.svg`]: compressedRows(),
  [`${base}/02-breadth-first-search/images/bfs-layers.svg`]: layers.picture,
  [`${base}/02-breadth-first-search/images/bfs-queue.svg`]: layers.trace,
  [`${base}/03-depth-first-search-and-components/images/dfs-edge-types.svg`]: dfsPicture(),
  [`${base}/04-grid-graphs/images/grid-bfs.svg`]: gridPicture(),
  [`${base}/05-zero-one-bfs/images/deque-trace.svg`]: zeroOneTrace(),
  [`${base}/06-topological-sort/images/kahn-trace.svg`]: kahnTrace(),
  [`${base}/07-cycle-detection/images/three-colours.svg`]: cycleColours(),
  [`${base}/08-bipartite-graphs/images/two-colouring.svg`]: bipartitePicture(),
};
