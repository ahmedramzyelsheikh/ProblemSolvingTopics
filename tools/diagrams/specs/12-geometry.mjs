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

export default {
  [`${base}/02-segment-intersection/images/cases.svg`]: segmentCasesPicture(),
  [`${base}/01-vectors-and-orientation/images/cross-product.svg`]: crossPicture(),
};
