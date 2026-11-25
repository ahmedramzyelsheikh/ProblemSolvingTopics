import { color, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/03-math';

function extendedEuclidTable() {
  const f = (v) => (v < 0 ? `(${v})` : String(v));
  const rows = [];
  let [oldR, r] = [240, 46];
  let [oldX, x] = [1, 0];
  let [oldY, y] = [0, 1];
  rows.push(['—', String(oldR), String(oldX), String(oldY), `240·${f(oldX)} + 46·${f(oldY)} = ${oldR}`]);
  rows.push(['—', String(r), String(x), String(y), `240·${f(x)} + 46·${f(y)} = ${r}`]);
  while (r !== 0) {
    const q = Math.trunc(oldR / r);
    [oldR, r] = [r, oldR - q * r];
    [oldX, x] = [x, oldX - q * x];
    [oldY, y] = [y, oldY - q * y];
    rows.push([String(q), String(r), String(x), String(y), r === 0 ? 'stop: previous row holds the answer' : `240·${f(x)} + 46·${f(y)} = ${r}`]);
  }
  const rowFills = { [rows.length - 2]: color.greenFill };
  return table({
    title: 'Extended Euclid on (240, 46)',
    subtitle: 'every row keeps the invariant 240·x + 46·y = r; each new row = row two above − q · row above',
    columns: ['q', 'r', 'x', 'y', 'invariant'],
    columnWidths: [60, 70, 70, 70, 330],
    rows,
    rowFills,
  });
}

function euclidSquares() {
  const width = 760;
  const height = 420;
  const unit = 30;
  const x0 = 40;
  const y0 = 80;
  const parts = [
    text(24, 28, 'Euclid as tiling: gcd(21, 8) is the side of the last square', { size: 18, weight: 'bold' }),
    text(24, 52, 'cut the largest squares out of the rectangle; the remainder rectangle has sides (b, a mod b)', { size: 13, fill: color.muted }),
  ];
  let [a, b] = [21, 8];
  let [ox, oy] = [x0, y0];
  let horizontal = true;
  const fills = [color.blueFill, color.yellowFill, color.purpleFill, color.greenFill, color.redFill, color.grayFill];
  let k = 0;
  const steps = [];
  while (b > 0) {
    const q = Math.floor(a / b);
    steps.push(`${a} = ${q}·${b} + ${a % b}`);
    for (let i = 0; i < q; i++) {
      const sx = horizontal ? ox + i * b * unit : ox;
      const sy = horizontal ? oy : oy + i * b * unit;
      parts.push(rect(sx, sy, b * unit, b * unit, { fill: fills[k % fills.length], stroke: color.text, radius: 0 }));
      if (b * unit >= 24) parts.push(text(sx + (b * unit) / 2, sy + (b * unit) / 2, String(b), { anchor: 'middle', size: 12, monospace: true }));
    }
    if (horizontal) ox += q * b * unit;
    else oy += q * b * unit;
    [a, b] = [b, a % b];
    horizontal = !horizontal;
    k++;
  }
  const listX = 40;
  steps.forEach((s, i) => parts.push(text(listX + i * 120, y0 + 8 * unit + 30, s, { size: 13, monospace: true })));
  parts.push(text(listX, y0 + 8 * unit + 58, `gcd = ${a}`, { size: 14, weight: 'bold', fill: color.green }));
  return svg(width, height, parts.join('\n'), 'Euclid as tiling');
}

function sieveGrid() {
  const n = 100;
  const spf = Array(n + 1).fill(0);
  for (let i = 2; i <= n; i++) {
    if (spf[i]) continue;
    for (let j = i; j <= n; j += i) if (!spf[j]) spf[j] = i;
  }
  const palette = { 2: color.blueFill, 3: color.yellowFill, 5: color.purpleFill, 7: color.redFill };
  const width = 760;
  const height = 520;
  const cell = 44;
  const x0 = 30;
  const y0 = 70;
  const parts = [
    text(24, 28, 'Sieve of Eratosthenes up to 100', { size: 18, weight: 'bold' }),
    text(24, 52, 'each composite is coloured by the prime that crosses it out first; only primes p ≤ √100 = 10 are needed', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v <= n; v++) {
    const r = Math.floor((v - 1) / 10);
    const c = (v - 1) % 10;
    const prime = v > 1 && spf[v] === v;
    const fill = v === 1 ? color.grayFill : prime ? color.greenFill : palette[spf[v]];
    parts.push(rect(x0 + c * cell, y0 + r * cell, cell, cell, { fill, stroke: prime ? color.green : color.border, strokeWidth: prime ? 2 : 1, radius: 0 }));
    parts.push(text(x0 + c * cell + cell / 2, y0 + r * cell + cell / 2 + 1, String(v), { anchor: 'middle', size: 13, monospace: true, weight: prime ? 'bold' : 'normal' }));
  }
  const lx = x0 + 10 * cell + 30;
  const legendItems = [
    [color.greenFill, 'prime (25 of them)'],
    [color.blueFill, 'crossed out by 2'],
    [color.yellowFill, 'crossed out by 3'],
    [color.purpleFill, 'crossed out by 5'],
    [color.redFill, 'crossed out by 7'],
  ];
  legendItems.forEach(([fill, label], k) => {
    parts.push(rect(lx, y0 + 10 + k * 30, 18, 18, { fill, radius: 3 }));
    parts.push(text(lx + 28, y0 + 19 + k * 30, label, { size: 13 }));
  });
  parts.push(text(lx, y0 + 190, 'start crossing at p²:', { size: 13, monospace: true }));
  parts.push(text(lx, y0 + 210, 'smaller multiples were', { size: 13, monospace: true }));
  parts.push(text(lx, y0 + 230, 'already crossed', { size: 13, monospace: true }));
  parts.push(text(lx, y0 + 270, 'O(n log log n)', { size: 14, monospace: true, weight: 'bold', fill: color.purple }));
  return svg(width, height, parts.join('\n'), 'Sieve of Eratosthenes');
}

function linearSieveTable() {
  const n = 30;
  const spf = Array(n + 1).fill(0);
  const primes = [];
  const rows = [];
  for (let i = 2; i <= 15; i++) {
    if (!spf[i]) {
      spf[i] = i;
      primes.push(i);
    }
    const marked = [];
    for (const p of primes) {
      if (p > spf[i] || p * i > n) break;
      spf[p * i] = p;
      marked.push(`${p * i} (spf ${p})`);
    }
    rows.push([String(i), String(spf[i]), spf[i] === i ? 'prime' : '', marked.join(', ') || '—']);
  }
  return table({
    title: 'Linear sieve up to 30: every composite is marked exactly once',
    subtitle: 'for each i, mark p · i only for primes p ≤ spf(i); then p is the smallest prime factor of p · i',
    columns: ['i', 'spf(i)', '', 'marks p · i'],
    columnWidths: [50, 80, 80, 420],
    rows,
  });
}

function trialDivisionTable() {
  let n = 360;
  const rows = [];
  for (let d = 2; d * d <= n; d++) {
    if (n % d !== 0) {
      rows.push([String(d), String(n), `${d} ∤ ${n}`, '']);
      continue;
    }
    let e = 0;
    const before = n;
    while (n % d === 0) {
      n /= d;
      e++;
    }
    rows.push([String(d), String(before), `divide ${e} time${e > 1 ? 's' : ''}`, `${d}^${e}`]);
  }
  if (n > 1) rows.push(['—', String(n), 'leftover > 1 is prime', `${n}^1`]);
  const rowFills = {};
  rows.forEach((r, k) => {
    if (r[3]) rowFills[k] = color.greenFill;
  });
  return table({
    title: 'Trial division of 360: stop when d² > remaining n',
    subtitle: 'a composite remaining n would have a factor ≤ √n, so whatever remains above 1 is prime',
    columns: ['d', 'n', 'action', 'factor'],
    columnWidths: [60, 80, 240, 110],
    rows,
    rowFills,
  });
}

function divisorLattice() {
  const width = 760;
  const height = 360;
  const cell = 80;
  const x0 = 140;
  const y0 = 90;
  const parts = [
    text(24, 28, 'Divisors of 36 = 2² · 3²: choose an exponent for each prime', { size: 18, weight: 'bold' }),
    text(24, 52, 'd(n) = (2 + 1)(2 + 1) = 9 divisors; σ(n) = (1 + 2 + 4)(1 + 3 + 9) = 91', { size: 13, fill: color.muted }),
  ];
  for (let i = 0; i <= 2; i++) {
    parts.push(text(x0 + i * cell + cell / 2, y0 - 12, `2^${i}`, { anchor: 'middle', size: 13, monospace: true, fill: color.blue }));
    parts.push(text(x0 - 30, y0 + i * cell + cell / 2, `3^${i}`, { anchor: 'middle', size: 13, monospace: true, fill: color.orange }));
    for (let j = 0; j <= 2; j++) {
      const value = 2 ** j * 3 ** i;
      parts.push(rect(x0 + j * cell, y0 + i * cell, cell - 8, cell - 8, { fill: value === 36 ? color.greenFill : color.blueFill, radius: 8 }));
      parts.push(text(x0 + j * cell + (cell - 8) / 2, y0 + i * cell + (cell - 8) / 2, String(value), { anchor: 'middle', size: 16, monospace: true, weight: 'bold' }));
    }
  }
  const tx = x0 + 3 * cell + 40;
  const notes = ['every divisor is 2^a · 3^b', 'with 0 ≤ a ≤ 2 and 0 ≤ b ≤ 2', '', 'count: multiply (eᵢ + 1)', 'sum: multiply (1 + p + … + p^eᵢ)', '', 'n ≤ 10⁹ has at most 1344 divisors'];
  notes.forEach((n, k) => parts.push(text(tx, y0 + 20 + k * 26, n, { size: 13, monospace: true })));
  return svg(width, height, parts.join('\n'), 'Divisor lattice of 36');
}

function binpowTable() {
  const m = 1000;
  let base = 3;
  let exponent = 13;
  let result = 1;
  const rows = [];
  while (exponent > 0) {
    const bit = exponent & 1;
    const before = result;
    if (bit) result = (result * base) % m;
    rows.push([exponent.toString(2), String(bit), String(base), bit ? `${before} · ${base} = ${result}` : `${result} (skip)`]);
    base = (base * base) % m;
    exponent >>= 1;
  }
  const rowFills = {};
  rows.forEach((r, k) => {
    if (r[1] === '1') rowFills[k] = color.greenFill;
  });
  return table({
    title: 'Binary exponentiation: 3¹³ mod 1000 (13 = 1101₂)',
    subtitle: 'square the base every step, multiply it into the result when the current bit is 1: O(log e) multiplications',
    columns: ['remaining e (binary)', 'bit', 'base = 3^(2^k)', 'result'],
    columnWidths: [190, 60, 160, 230],
    rows,
    rowFills,
  });
}

function inverseGrid() {
  const p = 7;
  const width = 640;
  const height = 420;
  const cell = 44;
  const x0 = 80;
  const y0 = 100;
  const parts = [
    text(24, 28, 'Multiplication table modulo 7', { size: 18, weight: 'bold' }),
    text(24, 52, 'every non-zero row contains exactly one 1: that column is the inverse (prime modulus)', { size: 13, fill: color.muted }),
  ];
  for (let a = 0; a < p; a++) {
    parts.push(text(x0 + a * cell + cell / 2, y0 - 14, String(a), { anchor: 'middle', size: 13, monospace: true, weight: 'bold' }));
    parts.push(text(x0 - 20, y0 + a * cell + cell / 2, String(a), { anchor: 'middle', size: 13, monospace: true, weight: 'bold' }));
    for (let b = 0; b < p; b++) {
      const v = (a * b) % p;
      parts.push(rect(x0 + b * cell, y0 + a * cell, cell, cell, { fill: v === 1 ? color.greenFill : color.background, stroke: v === 1 ? color.green : color.border, strokeWidth: v === 1 ? 2 : 1, radius: 0 }));
      parts.push(text(x0 + b * cell + cell / 2, y0 + a * cell + cell / 2 + 1, String(v), { anchor: 'middle', size: 13, monospace: true }));
    }
  }
  const tx = x0 + p * cell + 30;
  const notes = ['3⁻¹ = 5  (3·5 = 15 = 2·7 + 1)', '', 'Fermat: a⁻¹ = a^(p−2)', '  3^5 = 243 = 34·7 + 5', '', 'extended Euclid works', 'for any modulus coprime to a'];
  notes.forEach((n, k) => parts.push(text(tx, y0 + 16 + k * 24, n, { size: 12, monospace: true })));
  return svg(width, height, parts.join('\n'), 'Modular inverses mod 7');
}

function totientGrid() {
  const n = 36;
  const gcd = (a, b) => (b === 0 ? a : gcd(b, a % b));
  const width = 700;
  const height = 300;
  const cell = 52;
  const x0 = 30;
  const y0 = 80;
  const parts = [
    text(24, 28, 'φ(36) = 12: the numbers 1 … 36 coprime to 36', { size: 18, weight: 'bold' }),
    text(24, 52, 'φ(n) = n · Π (1 − 1/p) = 36 · (1 − 1/2) · (1 − 1/3) = 12', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v <= n; v++) {
    const r = Math.floor((v - 1) / 12);
    const c = (v - 1) % 12;
    const coprime = gcd(v, n) === 1;
    const fill = coprime ? color.greenFill : v % 2 === 0 ? color.blueFill : color.yellowFill;
    parts.push(rect(x0 + c * cell, y0 + r * cell, cell, cell, { fill, stroke: coprime ? color.green : color.border, strokeWidth: coprime ? 2 : 1, radius: 0 }));
    parts.push(text(x0 + c * cell + cell / 2, y0 + r * cell + cell / 2 + 1, String(v), { anchor: 'middle', size: 14, monospace: true, weight: coprime ? 'bold' : 'normal' }));
  }
  const legend = [[color.greenFill, 'coprime to 36'], [color.blueFill, 'shares the factor 2'], [color.yellowFill, 'shares the factor 3 only']];
  legend.forEach(([fill, label], k) => {
    parts.push(rect(x0 + k * 220, y0 + 3 * cell + 24, 18, 18, { fill, radius: 3 }));
    parts.push(text(x0 + k * 220 + 26, y0 + 3 * cell + 33, label, { size: 13 }));
  });
  return svg(width, height, parts.join('\n'), 'Euler totient of 36');
}

function crtNumberLine() {
  const system = [[2, 3], [3, 5], [2, 7]];
  const width = 860;
  const height = 300;
  const x0 = 120;
  const unit = 6.6;
  const parts = [
    text(24, 28, 'CRT: x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7)', { size: 18, weight: 'bold' }),
    text(24, 52, 'each congruence is a periodic set of points; they line up exactly once every 3 · 5 · 7 = 105', { size: 13, fill: color.muted }),
  ];
  const colors = [color.blue, color.orange, color.purple];
  system.forEach(([r, m], k) => {
    const y = 90 + k * 46;
    parts.push(text(24, y, `≡ ${r} (mod ${m})`, { size: 13, monospace: true, fill: colors[k] }));
    parts.push(line(x0, y, x0 + 105 * unit, y, { stroke: color.border }));
    for (let x = r; x < 105; x += m) {
      parts.push(`<circle cx="${(x0 + x * unit).toFixed(1)}" cy="${y}" r="3.5" fill="${colors[k]}"/>`);
    }
  });
  const ans = 23;
  parts.push(line(x0 + ans * unit, 70, x0 + ans * unit, 220, { stroke: color.green, strokeWidth: 2.5, dash: '5 4' }));
  parts.push(text(x0 + ans * unit, 238, 'x = 23', { anchor: 'middle', size: 14, weight: 'bold', fill: color.green }));
  parts.push(line(x0, 200, x0 + 105 * unit, 200, { stroke: color.text, arrow: 'arrow' }));
  for (let x = 0; x <= 105; x += 15) parts.push(text(x0 + x * unit, 214, String(x), { anchor: 'middle', size: 11, fill: color.muted, monospace: true }));
  parts.push(text(24, 272, 'merge pairwise: x ≡ 2 (3) and x ≡ 3 (5) → x ≡ 8 (15); with x ≡ 2 (7) → x ≡ 23 (105)', { size: 13, monospace: true }));
  return svg(width, height, parts.join('\n'), 'Chinese remainder theorem');
}

function crtMergeTable() {
  return table({
    title: 'Merging two congruences with extended Euclid',
    subtitle: 'x = r + m·k must also satisfy x ≡ b (mod n): solve m·k ≡ b − r (mod n); solvable iff g = gcd(m, n) divides b − r',
    columns: ['current x ≡ r (mod m)', 'new congruence', 'g', 'k', 'merged'],
    columnWidths: [200, 170, 50, 60, 190],
    rows: [
      ['x ≡ 0 (mod 1)', 'x ≡ 2 (mod 3)', '1', '2', 'x ≡ 2 (mod 3)'],
      ['x ≡ 2 (mod 3)', 'x ≡ 3 (mod 5)', '1', '2', 'x ≡ 8 (mod 15)'],
      ['x ≡ 8 (mod 15)', 'x ≡ 2 (mod 7)', '1', '1', 'x ≡ 23 (mod 105)'],
      ['x ≡ 3 (mod 4)', 'x ≡ 5 (mod 6)', '2', '2', 'x ≡ 11 (mod 12)'],
      ['x ≡ 1 (mod 4)', 'x ≡ 2 (mod 6)', '2', '—', 'no solution: 2 ∤ 1'],
    ],
    rowFills: { 2: color.greenFill, 4: color.redFill },
  });
}

export default {
  [`${base}/01-gcd-and-extended-euclid/images/extended-euclid.svg`]: extendedEuclidTable(),
  [`${base}/01-gcd-and-extended-euclid/images/euclid-squares.svg`]: euclidSquares(),
  [`${base}/02-primes-and-sieves/images/sieve-grid.svg`]: sieveGrid(),
  [`${base}/02-primes-and-sieves/images/linear-sieve.svg`]: linearSieveTable(),
  [`${base}/03-factorization-and-divisors/images/trial-division.svg`]: trialDivisionTable(),
  [`${base}/03-factorization-and-divisors/images/divisor-lattice.svg`]: divisorLattice(),
  [`${base}/04-binary-exponentiation-and-modular-inverse/images/binary-exponentiation.svg`]: binpowTable(),
  [`${base}/04-binary-exponentiation-and-modular-inverse/images/inverses-mod-7.svg`]: inverseGrid(),
  [`${base}/05-euler-totient/images/totient-36.svg`]: totientGrid(),
  [`${base}/06-chinese-remainder-theorem/images/crt-number-line.svg`]: crtNumberLine(),
  [`${base}/06-chinese-remainder-theorem/images/crt-merge.svg`]: crtMergeTable(),
};
