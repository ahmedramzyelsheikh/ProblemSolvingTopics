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

export default {
  [`${base}/01-vectors-and-orientation/images/cross-product.svg`]: crossPicture(),
};
