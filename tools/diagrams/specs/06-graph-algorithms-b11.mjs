import { circle, color, legend, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/06-graph-algorithms';
const palette = [color.blueFill, color.greenFill, color.yellowFill, color.purpleFill, color.redFill, color.grayFill];
const strokePalette = [color.blue, color.green, color.orange, color.purple, color.red, color.muted];

function drawGraph(parts, nodes, edges, options = {}) {
  const { directed = false, radius = 20, fills = {}, strokes = {}, notes = {}, notesAbove = new Set(), edgeStyle = () => ({}), edgeLabel = () => null, noteColor = color.blue } = options;
  const keys = new Set(edges.map(([a, b]) => `${a}>${b}`));
  edges.forEach(([u, v], index) => {
    let [x1, y1] = nodes[u];
    let [x2, y2] = nodes[v];
    const dx = x2 - x1;
    const dy = y2 - y1;
    const length = Math.hypot(dx, dy) || 1;
    if (directed && String(u) !== String(v) && keys.has(`${v}>${u}`)) {
      const ox = (-dy / length) * 6;
      const oy = (dx / length) * 6;
      x1 += ox;
      y1 += oy;
      x2 += ox;
      y2 += oy;
    }
    const style = edgeStyle(u, v, index);
    const stroke = style.stroke ?? (directed ? color.muted : color.border);
    const arrow = directed ? (stroke === color.red ? 'arrow-red' : stroke === color.blue ? 'arrow-blue' : 'arrow') : null;
    const gap = radius + (directed ? 3 : 0);
    parts.push(line(x1 + (dx / length) * radius, y1 + (dy / length) * radius, x2 - (dx / length) * gap, y2 - (dy / length) * gap, {
      stroke,
      strokeWidth: style.width ?? 1.6,
      dash: style.dash,
      arrow,
    }));
    const label = edgeLabel(u, v, index);
    if (label !== null) {
      const mx = (x1 + x2) / 2 - (dy / length) * 12;
      const my = (y1 + y2) / 2 + (dx / length) * 12;
      parts.push(rect(mx - 10, my - 9, 20, 18, { fill: color.background, stroke: style.stroke ?? color.border, radius: 9 }));
      parts.push(text(mx, my + 1, label, { anchor: 'middle', size: 11, monospace: true, weight: 'bold' }));
    }
  });
  for (const [id, [x, y]] of Object.entries(nodes)) {
    parts.push(circle(x, y, radius, { fill: fills[id] ?? color.background, stroke: strokes[id] ?? color.muted, strokeWidth: strokes[id] ? 2.8 : 1.5 }));
    parts.push(text(x, y + 1, id, { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
    if (notes[id]) {
      const w = notes[id].length * 6.8 + 6;
      const ny = notesAbove.has(Number(id)) ? y - radius - 13 : y + radius + 13;
      parts.push(rect(x - w / 2, ny - 8, w, 16, { fill: color.background, stroke: color.background, radius: 3 }));
      parts.push(text(x, ny, notes[id], { anchor: 'middle', size: 11, monospace: true, fill: noteColor }));
    }
  }
}

function sccPicture() {
  const edges = [[0, 1], [1, 2], [2, 0], [1, 3], [3, 4], [4, 5], [5, 3], [2, 6], [6, 7], [7, 6], [5, 7]];
  const component = { 0: 0, 1: 0, 2: 0, 3: 1, 4: 1, 5: 1, 6: 2, 7: 2 };
  const nodes = { 0: [70, 150], 1: [180, 120], 2: [150, 250], 3: [310, 130], 4: [420, 95], 5: [420, 200], 6: [290, 320], 7: [430, 330] };
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Strongly connected components and the condensation DAG', { size: 18, weight: 'bold' }),
    text(24, 52, 'inside a component every vertex reaches every other; contracting the components always leaves a DAG', { size: 13, fill: color.muted }),
  ];
  const fills = {};
  for (const [v, c] of Object.entries(component)) fills[v] = palette[c];
  drawGraph(parts, nodes, edges, {
    directed: true,
    fills,
    edgeStyle: (u, v) => (component[u] === component[v] ? { stroke: strokePalette[component[u]], width: 2 } : { stroke: color.red, width: 2 }),
  });
  const dagNodes = { A: [640, 140], B: [780, 140], C: [710, 300] };
  const labels = [['A', '{0, 1, 2}', 0], ['B', '{3, 4, 5}', 1], ['C', '{6, 7}', 2]];
  drawGraph(parts, dagNodes, [['A', 'B'], ['A', 'C'], ['B', 'C']], { directed: true, radius: 26, fills: { A: palette[0], B: palette[1], C: palette[2] }, edgeStyle: () => ({ stroke: color.red, width: 2 }) });
  for (const [id, set] of labels) parts.push(text(dagNodes[id][0], dagNodes[id][1] + 42, set, { anchor: 'middle', size: 12, monospace: true }));
  parts.push(text(710, 372, 'topological order: A, B, C', { anchor: 'middle', size: 12, fill: color.green }));
  parts.push(line(540, 90, 540, 370, { stroke: color.border, dash: '4 4' }));
  return svg(width, height, parts.join('\n'), 'Strongly connected components');
}

function twoSatTable() {
  const clauses = [['x0', 'x1'], ['¬x0', 'x2'], ['¬x1', '¬x2'], ['¬x0', '¬x1']];
  const neg = (l) => (l.startsWith('¬') ? l.slice(1) : `¬${l}`);
  const rows = clauses.map(([a, b]) => [`${a} ∨ ${b}`, `${neg(a)} → ${b}`, `${neg(b)} → ${a}`]);
  rows.push(['SCC check', 'x and ¬x never share a component', 'satisfiable']);
  rows.push(['assignment', 'take the literal whose component is later', 'x0 = 0, x1 = 1, x2 = 0']);
  return table({
    title: '2-SAT: every clause a ∨ b becomes two implications',
    subtitle: 'if ¬a then b, and if ¬b then a; unsatisfiable exactly when some x and ¬x are in one strongly connected component',
    columns: ['clause', 'implication 1', 'implication 2'],
    columnWidths: [180, 340, 300],
    rows,
    rowFills: { [rows.length - 2]: color.greenFill, [rows.length - 1]: color.greenFill },
  });
}

function lowlinkData() {
  const n = 7;
  const edges = [[0, 1], [1, 2], [2, 0], [1, 3], [3, 4], [4, 5], [5, 3], [5, 6]];
  const adj = Array.from({ length: n }, () => []);
  edges.forEach(([u, v], id) => {
    adj[u].push([v, id]);
    adj[v].push([u, id]);
  });
  const tin = Array(n).fill(-1);
  const low = Array(n).fill(0);
  const bridges = new Set();
  const cuts = new Set();
  let timer = 0;
  const dfs = (u, parentEdge, root) => {
    tin[u] = low[u] = timer++;
    let children = 0;
    for (const [v, id] of adj[u]) {
      if (id === parentEdge) continue;
      if (tin[v] !== -1) {
        low[u] = Math.min(low[u], tin[v]);
        continue;
      }
      children++;
      dfs(v, id, false);
      low[u] = Math.min(low[u], low[v]);
      if (low[v] > tin[u]) bridges.add(id);
      if (!root && low[v] >= tin[u]) cuts.add(u);
    }
    if (root && children >= 2) cuts.add(u);
  };
  dfs(0, -1, true);
  return { edges, tin, low, bridges, cuts };
}

function bridgesPicture() {
  const { edges, tin, low, bridges, cuts } = lowlinkData();
  const nodes = { 0: [80, 110], 1: [200, 180], 2: [80, 260], 3: [340, 180], 4: [470, 110], 5: [470, 260], 6: [610, 260] };
  const width = 860;
  const height = 360;
  const parts = [
    text(24, 28, 'Bridges and articulation points from tin and low', { size: 18, weight: 'bold' }),
    text(24, 52, 'low[v] = smallest tin reachable from v’s subtree with one back edge; tree edge p–v is a bridge iff low[v] > tin[p]', { size: 13, fill: color.muted }),
  ];
  const notes = {};
  for (let v = 0; v < 7; v++) notes[v] = `tin ${tin[v]} · low ${low[v]}`;
  const strokes = {};
  for (const c of cuts) strokes[c] = color.orange;
  drawGraph(parts, nodes, edges, {
    notes,
    strokes,
    fills: Object.fromEntries([...cuts].map((c) => [c, color.yellowFill])),
    edgeStyle: (u, v, id) => (bridges.has(id) ? { stroke: color.red, width: 3 } : { stroke: color.muted, width: 1.6 }),
  });
  const tx = 680;
  parts.push(text(tx, 110, 'bridges (red):', { size: 13, weight: 'bold', fill: color.red }));
  [...bridges].forEach((id, k) => parts.push(text(tx, 134 + k * 22, `${edges[id][0]} – ${edges[id][1]}`, { size: 13, monospace: true, fill: color.red })));
  parts.push(text(tx, 200, 'articulation points:', { size: 13, weight: 'bold', fill: color.orange }));
  parts.push(text(tx, 224, [...cuts].sort().join(', '), { size: 13, monospace: true, fill: color.orange }));
  parts.push(text(tx, 260, 'non-root p is a cut', { size: 12, fill: color.muted }));
  parts.push(text(tx, 278, 'iff some child has', { size: 12, fill: color.muted }));
  parts.push(text(tx, 296, 'low[child] ≥ tin[p]', { size: 12, fill: color.muted, monospace: true }));
  return svg(width, height, parts.join('\n'), 'Bridges and articulation points');
}

function blocksPicture() {
  const { edges, cuts } = lowlinkData();
  const blockOf = [0, 0, 0, 1, 2, 2, 2, 3];
  const nodes = { 0: [80, 110], 1: [200, 180], 2: [80, 260], 3: [340, 180], 4: [470, 110], 5: [470, 260], 6: [610, 260] };
  const width = 960;
  const height = 340;
  const parts = [
    text(24, 28, 'Biconnected components (blocks) partition the edges', { size: 18, weight: 'bold' }),
    text(24, 52, 'blocks meet only at articulation points; every bridge is a block of its own; 2-edge-connected components remove the bridges instead', { size: 13, fill: color.muted }),
  ];
  drawGraph(parts, nodes, edges, {
    strokes: Object.fromEntries([...cuts].map((c) => [c, color.orange])),
    edgeStyle: (u, v, id) => ({ stroke: strokePalette[blockOf[id]], width: 3.2 }),
  });
  const tx = 680;
  ['{0–1, 1–2, 2–0}', '{1–3}', '{3–4, 4–5, 5–3}', '{5–6}'].forEach((label, k) => {
    parts.push(rect(tx, 98 + k * 34, 18, 18, { fill: palette[k], stroke: strokePalette[k], strokeWidth: 2 }));
    parts.push(text(tx + 28, 108 + k * 34, `block ${k + 1}: ${label}`, { size: 12, monospace: true }));
  });
  parts.push(text(tx, 260, '2-edge-connected:', { size: 12, weight: 'bold' }));
  parts.push(text(tx, 280, '{0,1,2} {3,4,5} {6}', { size: 12, monospace: true }));
  return svg(width, height, parts.join('\n'), 'Biconnected components');
}

function eulerPicture() {
  const edges = [[0, 1], [1, 2], [2, 0], [0, 3], [3, 4], [4, 0], [2, 4]];
  const n = 5;
  const adj = Array.from({ length: n }, () => []);
  edges.forEach(([u, v], id) => {
    adj[u].push([v, id]);
    adj[v].push([u, id]);
  });
  const degree = adj.map((a) => a.length);
  let start = degree.findIndex((d) => d % 2 === 1);
  if (start === -1) start = 0;
  const used = Array(edges.length).fill(false);
  const ptr = Array(n).fill(0);
  const stack = [start];
  const edgeStack = [-1];
  const path = [];
  const pathEdges = [];
  while (stack.length) {
    const u = stack[stack.length - 1];
    while (ptr[u] < adj[u].length && used[adj[u][ptr[u]][1]]) ptr[u]++;
    if (ptr[u] === adj[u].length) {
      path.push(stack.pop());
      pathEdges.push(edgeStack.pop());
      continue;
    }
    const [v, id] = adj[u][ptr[u]++];
    used[id] = true;
    stack.push(v);
    edgeStack.push(id);
  }
  path.reverse();
  pathEdges.reverse();
  const order = Array(edges.length).fill(0);
  pathEdges.slice(1).forEach((id, k) => {
    order[id] = k + 1;
  });
  const nodes = { 0: [260, 200], 1: [120, 100], 2: [120, 300], 3: [400, 100], 4: [400, 300] };
  const width = 820;
  const height = 380;
  const parts = [
    text(24, 28, "Euler path by Hierholzer's algorithm", { size: 18, weight: 'bold' }),
    text(24, 52, 'exactly two odd-degree vertices (2 and 4) → the path starts at one and ends at the other; labels give the order of the edges', { size: 13, fill: color.muted }),
  ];
  const notes = {};
  for (let v = 0; v < n; v++) notes[v] = `deg ${degree[v]}`;
  drawGraph(parts, nodes, edges, {
    notes,
    fills: Object.fromEntries(degree.map((d, v) => [v, d % 2 ? color.yellowFill : color.background])),
    edgeStyle: () => ({ stroke: color.blue, width: 2 }),
    edgeLabel: (u, v, id) => String(order[id]),
  });
  const tx = 500;
  parts.push(text(tx, 120, 'path:', { size: 13, weight: 'bold' }));
  parts.push(text(tx, 146, path.join(' → '), { size: 14, monospace: true, weight: 'bold', fill: color.blue }));
  [
    'walk unused edges from the start;',
    'when stuck, pop the vertex to the',
    'answer; the answer comes out',
    'reversed and splices every detour',
    '(sub-cycle) into the main walk',
  ].forEach((l, k) => parts.push(text(tx, 190 + k * 22, l, { size: 12, fill: color.muted })));
  return svg(width, height, parts.join('\n'), 'Euler path');
}

function functionalPicture() {
  const next = [1, 2, 3, 4, 2, 4, 5, 6, 9, 8];
  const n = next.length;
  const nodes = { 0: [80, 140], 1: [180, 140], 2: [290, 140], 3: [380, 220], 4: [290, 290], 5: [180, 290], 6: [80, 290], 7: [80, 380], 8: [560, 180], 9: [660, 180] };
  const onCycle = new Set([2, 3, 4, 8, 9]);
  const distance = {};
  for (let v = 0; v < n; v++) {
    let d = 0;
    let x = v;
    while (!onCycle.has(x)) {
      x = next[x];
      d++;
    }
    distance[v] = d;
  }
  const width = 800;
  const height = 450;
  const parts = [
    text(24, 28, 'Functional graph: every vertex has exactly one outgoing edge', { size: 18, weight: 'bold' }),
    text(24, 52, 'each component is one cycle with trees hanging into it (the "ρ" shape); the walk from any vertex ends on its cycle', { size: 13, fill: color.muted }),
  ];
  const notes = {};
  for (let v = 0; v < n; v++) notes[v] = onCycle.has(v) ? 'cycle' : `tail ${distance[v]}`;
  drawGraph(parts, nodes, next.map((v, u) => [u, v]), {
    directed: true,
    notes,
    notesAbove: new Set([2, 6]),
    fills: Object.fromEntries([...onCycle].map((v) => [v, v >= 8 ? color.purpleFill : color.greenFill])),
    edgeStyle: (u) => (onCycle.has(u) ? { stroke: color.blue, width: 2.4 } : {}),
  });
  const tx = 480;
  ['component 1: cycle 2 → 3 → 4 → 2 (length 3)', 'component 2: cycle 8 ⇄ 9 (length 2)', 'steps(7, 3) = 3 + (4 → 2 → 3) = 5', 'steps(0, 1) = tail(0) − tail(1) = 1', 'steps(1, 0) = none (0 is not ahead of 1)'].forEach((l, k) =>
    parts.push(text(tx, 290 + k * 24, l, { size: 12, monospace: true, fill: k < 2 ? color.text : color.green })),
  );
  return svg(width, height, parts.join('\n'), 'Functional graph');
}

export default {
  [`${base}/06-strongly-connected-components/images/scc-condensation.svg`]: sccPicture(),
  [`${base}/07-two-sat/images/implications.svg`]: twoSatTable(),
  [`${base}/08-bridges-and-articulation-points/images/lowlink.svg`]: bridgesPicture(),
  [`${base}/09-biconnected-components/images/blocks.svg`]: blocksPicture(),
  [`${base}/10-euler-paths/images/hierholzer.svg`]: eulerPicture(),
  [`${base}/11-functional-graphs/images/rho-shape.svg`]: functionalPicture(),
};
