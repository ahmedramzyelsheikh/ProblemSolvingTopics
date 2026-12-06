import { circle, color, line, path, svg, table, text } from '../lib.mjs';

const base = 'topics/12-geometry';

// A small coordinate frame: maps plane coordinates to SVG pixels.
function frame(originX, originY, scale) {
  return { px: (x) => originX + x * scale, py: (y) => originY - y * scale };
}

function grid(f, xMin, xMax, yMin, yMax) {
  const parts = [];
  for (let x = xMin; x <= xMax; x++) parts.push(line(f.px(x), f.py(yMin), f.px(x), f.py(yMax), { stroke: color.border, strokeWidth: x === 0 ? 1.4 : 0.6 }));
  for (let y = yMin; y <= yMax; y++) parts.push(line(f.px(xMin), f.py(y), f.px(xMax), f.py(y), { stroke: color.border, strokeWidth: y === 0 ? 1.4 : 0.6 }));
  return parts;
}

function polygonPath(f, points) {
  return points.map(([x, y], i) => `${i ? 'L' : 'M'} ${f.px(x).toFixed(1)} ${f.py(y).toFixed(1)}`).join(' ') + ' Z';
}

function crossPicture() {
  const parts = [
    text(24, 28, 'Cross product = signed area; its sign is the orientation', { size: 18, weight: 'bold' }),
    text(24, 52, 'a × b = a.x·b.y − a.y·b.x: positive when b is counter-clockwise from a; a · b = |a||b| cos θ', { size: 13, fill: color.muted }),
  ];
  const f = frame(80, 330, 40);
  parts.push(...grid(f, 0, 6, 0, 5));
  const a = [4, 1];
  const b = [1, 3];
  parts.push(path(polygonPath(f, [[0, 0], a, [a[0] + b[0], a[1] + b[1]], b]), { fill: color.blueFill, stroke: color.blue, strokeWidth: 1 }));
  parts.push(line(f.px(0), f.py(0), f.px(a[0]), f.py(a[1]), { stroke: color.red, strokeWidth: 2.5, arrow: 'arrow-red' }));
  parts.push(line(f.px(0), f.py(0), f.px(b[0]), f.py(b[1]), { stroke: color.blue, strokeWidth: 2.5, arrow: 'arrow-blue' }));
  parts.push(text(f.px(a[0]) + 6, f.py(a[1]) + 12, 'a = (4, 1)', { size: 13, monospace: true, fill: color.red }));
  parts.push(text(f.px(b[0]) - 20, f.py(b[1]) - 12, 'b = (1, 3)', { size: 13, monospace: true, fill: color.blue }));
  parts.push(text(f.px(2.2), f.py(2.1), 'area 11', { size: 13, weight: 'bold', anchor: 'middle' }));
  parts.push(text(80, 362, 'a × b = 4·3 − 1·1 = 11 > 0: b is to the left of a', { size: 13, monospace: true }));
  parts.push(text(80, 384, 'a · b = 4·1 + 1·3 = 7 > 0: the angle is acute', { size: 13, monospace: true }));

  const cases = [
    { title: 'left turn: cross > 0', pts: [[0, 0], [3, 1], [2, 3]], tone: color.green },
    { title: 'right turn: cross < 0', pts: [[0, 0], [3, 1], [4, -1.5]], tone: color.red },
    { title: 'collinear: cross = 0', pts: [[0, 0], [2, 1], [4, 2]], tone: color.muted },
  ];
  cases.forEach((c, k) => {
    const g = frame(470 + k * 170, 230, 26);
    parts.push(text(g.px(0) - 6, 110, c.title, { size: 13, weight: 'bold', fill: c.tone }));
    const [p, q, r] = c.pts;
    parts.push(line(g.px(p[0]), g.py(p[1]), g.px(q[0]), g.py(q[1]), { stroke: c.tone, strokeWidth: 2.2, arrow: 'arrow' }));
    parts.push(line(g.px(q[0]), g.py(q[1]), g.px(r[0]), g.py(r[1]), { stroke: c.tone, strokeWidth: 2.2, arrow: 'arrow' }));
    ['A', 'B', 'C'].forEach((name, i) => {
      const [x, y] = c.pts[i];
      parts.push(circle(g.px(x), g.py(y), 4, { fill: c.tone, stroke: c.tone }));
      parts.push(text(g.px(x) + 7, g.py(y) - 8, name, { size: 12, weight: 'bold' }));
    });
  });
  parts.push(text(470, 330, 'orientation(A, B, C) = sign(cross(B − A, C − A))', { size: 13, monospace: true }));
  parts.push(text(470, 352, 'exact with 64-bit integers for coordinates up to 10⁹', { size: 13, fill: color.muted }));
  return svg(990, 410, parts.join('\n'), 'Cross product and orientation');
}

function orientationSign(a, b, c) {
  const v = (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
  return v > 0 ? '+' : v < 0 ? '−' : '0';
}

function segmentCasesPicture() {
  const cases = [
    { title: 'proper crossing', ab: [[0, 0], [4, 3]], cd: [[0, 3], [4, 0]], verdict: 'signs differ on both: intersect' },
    { title: 'touching at an endpoint', ab: [[0, 0], [2, 2]], cd: [[2, 2], [4, 0]], verdict: 'a zero + on_segment: intersect' },
    { title: 'collinear overlap', ab: [[0, 0], [3, 3]], cd: [[2, 2], [4, 4]], verdict: 'all zero, boxes overlap: intersect' },
    { title: 'collinear, apart', ab: [[0, 0], [1, 1]], cd: [[3, 3], [4, 4]], verdict: 'all zero, boxes apart: no' },
  ];
  const parts = [
    text(24, 28, 'Segment intersection from four orientations', { size: 18, weight: 'bold' }),
    text(24, 52, 'o1 = orient(a, b, c), o2 = orient(a, b, d), o3 = orient(c, d, a), o4 = orient(c, d, b)', { size: 13, fill: color.muted, monospace: true }),
  ];
  cases.forEach((c, k) => {
    const f = frame(40 + k * 240, 250, 38);
    const [a, b] = c.ab;
    const [p, q] = c.cd;
    parts.push(text(f.px(0) - 10, 86, c.title, { size: 14, weight: 'bold' }));
    parts.push(line(f.px(a[0]), f.py(a[1]), f.px(b[0]), f.py(b[1]), { stroke: color.blue, strokeWidth: 3 }));
    parts.push(line(f.px(p[0]), f.py(p[1]), f.px(q[0]), f.py(q[1]), { stroke: color.orange, strokeWidth: 3, dash: c.title.startsWith('collinear') ? '6 4' : undefined }));
    [['a', a, color.blue], ['b', b, color.blue], ['c', p, color.orange], ['d', q, color.orange]].forEach(([name, [x, y], tone], i) => {
      parts.push(circle(f.px(x), f.py(y), 4.5, { fill: tone, stroke: tone }));
      parts.push(text(f.px(x) + (i % 2 ? 8 : -16), f.py(y) + (i < 2 ? 16 : -10), name, { size: 13, weight: 'bold', fill: tone }));
    });
    const signs = [orientationSign(a, b, p), orientationSign(a, b, q), orientationSign(p, q, a), orientationSign(p, q, b)];
    parts.push(text(f.px(0) - 10, 290, `o1..o4 = ${signs.join(' ')}`, { size: 13, monospace: true }));
    parts.push(text(f.px(0) - 10, 312, c.verdict, { size: 12, fill: c.verdict.endsWith('no') ? color.red : color.green }));
  });
  return svg(990, 335, parts.join('\n'), 'Segment intersection cases');
}

const gcd = (a, b) => (b === 0 ? Math.abs(a) : gcd(b, a % b));

function locateLattice(poly, [x, y]) {
  let inside = false;
  for (let i = 0; i < poly.length; i++) {
    const [ax, ay] = poly[i];
    const [bx, by] = poly[(i + 1) % poly.length];
    const c = (bx - ax) * (y - ay) - (by - ay) * (x - ax);
    if (c === 0 && Math.min(ax, bx) <= x && x <= Math.max(ax, bx) && Math.min(ay, by) <= y && y <= Math.max(ay, by)) return 0;
    if ((ay > y) !== (by > y) && (c > 0) === (by > ay)) inside = !inside;
  }
  return inside ? 1 : -1;
}

function pickPicture() {
  const poly = [[0, 0], [6, 2], [5, 6], [2, 5], [-1, 3]];
  const f = frame(70, 380, 44);
  const parts = [
    text(24, 28, 'Shoelace area and Pick\'s theorem', { size: 18, weight: 'bold' }),
    text(24, 52, 'A = I + B/2 − 1 for a simple polygon with lattice vertices', { size: 13, fill: color.muted }),
  ];
  parts.push(...grid(f, -1, 6, 0, 6));
  parts.push(path(polygonPath(f, poly), { fill: color.blueFill, stroke: color.blue, strokeWidth: 2 }));
  let boundary = 0;
  let inside = 0;
  for (let x = -1; x <= 6; x++) {
    for (let y = 0; y <= 6; y++) {
      const where = locateLattice(poly, [x, y]);
      if (where === 0) {
        boundary++;
        parts.push(circle(f.px(x), f.py(y), 5, { fill: color.orange, stroke: color.orange }));
      } else if (where === 1) {
        inside++;
        parts.push(circle(f.px(x), f.py(y), 5, { fill: color.green, stroke: color.green }));
      }
    }
  }
  let twice = 0;
  const rows = poly.map(([x, y], i) => {
    const [nx, ny] = poly[(i + 1) % poly.length];
    const c = x * ny - y * nx;
    twice += c;
    return `(${x}, ${y}) × (${nx}, ${ny}) = ${c}`;
  });
  const edgeGcd = poly.map(([x, y], i) => {
    const [nx, ny] = poly[(i + 1) % poly.length];
    return gcd(Math.abs(nx - x), Math.abs(ny - y));
  });
  const lines = [
    'shoelace: 2A = Σ cross(p_i, p_i+1)',
    ...rows.map((r) => `  ${r}`),
    `  2A = ${twice}, A = ${twice / 2}`,
    '',
    `boundary B = Σ gcd(|dx|, |dy|) = ${edgeGcd.join(' + ')} = ${edgeGcd.reduce((a, b) => a + b, 0)}`,
    `interior I = (2A − B + 2) / 2 = (${twice} − ${boundary} + 2) / 2 = ${(twice - boundary + 2) / 2}`,
    `counted on the grid: B = ${boundary} (orange), I = ${inside} (green)`,
  ];
  lines.forEach((t, k) => parts.push(text(460, 100 + k * 24, t, { size: 13, monospace: true, fill: k === lines.length - 1 ? color.green : color.text })));
  return svg(1000, 410, parts.join('\n'), 'Shoelace area and Pick\'s theorem');
}

function rayCastingPicture() {
  const poly = [[0, 0], [8, 0], [8, 6], [5, 2], [3, 5], [0, 6]];
  const f = frame(60, 360, 40);
  const parts = [
    text(24, 28, 'Ray casting: count edge crossings to the right', { size: 18, weight: 'bold' }),
    text(24, 52, 'an edge counts when exactly one endpoint is strictly above the ray and the point is on the correct side', { size: 13, fill: color.muted }),
  ];
  parts.push(...grid(f, 0, 10, 0, 7));
  parts.push(path(polygonPath(f, poly), { fill: color.blueFill, stroke: color.blue, strokeWidth: 2 }));
  const queries = [
    { p: [1, 3], tone: color.green },
    { p: [4, 4], tone: color.red },
    { p: [6, 1], tone: color.green },
  ];
  const notes = [];
  queries.forEach(({ p: [x, y], tone }) => {
    parts.push(line(f.px(x), f.py(y), f.px(10), f.py(y), { stroke: tone, strokeWidth: 1.8, dash: '6 4', arrow: tone === color.red ? 'arrow-red' : 'arrow' }));
    parts.push(circle(f.px(x), f.py(y), 5.5, { fill: tone, stroke: tone }));
    let count = 0;
    for (let i = 0; i < poly.length; i++) {
      const [ax, ay] = poly[i];
      const [bx, by] = poly[(i + 1) % poly.length];
      if ((ay > y) === (by > y)) continue;
      const c = (bx - ax) * (y - ay) - (by - ay) * (x - ax);
      if ((c > 0) !== (by > ay)) continue;
      count++;
      const ix = ax + ((y - ay) * (bx - ax)) / (by - ay);
      parts.push(circle(f.px(ix), f.py(y), 4, { fill: color.background, stroke: tone, strokeWidth: 2 }));
    }
    notes.push({ text: `(${x}, ${y}): ${count} crossing${count === 1 ? '' : 's'} → ${count % 2 ? 'inside' : 'outside'}`, tone });
  });
  notes.forEach((n, k) => parts.push(text(510, 120 + k * 28, n.text, { size: 14, monospace: true, fill: n.tone })));
  [
    'odd number of crossings  → inside',
    'even number of crossings → outside',
    'on an edge (orientation 0, in the box) → boundary',
    '',
    'the half-open rule "one endpoint strictly above"',
    'counts a ray through a vertex exactly once',
  ].forEach((t, k) => parts.push(text(510, 230 + k * 22, t, { size: 13, fill: k < 3 ? color.text : color.muted })));
  return svg(990, 400, parts.join('\n'), 'Ray casting');
}

function monotoneChainTable() {
  const points = [[0, 0], [4, 0], [4, 4], [0, 4], [2, 2], [1, 3], [3, 1], [2, 5]].sort((a, b) => a[0] - b[0] || a[1] - b[1]);
  const cross = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
  const name = (p) => `(${p[0]},${p[1]})`;
  const rows = [];
  const hull = [];
  const step = (p, phase, floor) => {
    const popped = [];
    while (hull.length >= floor + 2 && cross(hull[hull.length - 2], hull[hull.length - 1], p) <= 0) popped.push(name(hull.pop()));
    hull.push(p);
    rows.push([phase, name(p), popped.length ? popped.join(' ') : '—', hull.map(name).join(' ')]);
  };
  points.forEach((p) => step(p, 'lower', 0));
  const lower = hull.length;
  for (let i = points.length - 2; i >= 0; i--) step(points[i], 'upper', lower - 1);
  hull.pop();
  rows.push(['', '', 'drop the repeated first point', hull.map(name).join(' ')]);
  return table({
    title: 'Andrew\'s monotone chain on 8 points',
    subtitle: 'sort by (x, y); sweep left → right for the lower hull, right → left for the upper; pop while the turn is not left',
    columns: ['chain', 'point', 'popped (non-left turn)', 'chain after'],
    columnWidths: [80, 90, 260, 420],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function caliperTable() {
  const hull = [[0, 0], [5, -1], [8, 2], [7, 5], [3, 6], [-1, 3]];
  const h = hull.length;
  const sub = (a, b) => [a[0] - b[0], a[1] - b[1]];
  const crossV = (a, b) => a[0] * b[1] - a[1] * b[0];
  const d2 = (a, b) => (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2;
  const name = (i) => `P${i}(${hull[i][0]},${hull[i][1]})`;
  const rows = [];
  let best = -1;
  let bestPair = '';
  let width = Infinity;
  for (let i = 0, j = 1; i < h; i++) {
    const next = (i + 1) % h;
    const start = j;
    while (crossV(sub(hull[next], hull[i]), sub(hull[(j + 1) % h], hull[j])) > 0) j = (j + 1) % h;
    const a = d2(hull[i], hull[j]);
    const b = d2(hull[next], hull[j]);
    if (a > best) {
      best = a;
      bestPair = `P${i}–P${j}`;
    }
    if (b > best) {
      best = b;
      bestPair = `P${next}–P${j}`;
    }
    const height = crossV(sub(hull[next], hull[i]), sub(hull[j], hull[i])) / Math.sqrt(d2(hull[next], hull[i]));
    width = Math.min(width, height);
    rows.push([`P${i}P${next}`, start === j ? `P${j}` : `P${start} → P${j}`, `${name(i).split('(')[0]}–P${j}: ${a},  P${next}–P${j}: ${b}`, height.toFixed(3)]);
  }
  rows.push(['', '', `diameter² = ${best} (${bestPair})`, `width = ${width.toFixed(3)}`]);
  return table({
    title: 'Rotating calipers on a hexagon: one pass around the hull',
    subtitle: 'for each edge, move j forward while the triangle (edge, j) grows; j is the antipodal vertex of the edge',
    columns: ['edge', 'antipodal j', 'squared distances checked', 'edge-to-j height'],
    columnWidths: [80, 130, 360, 160],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function closestPairPicture() {
  const pts = [[1, 2], [2, 7], [3, 4], [4, 9], [5.5, 1], [6, 5.5], [7.2, 6.6], [8, 2], [9, 8], [10, 4], [11, 7], [12, 1]].sort((a, b) => a[0] - b[0]);
  const scale = 34;
  const f = frame(60, 420, scale);
  const dist = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
  const bestIn = (list) => {
    let best = [Infinity, null, null];
    for (let i = 0; i < list.length; i++) for (let j = i + 1; j < list.length; j++) if (dist(list[i], list[j]) < best[0]) best = [dist(list[i], list[j]), list[i], list[j]];
    return best;
  };
  const mid = pts.length / 2;
  const splitX = (pts[mid - 1][0] + pts[mid][0]) / 2;
  const left = bestIn(pts.slice(0, mid));
  const right = bestIn(pts.slice(mid));
  const delta = Math.min(left[0], right[0]);
  const overall = bestIn(pts);
  const parts = [
    text(24, 28, 'Closest pair: solve both halves, then check only the strip', { size: 18, weight: 'bold' }),
    text(24, 52, 'δ = best distance inside a half; a closer pair must cross the split line and lie within δ of it', { size: 13, fill: color.muted }),
  ];
  parts.push(...grid(f, 0, 13, 0, 9));
  parts.push(`<rect x="${f.px(splitX - delta).toFixed(1)}" y="${f.py(9)}" width="${(2 * delta * scale).toFixed(1)}" height="${9 * scale}" fill="${color.yellowFill}" fill-opacity="0.7"/>`);
  parts.push(line(f.px(splitX), f.py(9.3), f.px(splitX), f.py(0), { stroke: color.text, strokeWidth: 2, dash: '6 4' }));
  [[left, color.blue], [right, color.purple], [overall, color.red]].forEach(([[, a, b], tone]) => {
    parts.push(line(f.px(a[0]), f.py(a[1]), f.px(b[0]), f.py(b[1]), { stroke: tone, strokeWidth: 3 }));
  });
  pts.forEach(([x, y]) => parts.push(circle(f.px(x), f.py(y), 5, { fill: x < splitX ? color.blue : color.purple, stroke: color.text, strokeWidth: 0.8 })));
  [
    { t: `left half best  δ_L = ${left[0].toFixed(2)}`, c: color.blue },
    { t: `right half best δ_R = ${right[0].toFixed(2)}`, c: color.purple },
    { t: `strip = |x − split| < δ = ${delta.toFixed(2)} (yellow)`, c: color.text },
    { t: `crossing pair found in the strip: ${overall[0].toFixed(2)}`, c: color.red },
    { t: '', c: color.text },
    { t: 'strip points sorted by y: each is compared only', c: color.muted },
    { t: 'with predecessors less than δ below it — at', c: color.muted },
    { t: 'most a constant number — so a level is O(n)', c: color.muted },
  ].forEach(({ t, c }, k) => parts.push(text(640, 110 + k * 24, t, { size: 13, monospace: k < 4, fill: c })));
  return svg(1000, 445, parts.join('\n'), 'Closest pair');
}

function halfPlanePicture() {
  // Each constraint a·x + b·y ≤ c.
  const constraints = [
    { a: -1, b: 0, c: 0, label: 'x ≥ 0' },
    { a: 0, b: -1, c: 0, label: 'y ≥ 0' },
    { a: 1, b: 1, c: 7, label: 'x + y ≤ 7' },
    { a: -1, b: 1, c: 3, label: 'y ≤ x + 3' },
    { a: 2, b: -1, c: 9, label: '2x − y ≤ 9' },
  ];
  let polygon = [[-1, -1], [9, -1], [9, 8], [-1, 8]];
  for (const { a, b, c } of constraints) {
    const inside = ([x, y]) => a * x + b * y <= c + 1e-12;
    const next = [];
    polygon.forEach((p, i) => {
      const q = polygon[(i + 1) % polygon.length];
      if (inside(p)) next.push(p);
      if (inside(p) !== inside(q)) {
        const t = (c - a * p[0] - b * p[1]) / (a * (q[0] - p[0]) + b * (q[1] - p[1]));
        next.push([p[0] + t * (q[0] - p[0]), p[1] + t * (q[1] - p[1])]);
      }
    });
    polygon = next;
  }
  const f = frame(70, 390, 36);
  const parts = [
    text(24, 28, 'Half-plane intersection: the region satisfying every constraint', { size: 18, weight: 'bold' }),
    text(24, 52, 'sort the boundary lines by angle; a deque keeps the lines that still contribute an edge', { size: 13, fill: color.muted }),
  ];
  parts.push(...grid(f, -1, 9, -1, 8));
  parts.push(path(polygonPath(f, polygon), { fill: color.greenFill, stroke: color.green, strokeWidth: 3 }));
  const palette = [color.blue, color.purple, color.orange, color.red, color.muted];
  constraints.forEach(({ a, b, c, label }, k) => {
    // Clip the line a·x + b·y = c to the drawing box.
    const ends = [];
    for (const x of [-1, 9]) if (b !== 0) ends.push([x, (c - a * x) / b]);
    for (const y of [-1, 8]) if (a !== 0) ends.push([(c - b * y) / a, y]);
    const visible = ends.filter(([x, y]) => x >= -1 - 1e-9 && x <= 9 + 1e-9 && y >= -1 - 1e-9 && y <= 8 + 1e-9);
    if (visible.length >= 2) {
      const [p, q] = visible;
      parts.push(line(f.px(p[0]), f.py(p[1]), f.px(q[0]), f.py(q[1]), { stroke: palette[k], strokeWidth: 1.5, dash: '6 4' }));
    }
    parts.push(text(560, 120 + k * 26, label, { size: 14, monospace: true, fill: palette[k], weight: 'bold' }));
  });
  polygon.forEach(([x, y]) => parts.push(circle(f.px(x), f.py(y), 4.5, { fill: color.green, stroke: color.green })));
  const area = Math.abs(polygon.reduce((s, p, i) => s + p[0] * polygon[(i + 1) % polygon.length][1] - p[1] * polygon[(i + 1) % polygon.length][0], 0)) / 2;
  [
    `feasible region: ${polygon.length} vertices, area ${area.toFixed(2)}`,
    'every constraint is a line with its allowed side;',
    'each vertex is the intersection of two neighbours',
    'in angular order — O(n log n) with the deque',
  ].forEach((t, k) => parts.push(text(560, 270 + k * 24, t, { size: 13, fill: k === 0 ? color.green : color.muted })));
  return svg(1000, 450, parts.join('\n'), 'Half-plane intersection');
}

function circlesPicture() {
  const pts = [[1, 2], [2, 6], [4, 1], [5, 5], [3, 3], [6, 3], [7, 6.5], [2.5, 4.5], [5.5, 1.5]];
  const dist = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
  const circum = (a, b, c) => {
    const ab = [b[0] - a[0], b[1] - a[1]];
    const ac = [c[0] - a[0], c[1] - a[1]];
    const den = 2 * (ab[0] * ac[1] - ab[1] * ac[0]);
    if (Math.abs(den) < 1e-12) return null;
    const ab2 = ab[0] ** 2 + ab[1] ** 2;
    const ac2 = ac[0] ** 2 + ac[1] ** 2;
    const centre = [a[0] + (ac[1] * ab2 - ab[1] * ac2) / den, a[1] + (ab[0] * ac2 - ac[0] * ab2) / den];
    return { c: centre, r: dist(centre, a), on: [a, b, c] };
  };
  let best = null;
  const tryCircle = (c) => {
    if (c && pts.every((p) => dist(p, c.c) <= c.r + 1e-9) && (!best || c.r < best.r)) best = c;
  };
  for (let i = 0; i < pts.length; i++) {
    for (let j = i + 1; j < pts.length; j++) {
      const m = [(pts[i][0] + pts[j][0]) / 2, (pts[i][1] + pts[j][1]) / 2];
      tryCircle({ c: m, r: dist(pts[i], pts[j]) / 2, on: [pts[i], pts[j]] });
      for (let k = j + 1; k < pts.length; k++) tryCircle(circum(pts[i], pts[j], pts[k]));
    }
  }
  const f = frame(110, 400, 40);
  const parts = [
    text(24, 28, 'Circles: minimum enclosing circle and circle intersections', { size: 18, weight: 'bold' }),
    text(24, 52, 'the smallest enclosing circle is fixed by 2 or 3 points on its boundary — Welzl finds them in expected O(n)', { size: 13, fill: color.muted }),
  ];
  parts.push(circle(f.px(best.c[0]), f.py(best.c[1]), best.r * 40, { fill: color.blueFill, stroke: color.blue, strokeWidth: 2.5 }));
  parts.push(circle(f.px(best.c[0]), f.py(best.c[1]), 3, { fill: color.blue, stroke: color.blue }));
  pts.forEach((p) => {
    const boundary = best.on.some((q) => q === p);
    parts.push(circle(f.px(p[0]), f.py(p[1]), boundary ? 6 : 4.5, { fill: boundary ? color.red : color.text, stroke: boundary ? color.red : color.text }));
  });
  parts.push(text(f.px(best.c[0]) + 8, f.py(best.c[1]) + 16, `r = ${best.r.toFixed(3)}`, { size: 13, monospace: true, fill: color.blue }));

  const g = frame(640, 235, 19);
  const A = { c: [0, 0], r: 5 };
  const B = { c: [8, 0], r: 5 };
  [A, B].forEach((C, k) => parts.push(circle(g.px(C.c[0]), g.py(C.c[1]), C.r * 19, { fill: 'none', stroke: k ? color.purple : color.orange, strokeWidth: 2 })));
  parts.push(line(g.px(0), g.py(0), g.px(8), g.py(0), { stroke: color.muted, dash: '4 3' }));
  parts.push(line(g.px(4), g.py(3), g.px(4), g.py(-3), { stroke: color.green, strokeWidth: 2 }));
  [[4, 3], [4, -3]].forEach(([x, y]) => parts.push(circle(g.px(x), g.py(y), 5, { fill: color.green, stroke: color.green })));
  parts.push(text(g.px(4) + 8, g.py(3) - 10, '(4, ±3)', { size: 12, monospace: true, fill: color.green }));
  [
    'two circles, centres d = 8 apart, radii 5 and 5:',
    'x = (d² + r₁² − r₂²) / 2d = 4 along the centre line,',
    'h = √(r₁² − x²) = 3 on both sides of it',
  ].forEach((t, k) => parts.push(text(560, 380 + k * 20, t, { size: 12, fill: color.muted })));
  return svg(1000, 470, parts.join('\n'), 'Circles');
}

export default {
  [`${base}/09-circles/images/circles.svg`]: circlesPicture(),
  [`${base}/08-half-plane-intersection/images/region.svg`]: halfPlanePicture(),
  [`${base}/07-closest-pair/images/strip.svg`]: closestPairPicture(),
  [`${base}/06-rotating-calipers/images/antipodal.svg`]: caliperTable(),
  [`${base}/05-convex-hull/images/monotone-chain.svg`]: monotoneChainTable(),
  [`${base}/04-point-in-polygon/images/ray-casting.svg`]: rayCastingPicture(),
  [`${base}/03-polygon-area-and-picks-theorem/images/pick.svg`]: pickPicture(),
  [`${base}/02-segment-intersection/images/cases.svg`]: segmentCasesPicture(),
  [`${base}/01-vectors-and-orientation/images/cross-product.svg`]: crossPicture(),
};
