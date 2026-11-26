import { circle, color, legend, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/06-graph-algorithms';
const INF = Infinity;
const show = (x) => (x === INF ? '∞' : x === -INF ? '−∞' : String(x));

function drawWeighted(parts, nodes, edges, options = {}) {
  const { directed = true, radius = 20, fills = {}, strokes = {}, notes = {}, edgeStyle = () => ({}), noteColor = color.blue } = options;
  for (const [u, v, w] of edges) {
    const [x1, y1] = nodes[u];
    const [x2, y2] = nodes[v];
    const dx = x2 - x1;
    const dy = y2 - y1;
    const length = Math.hypot(dx, dy) || 1;
    const style = edgeStyle(u, v, w);
    const stroke = style.stroke ?? color.muted;
    const arrow = directed ? (stroke === color.red ? 'arrow-red' : stroke === color.blue ? 'arrow-blue' : 'arrow') : null;
    const gap = radius + (directed ? 3 : 0);
    parts.push(line(x1 + (dx / length) * radius, y1 + (dy / length) * radius, x2 - (dx / length) * gap, y2 - (dy / length) * gap, {
      stroke: directed || style.stroke ? stroke : color.border,
      strokeWidth: style.width ?? 1.6,
      dash: style.dash,
      arrow,
    }));
    const mx = (x1 + x2) / 2 - (dy / length) * 12;
    const my = (y1 + y2) / 2 + (dx / length) * 12;
    const label = String(w);
    parts.push(rect(mx - label.length * 4.5 - 4, my - 9, label.length * 9 + 8, 18, { fill: color.background, stroke: color.background, radius: 3 }));
    parts.push(text(mx, my + 1, label, { anchor: 'middle', size: 12, monospace: true, weight: 'bold', fill: w < 0 ? color.red : color.text }));
  }
  for (const [id, [x, y]] of Object.entries(nodes)) {
    parts.push(circle(x, y, radius, { fill: fills[id] ?? color.background, stroke: strokes[id] ?? color.muted, strokeWidth: strokes[id] ? 2.5 : 1.5 }));
    parts.push(text(x, y + 1, id, { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
    if (notes[id] !== undefined) {
      const w = notes[id].length * 6.8 + 6;
      parts.push(rect(x - w / 2, y + radius + 5, w, 16, { fill: color.background, stroke: color.background, radius: 3 }));
      parts.push(text(x, y + radius + 13, notes[id], { anchor: 'middle', size: 11, monospace: true, fill: noteColor }));
    }
  }
}

const dijkstraEdges = [[0, 1, 4], [0, 2, 1], [2, 1, 2], [1, 3, 1], [2, 3, 5], [3, 4, 3], [2, 4, 9]];

function dijkstraRun() {
  const n = 5;
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v, w] of dijkstraEdges) adj[u].push([v, w]);
  const d = Array(n).fill(INF);
  const parent = Array(n).fill(-1);
  const done = Array(n).fill(false);
  d[0] = 0;
  const heap = [[0, 0]];
  const rows = [];
  while (heap.length) {
    heap.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    const [du, u] = heap.shift();
    if (du !== d[u]) {
      rows.push([`pop (${du}, ${u})`, 'stale entry, skip', d.map(show).join(' '), heap.map(([x, y]) => `(${x},${y})`).join(' ')]);
      continue;
    }
    done[u] = true;
    const relaxed = [];
    for (const [v, w] of adj[u]) {
      if (du + w < d[v]) {
        d[v] = du + w;
        parent[v] = u;
        heap.push([d[v], v]);
        relaxed.push(`${v}←${d[v]}`);
      }
    }
    rows.push([`pop (${du}, ${u})`, relaxed.length ? `relax ${relaxed.join(', ')}` : 'nothing improves', d.map(show).join(' '), heap.map(([x, y]) => `(${x},${y})`).join(' ')]);
  }
  return { rows, d, parent };
}

function dijkstraPicture() {
  const { d, parent } = dijkstraRun();
  const nodes = { 0: [80, 200], 1: [240, 110], 2: [240, 290], 3: [400, 160], 4: [540, 260] };
  const width = 640;
  const height = 380;
  const parts = [
    text(24, 28, 'Dijkstra from 0: final distances and the shortest-path tree', { size: 18, weight: 'bold' }),
    text(24, 52, 'green edges are parent pointers; 0 → 1 (weight 4) loses to 0 → 2 → 1 (1 + 2 = 3)', { size: 13, fill: color.muted }),
  ];
  const notes = {};
  for (let v = 0; v < 5; v++) notes[v] = `d=${d[v]}`;
  drawWeighted(parts, nodes, dijkstraEdges, { notes, edgeStyle: (u, v) => (parent[v] === u ? { stroke: color.green, width: 2.6 } : {}) });
  return svg(width, height, parts.join('\n'), 'Dijkstra shortest-path tree');
}

function dijkstraTable() {
  const { rows } = dijkstraRun();
  return table({
    title: 'Dijkstra with a binary heap and lazy deletion',
    subtitle: 'pop the smallest tentative distance; it is final; push improved neighbours; old heap entries are skipped when popped',
    columns: ['heap pop', 'effect', 'dist[0..4]', 'heap after'],
    columnWidths: [120, 230, 160, 260],
    rows,
  });
}

function bellmanFordTable() {
  const n = 5;
  const edges = [[0, 1, 6], [0, 2, 7], [1, 3, 5], [1, 2, 8], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 3, 7]];
  const d = Array(n).fill(INF);
  d[0] = 0;
  const rows = [['start', d.map(show).join('  '), '']];
  for (let round = 1; round < n; round++) {
    const changed = [];
    for (const [u, v, w] of edges) {
      if (d[u] === INF || d[u] + w >= d[v]) continue;
      d[v] = d[u] + w;
      changed.push(`${v}=${d[v]}`);
    }
    rows.push([`round ${round}`, d.map(show).join('  '), changed.length ? changed.join(', ') : 'no change → stop early']);
    if (!changed.length) break;
  }
  return table({
    title: 'Bellman–Ford: relax every edge, n − 1 rounds',
    subtitle: 'edges 0→1 6, 0→2 7, 1→3 5, 1→2 8, 1→4 −4, 2→3 −3, 2→4 9, 3→1 −2, 4→3 7 (in this order); a shortest path has ≤ n − 1 edges',
    columns: ['round', 'dist[0..4]', 'improved in this round'],
    columnWidths: [120, 240, 420],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function negativeCyclePicture() {
  const nodes = { 0: [100, 180], 1: [240, 180], 2: [380, 100], 3: [380, 260], 4: [560, 260], 5: [100, 80] };
  const edges = [[0, 1, 2], [1, 2, 1], [2, 3, -4], [3, 1, 1], [3, 4, 3], [5, 0, 1]];
  const width = 790;
  const height = 380;
  const parts = [
    text(24, 28, 'A negative cycle makes some distances −∞', { size: 18, weight: 'bold' }),
    text(24, 52, 'cycle 1 → 2 → 3 → 1 has weight 1 − 4 + 1 = −2; anything reachable from it can be made arbitrarily small', { size: 13, fill: color.muted }),
  ];
  drawWeighted(parts, nodes, edges, {
    fills: { 1: color.redFill, 2: color.redFill, 3: color.redFill, 4: color.redFill, 5: color.grayFill },
    notes: { 0: 'd=0', 1: '−∞', 2: '−∞', 3: '−∞', 4: '−∞', 5: 'unreachable' },
    noteColor: color.red,
    edgeStyle: (u, v) => (['1-2', '2-3', '3-1'].includes(`${u}-${v}`) ? { stroke: color.red, width: 2.6 } : {}),
  });
  parts.push(text(24, 356, 'round n still relaxes an edge into the cycle → mark it, then spread −∞ along every outgoing edge', { size: 13, monospace: true, fill: color.red }));
  return svg(width, height, parts.join('\n'), 'Negative cycle');
}

function floydTable() {
  const n = 4;
  const edges = [[0, 1, 3], [1, 2, -2], [0, 2, 4], [2, 3, 1], [3, 0, 2]];
  const d = Array.from({ length: n }, (_, i) => Array.from({ length: n }, (_, j) => (i === j ? 0 : INF)));
  for (const [u, v, w] of edges) d[u][v] = Math.min(d[u][v], w);
  const snapshot = () => d.map((row) => `[${row.map(show).join(' ')}]`);
  const rows = [['edges only', ...snapshot()]];
  for (let k = 0; k < n; k++) {
    for (let i = 0; i < n; i++)
      for (let j = 0; j < n; j++) if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
    rows.push([`via 0..${k}`, ...snapshot()]);
  }
  return table({
    title: 'Floyd–Warshall: allow intermediate vertices 0, 1, …, k one at a time',
    subtitle: 'd[i][j] = min(d[i][j], d[i][k] + d[k][j]); edges 0→1 3, 1→2 −2, 0→2 4, 2→3 1, 3→0 2; each column is one row i of the matrix',
    columns: ['after', 'row 0', 'row 1', 'row 2', 'row 3'],
    columnWidths: [130, 150, 150, 150, 150],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function johnsonTable() {
  const n = 4;
  const edges = [[0, 1, -2], [1, 2, 3], [0, 2, 2], [2, 0, 1], [2, 3, -1], [3, 1, 4]];
  const h = Array(n).fill(0);
  for (let round = 0; round < n; round++)
    for (const [u, v, w] of edges) if (h[u] + w < h[v]) h[v] = h[u] + w;
  const rows = edges.map(([u, v, w]) => [`${u} → ${v}`, String(w), `h(${u}) = ${h[u]}`, `h(${v}) = ${h[v]}`, `${w} + ${h[u] < 0 ? `(${h[u]})` : h[u]} − ${h[v] < 0 ? `(${h[v]})` : h[v]} = ${w + h[u] - h[v]}`]);
  rows.push(['potentials', '', `h = [${h.join(', ')}]`, '', 'every new weight ≥ 0']);
  return table({
    title: "Johnson's reweighting: w'(u, v) = w(u, v) + h(u) − h(v)",
    subtitle: 'h = Bellman–Ford distances from a new vertex joined to everyone with weight 0; every path s → t shifts by h(s) − h(t)',
    columns: ['edge', 'w', 'h(u)', 'h(v)', "w'"],
    columnWidths: [100, 70, 150, 150, 260],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

const mstEdges = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [3, 4, 3], [2, 4, 9], [1, 4, 7]];

function kruskalRun() {
  const n = 5;
  const parent = Array.from({ length: n }, (_, i) => i);
  const find = (x) => (parent[x] === x ? x : (parent[x] = find(parent[x])));
  const sorted = [...mstEdges].sort((a, b) => a[2] - b[2]);
  const rows = [];
  const chosen = new Set();
  let total = 0;
  for (const [u, v, w] of sorted) {
    const a = find(u);
    const b = find(v);
    if (a === b) {
      rows.push([`${u} – ${v}`, String(w), 'same component → would close a cycle', 'skip', String(total)]);
      continue;
    }
    parent[a] = b;
    total += w;
    chosen.add(`${u}-${v}`);
    rows.push([`${u} – ${v}`, String(w), 'different components', 'take', String(total)]);
  }
  return { rows, chosen, total };
}

function mstPicture() {
  const { chosen, total } = kruskalRun();
  const nodes = { 0: [80, 120], 1: [260, 100], 2: [170, 270], 3: [400, 220], 4: [540, 110] };
  const width = 640;
  const height = 340;
  const parts = [
    text(24, 28, `Minimum spanning tree (total weight ${total})`, { size: 18, weight: 'bold' }),
    text(24, 52, 'cut property: the lightest edge crossing any cut belongs to some MST', { size: 13, fill: color.muted }),
  ];
  drawWeighted(parts, nodes, mstEdges, {
    directed: false,
    edgeStyle: (u, v) => (chosen.has(`${u}-${v}`) ? { stroke: color.green, width: 3.2 } : { stroke: color.border, dash: '5 4' }),
  });
  parts.push(legend(24, height - 24, [{ fill: color.greenFill, stroke: color.green, label: 'tree edge' }, { fill: color.background, label: 'unused edge (dashed)' }]));
  return svg(width, height, parts.join('\n'), 'Minimum spanning tree');
}

function kruskalTable() {
  const { rows } = kruskalRun();
  return table({
    title: "Kruskal: scan edges by weight, keep those joining two components (DSU)",
    subtitle: 'same graph; n − 1 = 4 edges are taken, the rest close cycles',
    columns: ['edge', 'w', 'DSU check', 'decision', 'total'],
    columnWidths: [90, 60, 330, 100, 90],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[3] === 'take' ? color.greenFill : color.background])),
  });
}

export default {
  [`${base}/01-dijkstra/images/shortest-path-tree.svg`]: dijkstraPicture(),
  [`${base}/01-dijkstra/images/heap-trace.svg`]: dijkstraTable(),
  [`${base}/02-bellman-ford-and-negative-cycles/images/rounds.svg`]: bellmanFordTable(),
  [`${base}/02-bellman-ford-and-negative-cycles/images/negative-cycle.svg`]: negativeCyclePicture(),
  [`${base}/03-floyd-warshall/images/matrix-by-k.svg`]: floydTable(),
  [`${base}/04-johnson/images/reweighting.svg`]: johnsonTable(),
  [`${base}/05-minimum-spanning-trees/images/mst.svg`]: mstPicture(),
  [`${base}/05-minimum-spanning-trees/images/kruskal-trace.svg`]: kruskalTable(),
};
