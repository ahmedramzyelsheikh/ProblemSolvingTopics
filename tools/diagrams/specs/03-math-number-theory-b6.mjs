import { circle, color, line, path, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/03-math';

const powMod = (a, e, m) => {
  let result = 1n % m;
  let b = a % m;
  let x = e;
  while (x > 0n) {
    if (x & 1n) result = (result * b) % m;
    b = (b * b) % m;
    x >>= 1n;
  }
  return result;
};

function millerRabinTable() {
  const n = 561n;
  let d = n - 1n;
  let s = 0;
  while ((d & 1n) === 0n) {
    d >>= 1n;
    s++;
  }
  const rows = [];
  const rowFills = {};
  for (const a of [2n, 5n, 50n]) {
    const sequence = [powMod(a, d, n)];
    for (let r = 1; r < s; r++) sequence.push((sequence[sequence.length - 1] ** 2n) % n);
    const fermat = powMod(a, n - 1n, n) === 1n;
    const passes = sequence[0] === 1n || sequence.includes(n - 1n);
    rows.push([String(a), sequence.join(' → '), fermat ? 'a^560 ≡ 1 (passes)' : 'fails', passes ? 'probably prime' : 'COMPOSITE (witness)']);
    if (!passes) rowFills[rows.length - 1] = color.greenFill;
  }
  return table({
    title: 'Miller–Rabin on 561 = 3 · 11 · 17 (a Carmichael number)',
    subtitle: `561 − 1 = 2^${s} · ${d}: compute a^${d}, then square ${s - 1} times; a prime must show 1 at the start or −1 = 560 somewhere`,
    columns: ['base a', `a^${d}, then squares`, 'Fermat test', 'Miller–Rabin'],
    columnWidths: [80, 260, 190, 200],
    rows,
    rowFills,
  });
}

function pollardTable() {
  const n = 8051n;
  const f = (x) => (x * x + 1n) % n;
  const gcd = (a, b) => (b === 0n ? a : gcd(b, a % b));
  let x = 2n;
  let y = 2n;
  let d = 1n;
  const rows = [];
  let step = 0;
  while (d === 1n) {
    x = f(x);
    y = f(f(y));
    d = gcd(x > y ? x - y : y - x, n);
    step++;
    rows.push([String(step), String(x), String(y), `gcd(|${x} − ${y}|, 8051) = ${d}`, `${x % 97n}`, `${y % 97n}`]);
  }
  return table({
    title: "Pollard's rho on 8051 = 83 · 97 with f(x) = x² + 1",
    subtitle: 'modulo the hidden factor 97 the sequence cycles quickly (birthday paradox); when x ≡ y (mod 97), the gcd reveals it',
    columns: ['step', 'x (slow)', 'y (fast)', 'gcd', 'x mod 97', 'y mod 97'],
    columnWidths: [60, 100, 100, 280, 100, 100],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function bsgsTable() {
  const a = 3n;
  const b = 13n;
  const m = 17n;
  const n = 5n;
  const baby = [];
  let current = b;
  for (let q = 0n; q <= n; q++) {
    baby.push([q, current]);
    current = (current * a) % m;
  }
  const giant = powMod(a, n, m);
  const rows = baby.map(([q, v]) => [`k = ${q}`, `13 · 3^${q} ≡ ${v}`, '', '']);
  let value = 1n;
  let found = null;
  for (let p = 1n; p <= n; p++) {
    value = (value * giant) % m;
    const match = baby.filter(([, v]) => v === value).map(([q]) => q);
    const best = match.length ? match[match.length - 1] : null;
    const row = rows[Number(p)] ?? ['', '', '', ''];
    row[2] = `3^(5·${p}) ≡ ${value}`;
    row[3] = best !== null ? `match q = ${best} → x = 5·${p} − ${best} = ${5n * p - best}` : '';
    rows[Number(p)] = row;
    if (best !== null && found === null) {
      found = 5n * p - best;
      break;
    }
  }
  const rowFills = {};
  rows.forEach((r, k) => {
    if (r[3]) rowFills[k] = color.greenFill;
  });
  return table({
    title: 'Baby-step giant-step: solve 3^x ≡ 13 (mod 17)',
    subtitle: 'write x = n·p − q with n = ⌈√17⌉ = 5: store the baby steps 13·3^q, then walk the giant steps 3^(5p) until one matches',
    columns: ['k', 'baby step q = k', 'giant step p = k', 'result'],
    columnWidths: [90, 150, 210, 290],
    rows,
    rowFills,
  });
}

function primitiveRootCycles() {
  const m = 7;
  const width = 820;
  const height = 360;
  const parts = [
    text(24, 28, 'Powers modulo 7: 3 is a primitive root, 2 is not', { size: 18, weight: 'bold' }),
    text(24, 52, 'a primitive root g visits every residue coprime to m before returning to 1: its order is φ(m)', { size: 13, fill: color.muted }),
  ];
  const draw = (g, cx, label, stroke) => {
    const cy = 200;
    const radius = 100;
    const pos = (k) => {
      const angle = -Math.PI / 2 + (2 * Math.PI * (k - 1)) / (m - 1);
      return [cx + radius * Math.cos(angle), cy + radius * Math.sin(angle)];
    };
    let value = 1;
    const visited = new Set([1]);
    for (let step = 1; step <= m - 1; step++) {
      const next = (value * g) % m;
      const [x1, y1] = pos(value);
      const [x2, y2] = pos(next);
      const dx = x2 - x1;
      const dy = y2 - y1;
      const length = Math.hypot(dx, dy) || 1;
      parts.push(line(x1 + (dx / length) * 20, y1 + (dy / length) * 20, x2 - (dx / length) * 22, y2 - (dy / length) * 22, { stroke, strokeWidth: 2, arrow: stroke === color.green ? 'arrow' : 'arrow-red' }));
      value = next;
      if (value === 1) break;
      visited.add(value);
    }
    for (let k = 1; k < m; k++) {
      const [x, y] = pos(k);
      const hit = visited.has(k);
      parts.push(circle(x, y, 18, { fill: hit ? (stroke === color.green ? color.greenFill : color.redFill) : color.background, stroke: hit ? stroke : color.border, strokeWidth: 2 }));
      parts.push(text(x, y + 1, String(k), { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
    }
    parts.push(text(cx, 336, label, { anchor: 'middle', size: 13, monospace: true, fill: stroke }));
  };
  draw(3, 210, '3: 1 → 3 → 2 → 6 → 4 → 5 → 1 (order 6)', color.green);
  draw(2, 610, '2: 1 → 2 → 4 → 1 (order 3)', color.red);
  return svg(width, height, parts.join('\n'), 'Primitive root modulo 7');
}

function venn() {
  const n = 30;
  const width = 820;
  const height = 400;
  const parts = [
    text(24, 28, 'Inclusion–exclusion: numbers ≤ 30 divisible by 2, 3 or 5', { size: 18, weight: 'bold' }),
    text(24, 52, 'add the single sets, subtract the pairwise overlaps, add back the triple overlap', { size: 13, fill: color.muted }),
  ];
  const circles = [[200, 180, 'divisible by 2', color.blue], [300, 180, 'divisible by 3', color.orange], [250, 265, 'divisible by 5', color.purple]];
  for (const [cx, cy, , stroke] of circles) parts.push(`<circle cx="${cx}" cy="${cy}" r="95" fill="${stroke}" fill-opacity="0.08" stroke="${stroke}" stroke-width="2"/>`);
  const region = (x, by2, by3, by5) => (x % 2 === 0) === by2 && (x % 3 === 0) === by3 && (x % 5 === 0) === by5;
  const count = (a, b, c) => Array.from({ length: n }, (_, i) => i + 1).filter((x) => region(x, a, b, c)).length;
  const labels = [
    [155, 150, count(true, false, false)],
    [345, 150, count(false, true, false)],
    [250, 320, count(false, false, true)],
    [250, 140, count(true, true, false)],
    [195, 245, count(true, false, true)],
    [305, 245, count(false, true, true)],
    [250, 205, count(true, true, true)],
  ];
  for (const [x, y, c] of labels) parts.push(text(x, y, String(c), { anchor: 'middle', size: 16, weight: 'bold', monospace: true }));
  circles.forEach(([cx, cy, label, stroke], k) => parts.push(text([95, 405, 250][k], [80, 80, 380][k], label, { anchor: 'middle', size: 12, fill: stroke })));
  const tx = 470;
  const lines = [
    ['|A₂| + |A₃| + |A₅|', '15 + 10 + 6 = 31'],
    ['− |A₂∩A₃| − |A₂∩A₅| − |A₃∩A₅|', '− 5 − 3 − 2 = −10'],
    ['+ |A₂∩A₃∩A₅|', '+ 1'],
    ['= numbers divisible by 2, 3 or 5', '22'],
    ['coprime to 30: 30 − 22', '8 = φ(30)'],
  ];
  lines.forEach(([l, r], k) => {
    parts.push(text(tx, 120 + k * 46, l, { size: 13, monospace: true, weight: k >= 3 ? 'bold' : 'normal', fill: k >= 3 ? color.green : color.text }));
    parts.push(text(tx, 140 + k * 46, r, { size: 13, monospace: true, fill: color.muted }));
  });
  return svg(width, height, parts.join('\n'), 'Inclusion–exclusion Venn diagram');
}

function mobiusGrid() {
  const n = 40;
  const mu = Array(n + 1).fill(1);
  const isComposite = Array(n + 1).fill(false);
  mu[0] = 0;
  for (let p = 2; p <= n; p++) {
    if (isComposite[p]) continue;
    for (let k = p; k <= n; k += p) {
      if (k > p) isComposite[k] = true;
      mu[k] = -mu[k];
    }
    for (let k = p * p; k <= n; k += p * p) mu[k] = 0;
  }
  const width = 760;
  const height = 330;
  const cell = 66;
  const x0 = 30;
  const y0 = 80;
  const parts = [
    text(24, 28, 'The Möbius function μ(n) for n ≤ 40', { size: 18, weight: 'bold' }),
    text(24, 52, 'μ = 0 if a square divides n, otherwise (−1)^(number of prime factors)', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v <= n; v++) {
    const r = Math.floor((v - 1) / 10);
    const c = (v - 1) % 10;
    const value = mu[v];
    const fill = value === 1 ? color.greenFill : value === -1 ? color.redFill : color.grayFill;
    parts.push(rect(x0 + c * cell, y0 + r * 52, cell, 52, { fill, radius: 0 }));
    parts.push(text(x0 + c * cell + cell / 2, y0 + r * 52 + 18, String(v), { anchor: 'middle', size: 12, fill: color.muted, monospace: true }));
    parts.push(text(x0 + c * cell + cell / 2, y0 + r * 52 + 36, value > 0 ? '+1' : value < 0 ? '−1' : '0', { anchor: 'middle', size: 15, weight: 'bold', monospace: true }));
  }
  return svg(width, height, parts.join('\n'), 'Möbius function');
}

function coprimePairsTable() {
  const values = [5, 4, 20, 1, 16, 17, 5, 15];
  const largest = Math.max(...values);
  const mu = (d) => {
    let x = d;
    let sign = 1;
    for (let p = 2; p * p <= x; p++) {
      if (x % p) continue;
      x /= p;
      if (x % p === 0) return 0;
      sign = -sign;
    }
    return x > 1 ? -sign : sign;
  };
  const rows = [];
  let total = 0;
  for (let d = 1; d <= largest; d++) {
    const m = mu(d);
    if (m === 0) continue;
    const c = values.filter((v) => v % d === 0).length;
    if (c < 2) continue;
    const pairs = (c * (c - 1)) / 2;
    total += m * pairs;
    rows.push([String(d), m > 0 ? '+1' : '−1', String(c), `${m > 0 ? '+' : '−'} C(${c}, 2) = ${m > 0 ? '+' : '−'}${pairs}`, String(total)]);
  }
  return table({
    title: `Coprime pairs in [${values.join(', ')}]`,
    subtitle: 'gcd-1 pairs = Σ μ(d) · C(c_d, 2); c_d = values divisible by d (rows with c_d ≥ 2)',
    columns: ['d', 'μ(d)', 'c_d', 'term', 'running total'],
    columnWidths: [60, 80, 80, 260, 160],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

export default {
  [`${base}/07-miller-rabin-and-pollard-rho/images/miller-rabin-561.svg`]: millerRabinTable(),
  [`${base}/07-miller-rabin-and-pollard-rho/images/pollard-rho-8051.svg`]: pollardTable(),
  [`${base}/08-discrete-logarithm/images/baby-step-giant-step.svg`]: bsgsTable(),
  [`${base}/09-primitive-roots/images/powers-mod-7.svg`]: primitiveRootCycles(),
  [`${base}/10-inclusion-exclusion/images/venn-2-3-5.svg`]: venn(),
  [`${base}/11-mobius-function/images/mobius-grid.svg`]: mobiusGrid(),
  [`${base}/11-mobius-function/images/coprime-pairs.svg`]: coprimePairsTable(),
};
