import { circle, color, line, path, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/03-math';

const binomial = (n, k) => {
  if (k < 0 || k > n) return 0;
  let r = 1;
  for (let i = 1; i <= k; i++) r = (r * (n - k + i)) / i;
  return Math.round(r);
};

function pascalTriangle() {
  const rows = 8;
  const width = 820;
  const height = 470;
  const cellW = 64;
  const cellH = 40;
  const top = 86;
  const parts = [
    text(24, 28, "Pascal's triangle: C(n, k) = C(n−1, k−1) + C(n−1, k)", { size: 18, weight: 'bold' }),
    text(24, 52, 'each entry is the sum of the two above it; row n sums to 2^n; highlighted: C(6, 2) = C(5, 1) + C(5, 2) = 5 + 10', { size: 13, fill: color.muted }),
  ];
  const position = (n, k) => [width / 2 - 70 + (k - n / 2) * cellW, top + n * (cellH + 6)];
  for (let n = 0; n < rows; n++) {
    parts.push(text(30, position(n, 0)[1] + cellH / 2, `n = ${n}`, { size: 12, fill: color.muted, monospace: true }));
    for (let k = 0; k <= n; k++) {
      const [x, y] = position(n, k);
      let fill = color.background;
      let stroke = color.border;
      if (n === 6 && k === 2) {
        fill = color.greenFill;
        stroke = color.green;
      } else if (n === 5 && (k === 1 || k === 2)) {
        fill = color.blueFill;
        stroke = color.blue;
      }
      parts.push(rect(x - cellW / 2 + 4, y, cellW - 8, cellH, { fill, stroke, strokeWidth: stroke === color.border ? 1 : 2 }));
      parts.push(text(x, y + cellH / 2 + 1, String(binomial(n, k)), { anchor: 'middle', size: 15, monospace: true, weight: n === 6 && k === 2 ? 'bold' : 'normal' }));
    }
    parts.push(text(width - 140, position(n, 0)[1] + cellH / 2, `sum = ${2 ** n}`, { size: 12, fill: color.muted, monospace: true }));
  }
  const [x1, y1] = position(5, 1);
  const [x2, y2] = position(5, 2);
  const [x3, y3] = position(6, 2);
  parts.push(line(x1 + 8, y1 + cellH, x3 - 10, y3 - 2, { stroke: color.blue, strokeWidth: 2, arrow: 'arrow-blue' }));
  parts.push(line(x2 - 8, y2 + cellH, x3 + 10, y3 - 2, { stroke: color.blue, strokeWidth: 2, arrow: 'arrow-blue' }));
  return svg(width, height, parts.join('\n'), "Pascal's triangle");
}

function lucasTable() {
  const n = 14;
  const k = 5;
  const p = 3;
  const digits = (x) => {
    const d = [];
    while (x > 0) {
      d.push(x % p);
      x = Math.floor(x / p);
    }
    return d;
  };
  const nd = digits(n);
  const kd = digits(k);
  while (kd.length < nd.length) kd.push(0);
  const rows = [];
  let product = 1;
  for (let i = nd.length - 1; i >= 0; i--) {
    const c = binomial(nd[i], kd[i]) % p;
    product = (product * c) % p;
    rows.push([`3^${i}`, String(nd[i]), String(kd[i]), `C(${nd[i]}, ${kd[i]}) = ${binomial(nd[i], kd[i])}`, String(product)]);
  }
  rows.push(['check', `14 = 112₃`, `5 = 012₃`, `C(14, 5) = ${binomial(14, 5)}`, `${binomial(14, 5)} mod 3 = ${binomial(14, 5) % 3}`]);
  return table({
    title: "Lucas' theorem: C(14, 5) mod 3",
    subtitle: 'write n and k in base p; the answer is the product of the digit-wise binomials (0 as soon as a k-digit exceeds its n-digit)',
    columns: ['digit', 'n digit', 'k digit', 'digit binomial', 'running product mod 3'],
    columnWidths: [80, 120, 120, 220, 220],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function dyckPaths() {
  const sequences = ['((()))', '(()())', '(())()', '()(())', '()()()'];
  const width = 860;
  const height = 300;
  const step = 22;
  const parts = [
    text(24, 28, 'Catalan number C₃ = 5: the balanced sequences of 3 bracket pairs as mountain paths', { size: 18, weight: 'bold' }),
    text(24, 52, '"(" goes up, ")" goes down; a sequence is balanced exactly when its path never dips below the ground line', { size: 13, fill: color.muted }),
  ];
  sequences.forEach((s, index) => {
    const x0 = 40 + index * 165;
    const ground = 210;
    parts.push(line(x0 - 6, ground, x0 + step * 6 + 6, ground, { stroke: color.border, strokeWidth: 1.5 }));
    let x = x0;
    let y = ground;
    const points = [[x, y]];
    for (const ch of s) {
      x += step;
      y += ch === '(' ? -step : step;
      points.push([x, y]);
    }
    parts.push(path(`M ${points.map(([px, py]) => `${px} ${py}`).join(' L ')}`, { stroke: color.blue, strokeWidth: 2.5 }));
    for (const [px, py] of points) parts.push(circle(px, py, 3.5, { fill: color.blue, stroke: color.blue }));
    parts.push(text(x0 + step * 3, 246, s, { anchor: 'middle', size: 15, monospace: true, weight: 'bold' }));
  });
  parts.push(text(24, 280, 'C_n = C(2n, n) / (n + 1) = 1, 1, 2, 5, 14, 42, 132, …', { size: 13, monospace: true, fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Catalan mountain paths');
}

function stirlingTable() {
  const n = 6;
  const s = Array.from({ length: n + 1 }, () => Array(n + 1).fill(0));
  s[0][0] = 1;
  for (let i = 1; i <= n; i++)
    for (let k = 1; k <= i; k++) s[i][k] = s[i - 1][k - 1] + k * s[i - 1][k];
  const rows = [];
  for (let i = 0; i <= n; i++) {
    const row = [`n = ${i}`];
    for (let k = 0; k <= n; k++) row.push(k <= i ? String(s[i][k]) : '');
    row.push(String(s[i].reduce((a, b) => a + b, 0)));
    rows.push(row);
  }
  return table({
    title: 'Stirling numbers of the second kind S(n, k) and Bell numbers',
    subtitle: 'S(n, k) = S(n−1, k−1) + k · S(n−1, k): element n opens a new block or joins one of k; S(5, 3) = 7 + 3 · 6 = 25',
    columns: ['', 'k = 0', '1', '2', '3', '4', '5', '6', 'Bell B(n)'],
    columnWidths: [80, 70, 70, 70, 70, 70, 70, 70, 110],
    rows,
    rowFills: { 5: color.greenFill },
  });
}

function burnsideTable() {
  const n = 4;
  const k = 2;
  const gcd = (a, b) => (b === 0 ? a : gcd(b, a % b));
  const rows = [];
  let total = 0;
  for (let r = 0; r < n; r++) {
    const cycles = gcd(r, n);
    const fixed = k ** cycles;
    total += fixed;
    rows.push([`rotate by ${r}`, `${cycles}`, `2^${cycles} = ${fixed}`, String(total)]);
  }
  rows.push(['average', '', `${total} / ${n}`, `${total / n} necklaces`]);
  return table({
    title: "Burnside's lemma: necklaces of 4 beads in 2 colours",
    subtitle: 'orbits = average number of colourings each rotation leaves unchanged; rotating by r splits the beads into gcd(r, n) cycles',
    columns: ['symmetry', 'cycles', 'fixed colourings', 'running total'],
    columnWidths: [180, 120, 220, 200],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function necklaceOrbits() {
  const n = 4;
  const seen = new Set();
  const orbits = [];
  for (let code = 0; code < 16; code++) {
    const bits = Array.from({ length: n }, (_, i) => (code >> i) & 1);
    const rotations = Array.from({ length: n }, (_, r) => bits.map((_, i) => bits[(i + r) % n]).join(''));
    const key = [...rotations].sort()[0];
    if (seen.has(key)) continue;
    seen.add(key);
    orbits.push([...new Set(rotations)].sort());
  }
  const width = 880;
  const height = 330;
  const parts = [
    text(24, 28, 'The 16 colourings of 4 beads fall into 6 rotation orbits', { size: 18, weight: 'bold' }),
    text(24, 52, 'each column is one necklace; its members are the same necklace turned', { size: 13, fill: color.muted }),
  ];
  orbits.forEach((members, column) => {
    const x = 70 + column * 140;
    parts.push(text(x, 82, `orbit ${column + 1} (${members.length})`, { anchor: 'middle', size: 12, fill: color.muted }));
    members.forEach((member, row) => {
      const cy = 120 + row * 56;
      for (let i = 0; i < n; i++) {
        const angle = -Math.PI / 2 + (2 * Math.PI * i) / n;
        const bx = x + 16 * Math.cos(angle);
        const by = cy + 16 * Math.sin(angle);
        const dark = member[i] === '1';
        parts.push(circle(bx, by, 7, { fill: dark ? color.blue : color.background, stroke: color.blue, strokeWidth: 1.5 }));
      }
    });
  });
  return svg(width, height, parts.join('\n'), 'Necklace orbits');
}

function diceMaximumTable() {
  const faces = 6;
  const rows = [];
  let expected = 0;
  for (let m = 1; m <= faces; m++) {
    const atMost = m * m;
    const previous = (m - 1) * (m - 1);
    const exact = atMost - previous;
    expected += (m * exact) / 36;
    rows.push([String(m), `${atMost}/36`, `${atMost}/36 − ${previous}/36 = ${exact}/36`, `${m} · ${exact}/36`, expected.toFixed(4)]);
  }
  rows.push(['E[max]', '', '', '161/36', (161 / 36).toFixed(4)]);
  return table({
    title: 'Expected maximum of two dice via P(max ≤ m) = (m/6)²',
    subtitle: 'counting "max ≤ m" is easy (both dice ≤ m); subtract consecutive values to get P(max = m), then sum m · P(max = m)',
    columns: ['m', 'P(max ≤ m)', 'P(max = m)', 'contribution', 'running E'],
    columnWidths: [80, 140, 260, 160, 140],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function fibonacciPowerTable() {
  const mul = (a, b) => [
    [a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]],
    [a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]],
  ];
  const show = (m) => `[[${m[0][0]}, ${m[0][1]}], [${m[1][0]}, ${m[1][1]}]]`;
  let result = [[1, 0], [0, 1]];
  let power = [[1, 1], [1, 0]];
  const exponent = 10;
  const rows = [];
  for (let bit = 0; 1 << bit <= exponent; bit++) {
    const used = (exponent >> bit) & 1;
    if (used) result = mul(result, power);
    rows.push([`2^${bit} = ${1 << bit}`, used ? '1' : '0', show(power), used ? show(result) : '(unchanged)']);
    power = mul(power, power);
  }
  return table({
    title: 'Matrix power: F(10) from [[1, 1], [1, 0]]^10',
    subtitle: '10 = 1010₂: square M each step, multiply it in where the bit is 1; M^n = [[F(n+1), F(n)], [F(n), F(n−1)]] → F(10) = 55',
    columns: ['bit', 'set?', 'M^(2^bit)', 'result so far'],
    columnWidths: [120, 80, 280, 300],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function gaussTable() {
  const format = (v) => {
    const r = Math.round(v * 100) / 100;
    return Object.is(r, -0) ? '0' : String(r);
  };
  const show = (m) => m.map((row) => `[${row.slice(0, 3).map(format).join(', ')} | ${format(row[3])}]`);
  let m = [[2, 1, -1, 8], [-3, -1, 2, -11], [-2, 1, 2, -3]];
  const rows = [['start', ...show(m)]];
  for (let col = 0; col < 3; col++) {
    let pivot = col;
    for (let r = col + 1; r < 3; r++) if (Math.abs(m[r][col]) > Math.abs(m[pivot][col])) pivot = r;
    [m[pivot], m[col]] = [m[col], m[pivot]];
    m = m.map((row, r) => {
      if (r === col) return row;
      const factor = row[col] / m[col][col];
      return row.map((v, c) => v - factor * m[col][c]);
    });
    rows.push([`pivot col ${col + 1}${pivot !== col ? ` (swap r${col + 1}↔r${pivot + 1})` : ''}`, ...show(m)]);
  }
  rows.push(['divide', ...m.map((row, i) => `x${i + 1} = ${format(row[3])} / ${format(row[i])} = ${format(row[3] / row[i])}`)]);
  return table({
    title: 'Gauss–Jordan elimination with partial pivoting',
    subtitle: 'system 2x+y−z=8, −3x−y+2z=−11, −2x+y+2z=−3; pick the largest |value| in the column as pivot, clear it from every other row',
    columns: ['step', 'row 1', 'row 2', 'row 3'],
    columnWidths: [230, 230, 230, 230],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function xorBasisTable() {
  const values = [12, 10, 6, 7, 3];
  const basis = Array(4).fill(0);
  const bin = (x) => x.toString(2).padStart(4, '0');
  const rows = [];
  for (const v of values) {
    let x = v;
    const trail = [bin(x)];
    let placed = -1;
    for (let bit = 3; bit >= 0; bit--) {
      if (!((x >> bit) & 1)) continue;
      if (basis[bit] === 0) {
        basis[bit] = x;
        placed = bit;
        break;
      }
      x ^= basis[bit];
      trail.push(bin(x));
    }
    rows.push([
      `${v} = ${bin(v)}`,
      trail.join(' → '),
      placed >= 0 ? `new vector at bit ${placed}` : 'reduced to 0000: dependent',
      [3, 2, 1, 0].map((b) => (basis[b] ? bin(basis[b]) : '----')).join(' '),
    ]);
  }
  const fills = {};
  rows.forEach((r, i) => {
    if (r[2].startsWith('reduced')) fills[i] = color.redFill;
  });
  return table({
    title: 'XOR basis: insert 12, 10, 6, 7, 3 (4-bit values)',
    subtitle: 'reduce by the basis vector at each set top bit; a value that becomes 0 was already reachable as an XOR of earlier values',
    columns: ['insert', 'reduction', 'outcome', 'basis (bits 3, 2, 1, 0)'],
    columnWidths: [130, 260, 250, 230],
    rows,
    rowFills: fills,
  });
}

function nttEvaluationTable() {
  const p = 97;
  const w = 22;
  const a = [1, 2, 3, 0];
  const b = [4, 5, 0, 0];
  const pow = (x, e) => {
    let r = 1;
    for (let i = 0; i < e; i++) r = (r * x) % p;
    return r;
  };
  const evaluate = (coefficients, x) => coefficients.reduceRight((acc, c) => (acc * x + c) % p, 0);
  const rows = [];
  for (let j = 0; j < 4; j++) {
    const x = pow(w, j);
    const av = evaluate(a, x);
    const bv = evaluate(b, x);
    rows.push([`ω^${j} = ${x}`, String(av), String(bv), String((av * bv) % p)]);
  }
  rows.push(['inverse transform', '', '', '→ 4, 13, 22, 15']);
  return table({
    title: 'Multiply (1 + 2x + 3x²)(4 + 5x) by evaluation at roots of unity mod 97',
    subtitle: 'ω = 22 has order 4 mod 97 (22² ≡ −1): evaluate both at 1, ω, ω², ω³, multiply pointwise, interpolate back',
    columns: ['point x', 'A(x) mod 97', 'B(x) mod 97', 'A(x) · B(x) mod 97'],
    columnWidths: [200, 160, 160, 230],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function butterfly() {
  const n = 8;
  const stages = 3;
  const width = 860;
  const height = 480;
  const x0 = 150;
  const dx = 190;
  const y0 = 110;
  const dy = 44;
  const reverse = (i) => parseInt(i.toString(2).padStart(stages, '0').split('').reverse().join(''), 2);
  const parts = [
    text(24, 28, 'Iterative FFT / NTT on 8 values: bit-reversed input, then log₂ 8 = 3 butterfly stages', { size: 18, weight: 'bold' }),
    text(24, 52, 'stage s combines pairs 2^(s−1) apart: (u, v) → (u + w·v, u − w·v); total work n log n', { size: 13, fill: color.muted }),
  ];
  const stageColors = [color.blue, color.orange, color.purple];
  for (let s = 0; s < stages; s++) {
    const half = 1 << s;
    for (let i = 0; i < n; i++) {
      const partner = i ^ half;
      const xa = x0 + s * dx;
      const xb = x0 + (s + 1) * dx;
      parts.push(line(xa + 14, y0 + i * dy, xb - 14, y0 + i * dy, { stroke: color.border, strokeWidth: 1.5 }));
      parts.push(line(xa + 14, y0 + i * dy, xb - 14, y0 + partner * dy, { stroke: stageColors[s], strokeWidth: 1.5 }));
    }
    parts.push(text(x0 + s * dx + dx / 2, y0 + n * dy, `stage ${s + 1}: pairs ${half} apart`, { anchor: 'middle', size: 12, fill: stageColors[s] }));
  }
  for (let s = 0; s <= stages; s++) {
    for (let i = 0; i < n; i++) {
      parts.push(circle(x0 + s * dx, y0 + i * dy, 12, { fill: s === stages ? color.greenFill : color.background, stroke: s === stages ? color.green : color.border, strokeWidth: 1.5 }));
    }
  }
  for (let i = 0; i < n; i++) {
    parts.push(text(x0 - 24, y0 + i * dy, `a${reverse(i)}`, { anchor: 'end', size: 13, monospace: true }));
    parts.push(text(x0 + stages * dx + 24, y0 + i * dy, `A(ω^${i})`, { size: 13, monospace: true, fill: color.green }));
  }
  parts.push(text(x0 - 24, y0 - 28, 'bit-reversed input', { anchor: 'end', size: 12, fill: color.muted }));
  parts.push(text(x0 + stages * dx + 24, y0 - 28, 'output', { size: 12, fill: color.muted }));
  return svg(width, height, parts.join('\n'), 'FFT butterfly network');
}

export default {
  [`${base}/12-binomial-coefficients-and-lucas/images/pascal-triangle.svg`]: pascalTriangle(),
  [`${base}/12-binomial-coefficients-and-lucas/images/lucas-14-5-mod-3.svg`]: lucasTable(),
  [`${base}/13-catalan-and-stirling-numbers/images/catalan-mountains.svg`]: dyckPaths(),
  [`${base}/13-catalan-and-stirling-numbers/images/stirling-second-kind.svg`]: stirlingTable(),
  [`${base}/14-burnside-lemma/images/necklace-orbits.svg`]: necklaceOrbits(),
  [`${base}/14-burnside-lemma/images/burnside-rotations.svg`]: burnsideTable(),
  [`${base}/15-probability-and-expected-value/images/expected-maximum-two-dice.svg`]: diceMaximumTable(),
  [`${base}/16-matrix-exponentiation/images/fibonacci-matrix-power.svg`]: fibonacciPowerTable(),
  [`${base}/17-gaussian-elimination-and-xor-basis/images/gauss-jordan.svg`]: gaussTable(),
  [`${base}/17-gaussian-elimination-and-xor-basis/images/xor-basis.svg`]: xorBasisTable(),
  [`${base}/18-fft-and-ntt/images/evaluation-mod-97.svg`]: nttEvaluationTable(),
  [`${base}/18-fft-and-ntt/images/butterfly-8.svg`]: butterfly(),
};
