import { arrayTrace, color, table } from '../lib.mjs';

const base = 'topics/10-strings';

function prefixHashTable() {
  const s = 'abcab';
  const B = 31;
  const M = 101;
  const value = (c) => c.charCodeAt(0) - 96;
  const prefix = [0];
  const power = [1];
  const rows = [['0', '—', '—', '0', '1']];
  for (let i = 0; i < s.length; i++) {
    prefix.push((prefix[i] * B + value(s[i])) % M);
    power.push((power[i] * B) % M);
    rows.push([String(i + 1), s[i], String(value(s[i])), `${prefix[i]}·31 + ${value(s[i])} ≡ ${prefix[i + 1]}`, String(power[i + 1])]);
  }
  const get = (l, r) => (((prefix[r] - prefix[l] * power[r - l]) % M) + M) % M;
  rows.push(['h[0, 2)', 'ab', '', `P[2] − P[0]·B² ≡ ${get(0, 2)}`, '']);
  rows.push(['h[3, 5)', 'ab', '', `P[5] − P[3]·B² = ${prefix[5]} − ${prefix[3]}·${power[2]} ≡ ${get(3, 5)}`, '']);
  return table({
    title: 'Prefix hashes of "abcab" with B = 31, M = 101 (a = 1, b = 2, c = 3)',
    subtitle: 'P[i + 1] = P[i]·B + s_i;  h(s[l, r)) = P[r] − P[l]·B^(r − l): equal substrings give equal hashes',
    columns: ['i', 'char', 'value', 'P[i] (mod 101)', 'B^i mod 101'],
    columnWidths: [80, 70, 70, 330, 120],
    rows,
    rowFills: { [rows.length - 2]: color.greenFill, [rows.length - 1]: color.greenFill },
  });
}

function prefixFunctionTrace() {
  const s = 'aabaaab';
  const pi = Array(s.length).fill(0);
  const steps = [{ caption: 'i = 0', values: ['0', '', '', '', '', '', ''], fills: { 0: color.greenFill }, note: 'π[0] = 0 by definition' }];
  for (let i = 1; i < s.length; i++) {
    let k = pi[i - 1];
    const tried = [k];
    while (k > 0 && s[i] !== s[k]) {
      k = pi[k - 1];
      tried.push(k);
    }
    const matched = s[i] === s[k];
    const compared = `s[${i}] ${matched ? '=' : '≠'} s[${k}]`;
    if (matched) k++;
    pi[i] = k;
    const fills = { [i]: color.yellowFill };
    for (let j = 0; j < k; j++) fills[j] = color.blueFill;
    if (k > 0) fills[i] = color.greenFill;
    const chain = tried.length > 1 ? `k: ${tried.join(' → ')}` : `k = ${tried[0]}`;
    steps.push({
      caption: `i = ${i}`,
      values: pi.map((v, j) => (j <= i ? String(v) : '')),
      fills,
      note: [`${chain}; ${compared}`, `π[${i}] = ${k}`],
    });
  }
  return arrayTrace({
    title: 'Prefix function of "aabaaab"',
    subtitle: 'k starts at π[i − 1]; on a mismatch fall back to π[k − 1]; on a match k + 1',
    values: s.split(''),
    indexLabels: s.split('').map((c, i) => `${i}:${c}`),
    steps,
    captionWidth: 70,
    noteWidth: 300,
    legendItems: [
      { fill: color.blueFill, label: 'the border found' },
      { fill: color.greenFill, label: 'π[i] > 0' },
      { fill: color.yellowFill, label: 'π[i] = 0' },
    ],
  });
}

function zFunctionTrace() {
  const s = 'abaababaab';
  const n = s.length;
  const z = Array(n).fill(0);
  z[0] = n;
  let left = 0;
  let right = 0;
  const steps = [{ caption: 'i = 0', values: [String(n), ...Array(n - 1).fill('')], fills: { 0: color.grayFill }, note: 'z[0] = n by convention' }];
  for (let i = 1; i < n; i++) {
    let start = 0;
    let how;
    if (i < right) {
      start = Math.min(right - i, z[i - left]);
      how = `in box [${left}, ${right}): min(${right - i}, z[${i - left}] = ${z[i - left]}) = ${start}`;
    } else {
      how = 'outside the box: start at 0';
    }
    z[i] = start;
    while (i + z[i] < n && s[z[i]] === s[i + z[i]]) z[i]++;
    const extended = z[i] - start;
    if (i + z[i] > right) {
      left = i;
      right = i + z[i];
    }
    const fills = {};
    for (let j = left; j < right; j++) fills[j] = color.blueFill;
    fills[i] = color.yellowFill;
    steps.push({
      caption: `i = ${i}`,
      values: z.map((v, j) => (j <= i ? String(v) : '')),
      fills,
      note: [how, `extend ${extended} → z[${i}] = ${z[i]}, box [${left}, ${right})`],
    });
  }
  return arrayTrace({
    title: 'Z-function of "abaababaab"',
    subtitle: 'inside the Z-box [left, right) the string repeats its prefix, so z[i] starts from z[i − left]',
    values: s.split(''),
    indexLabels: s.split('').map((c, i) => `${i}:${c}`),
    steps,
    captionWidth: 70,
    noteWidth: 420,
    cellWidth: 40,
    legendItems: [
      { fill: color.blueFill, label: 'Z-box after step i' },
      { fill: color.yellowFill, label: 'position i' },
    ],
  });
}

function manacherTrace() {
  const s = 'abacabacabb';
  const n = s.length;
  const odd = Array(n).fill(0);
  const steps = [];
  for (let i = 0, left = 0, right = -1; i < n; i++) {
    let k;
    let how;
    if (i > right) {
      k = 1;
      how = 'outside the box: start at 1';
    } else {
      const mirror = left + right - i;
      k = Math.min(odd[mirror], right - i + 1);
      how = `mirror ${mirror}: min(odd[${mirror}] = ${odd[mirror]}, ${right - i + 1}) = ${k}`;
    }
    const start = k;
    while (i - k >= 0 && i + k < n && s[i - k] === s[i + k]) k++;
    odd[i] = k;
    if (i + k - 1 > right) {
      left = i - k + 1;
      right = i + k - 1;
    }
    const fills = {};
    for (let j = i - k + 1; j <= i + k - 1; j++) fills[j] = color.greenFill;
    fills[i] = color.yellowFill;
    steps.push({
      caption: `i = ${i}`,
      values: odd.map((v, j) => (j <= i ? String(v) : '')),
      fills,
      strokes: { [left]: color.blue, [right]: color.blue },
      note: [how, `extend ${k - start} → odd[${i}] = ${k}, box [${left}, ${right}]`],
    });
  }
  return arrayTrace({
    title: 'Manacher (odd palindromes) on "abacabacabb"',
    subtitle: 'the palindrome box [l, r] mirrors i to l + r − i: odd[i] starts from the mirror, capped by the box',
    values: s.split(''),
    indexLabels: s.split('').map((c, i) => `${i}:${c}`),
    steps,
    captionWidth: 70,
    noteWidth: 430,
    cellWidth: 40,
    legendItems: [
      { fill: color.greenFill, label: 'longest odd palindrome at i' },
      { fill: color.background, stroke: color.blue, label: 'box ends l, r' },
    ],
  });
}

export default {
  [`${base}/01-string-hashing/images/prefix-hashes.svg`]: prefixHashTable(),
  [`${base}/02-prefix-function/images/prefix-function.svg`]: prefixFunctionTrace(),
  [`${base}/03-z-function/images/z-function.svg`]: zFunctionTrace(),
  [`${base}/04-manacher/images/manacher.svg`]: manacherTrace(),
};
