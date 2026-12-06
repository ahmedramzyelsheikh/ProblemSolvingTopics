import { arrayTrace, circle, color, line, path, svg, table, text } from '../lib.mjs';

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

function ahoCorasickPicture() {
  const patterns = ['he', 'she', 'his', 'hers'];
  const children = [new Map()];
  const label = [''];
  const word = [null];
  for (const p of patterns) {
    let v = 0;
    for (const c of p) {
      if (!children[v].has(c)) {
        children.push(new Map());
        label.push(label[v] + c);
        word.push(null);
        children[v].set(c, children.length - 1);
      }
      v = children[v].get(c);
    }
    word[v] = p;
  }
  const n = children.length;
  const link = Array(n).fill(0);
  const order = [0];
  for (let head = 0; head < order.length; head++) {
    const v = order[head];
    for (const [c, u] of [...children[v]].sort()) {
      if (v !== 0) {
        let f = link[v];
        while (f !== 0 && !children[f].has(c)) f = link[f];
        link[u] = children[f].has(c) && children[f].get(c) !== u ? children[f].get(c) : 0;
      }
      order.push(u);
    }
  }
  const depth = label.map((l) => l.length);
  const x = Array(n).fill(0);
  let leaf = 0;
  const place = (v) => {
    const kids = [...children[v]].sort().map(([, u]) => u);
    if (!kids.length) {
      x[v] = leaf++;
      return;
    }
    kids.forEach(place);
    x[v] = (x[kids[0]] + x[kids[kids.length - 1]]) / 2;
  };
  place(0);
  const px = (v) => 160 + x[v] * 220;
  const py = (v) => 100 + depth[v] * 80;
  const parts = [
    text(24, 28, 'Aho–Corasick automaton of he, she, his, hers', { size: 18, weight: 'bold' }),
    text(24, 52, 'trie edges (black) + suffix links (dashed blue) to the longest proper suffix that is also in the trie; links to the root are omitted', { size: 13, fill: color.muted }),
  ];
  for (let v = 0; v < n; v++) {
    for (const [c, u] of children[v]) {
      parts.push(line(px(v), py(v) + 18, px(u), py(u) - 18, { stroke: color.text }));
      parts.push(text((px(v) + px(u)) / 2 + (px(u) >= px(v) ? 8 : -14), (py(v) + py(u)) / 2, c, { size: 14, weight: 'bold', monospace: true, fill: color.purple }));
    }
  }
  for (let v = 1; v < n; v++) {
    if (link[v] === 0) continue;
    const [x1, y1, x2, y2] = [px(v), py(v), px(link[v]), py(link[v])];
    const below = x2 < x1 - 200 && depth[v] >= 3;
    const mx = below ? (x1 + x2) / 2 : (x1 + x2) / 2 + (y2 - y1) * 0.25;
    const my = below ? Math.max(y1, y2) + 130 : (y1 + y2) / 2 - (x2 - x1) * 0.12;
    const towards = (cx, cy, r) => {
      const d = Math.hypot(mx - cx, my - cy);
      return [(cx + ((mx - cx) / d) * r).toFixed(1), (cy + ((my - cy) / d) * r).toFixed(1)];
    };
    const [sx, sy] = towards(x1, y1, 18);
    const [ex, ey] = towards(x2, y2, 21);
    parts.push(path(`M ${sx} ${sy} Q ${mx.toFixed(1)} ${my.toFixed(1)} ${ex} ${ey}`, { stroke: color.blue, dash: '5 4', arrow: 'arrow-blue', strokeWidth: 1.6 }));
  }
  for (let v = 0; v < n; v++) {
    parts.push(circle(px(v), py(v), 18, { fill: word[v] ? color.greenFill : color.background, stroke: word[v] ? color.green : color.muted, strokeWidth: word[v] ? 2.5 : 1.2 }));
    parts.push(text(px(v), py(v) + 1, v === 0 ? 'ε' : label[v], { anchor: 'middle', size: 12, monospace: true }));
  }
  const notes = [
    'text "ushers": states ε →u ε →s s →h sh →e she →r her →s hers',
    '  at "she" the suffix link reaches "he": "she" and "he" both end at position 3',
    '  "she" has no r-edge, so go(she, r) = go(he, r) = her; at "hers" one more pattern ends',
    'green = a pattern ends at this node',
  ];
  notes.forEach((t, k) => parts.push(text(24, 470 + k * 22, t, { size: 13, monospace: k < 3, fill: k === 3 ? color.green : color.text })));
  return svg(Math.max(940, 160 + leaf * 220), 470 + notes.length * 22 + 10, parts.join('\n'), 'Aho–Corasick automaton');
}

function suffixArrayTable() {
  const s = 'abaabab';
  const n = s.length;
  const sa = [...Array(n).keys()].sort((a, b) => (s.slice(a) < s.slice(b) ? -1 : 1));
  const lcp = sa.map((start, i) => {
    if (i === 0) return null;
    const prev = sa[i - 1];
    let k = 0;
    while (start + k < n && prev + k < n && s[start + k] === s[prev + k]) k++;
    return k;
  });
  const rows = sa.map((start, i) => {
    const fresh = n - start - (lcp[i] ?? 0);
    const shared = s.slice(start, start + (lcp[i] ?? 0));
    return [String(i), String(start), s.slice(start), lcp[i] === null ? '—' : `${lcp[i]}${shared ? ` (${shared})` : ''}`, String(fresh)];
  });
  const total = (n * (n + 1)) / 2 - lcp.reduce((a, b) => a + (b ?? 0), 0);
  rows.push(['', '', '', `Σ lcp = ${lcp.reduce((a, b) => a + (b ?? 0), 0)}`, `${total} distinct`]);
  return table({
    title: 'Suffix array and LCP of "abaabab"',
    subtitle: 'lcp = common prefix with the suffix above (stored as lcp[rank − 1]); each suffix adds n − sa − lcp new',
    columns: ['rank', 'sa', 'suffix', 'lcp with previous', 'new substrings'],
    columnWidths: [70, 60, 150, 190, 150],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function suffixAutomatonTable() {
  const s = 'abcbc';
  const len = [0];
  const link = [-1];
  const next = [new Map()];
  let last = 0;
  for (const c of s) {
    const cur = len.push(len[last] + 1) - 1;
    link.push(0);
    next.push(new Map());
    let p = last;
    while (p >= 0 && !next[p].has(c)) {
      next[p].set(c, cur);
      p = link[p];
    }
    if (p >= 0) {
      const q = next[p].get(c);
      if (len[p] + 1 === len[q]) link[cur] = q;
      else {
        const clone = len.push(len[p] + 1) - 1;
        link.push(link[q]);
        next.push(new Map(next[q]));
        while (p >= 0 && next[p].get(c) === q) {
          next[p].set(c, clone);
          p = link[p];
        }
        link[q] = clone;
        link[cur] = clone;
      }
    }
    last = cur;
  }
  const classes = len.map(() => []);
  const seen = new Set();
  for (let i = 0; i < s.length; i++) {
    for (let j = i + 1; j <= s.length; j++) {
      const t = s.slice(i, j);
      if (seen.has(t)) continue;
      seen.add(t);
      let v = 0;
      for (const c of t) v = next[v].get(c);
      classes[v].push(t);
    }
  }
  const ends = (t) => {
    const out = [];
    for (let i = 0; i + t.length <= s.length; i++) if (s.slice(i, i + t.length) === t) out.push(i + t.length - 1);
    return out;
  };
  const rows = len.map((l, v) => {
    const members = classes[v].sort((a, b) => a.length - b.length);
    const endpos = v === 0 ? 'all' : `{${ends(members[0]).join(', ')}}`;
    const moves = [...next[v]].sort().map(([c, u]) => `${c}→${u}`).join(' ');
    return [String(v), String(l), v === 0 ? '—' : String(link[v]), v === 0 ? 'ε' : members.join(', '), endpos, moves];
  });
  return table({
    title: 'Suffix automaton of "abcbc": 8 states for 12 distinct substrings',
    subtitle: 'a state = substrings with the same end positions; they are suffixes of each other with lengths len(link) + 1 … len',
    columns: ['state', 'len', 'link', 'substrings in the class', 'endpos', 'transitions'],
    columnWidths: [60, 50, 50, 220, 90, 170],
    rows,
  });
}

function eertreeTable() {
  const s = 'eertree';
  const len = [-1, 0];
  const link = [0, 0];
  const name = ['(−1)', 'ε'];
  const next = [new Map(), new Map()];
  const count = [0, 0];
  let last = 1;
  const rows = [];
  const extendable = (v, i, c) => {
    while (!(i - 1 - len[v] >= 0 && s[i - 1 - len[v]] === c)) v = link[v];
    return v;
  };
  for (let i = 0; i < s.length; i++) {
    const c = s[i];
    const parent = extendable(last, i, c);
    let note = 'exists';
    if (!next[parent].has(c)) {
      const length = len[parent] + 2;
      const l = length === 1 ? 1 : next[extendable(link[parent], i, c)].get(c);
      len.push(length);
      link.push(l);
      name.push(s.slice(i - length + 1, i + 1));
      next.push(new Map());
      count.push(0);
      next[parent].set(c, len.length - 1);
      note = 'new';
    }
    last = next[parent].get(c);
    count[last]++;
    rows.push([`${i}: ${c}`, `${name[parent]} → ${c}${parent === 0 ? '' : name[parent] === 'ε' ? '' : name[parent]}${parent === 0 ? '' : c}`.replace('(−1) → ', 'imaginary root → '), `${name[last]} (${note})`, `${name[link[last]]}`, String(len[last])]);
  }
  return table({
    title: 'Palindromic tree (eertree) of "eertree"',
    subtitle: 'per character: find the longest palindromic suffix X with c X c, add the node if new, then its suffix link',
    columns: ['i: char', 'extend', 'longest palindromic suffix', 'its suffix link', 'len'],
    columnWidths: [80, 250, 230, 140, 60],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[2].endsWith('(new)') ? color.greenFill : color.background])),
  });
}

function duvalRows(s) {
  const rows = [];
  let i = 0;
  while (i < s.length) {
    let j = i + 1;
    let k = i;
    const steps = [];
    while (j < s.length && s[k] <= s[j]) {
      steps.push(`${s[k]}${s[k] < s[j] ? '<' : '='}${s[j]}`);
      k = s[k] < s[j] ? i : k + 1;
      j++;
    }
    const stop = j < s.length ? `${s[k]}>${s[j]} stop` : 'end';
    const emitted = [];
    const start = i;
    while (i <= k) {
      emitted.push(s.slice(i, i + j - k));
      i += j - k;
    }
    rows.push({ start, j, k, steps, stop, emitted });
  }
  return rows;
}

function lyndonTable() {
  const s = 'abbaabbaab';
  const rows = duvalRows(s).map((r) => [
    String(r.start),
    `${s.slice(r.start, r.j)}`,
    `${r.steps.join(' ')} · ${r.stop}`,
    String(r.j - r.k),
    r.emitted.join(' | '),
  ]);
  return table({
    title: 'Duval\'s algorithm on "abbaabbaab"',
    subtitle: 'grow s[i, j) while it stays a power of a Lyndon word plus a prefix; on s[k] > s[j] emit the whole copies',
    columns: ['i', 'scanned s[i, j)', 'comparisons s[k] vs s[j]', 'period j − k', 'factors emitted'],
    columnWidths: [50, 150, 330, 110, 170],
    rows,
    rowFills: Object.fromEntries(rows.map((_, i) => [i, color.greenFill])),
  });
}

function minimumRotationTable() {
  const s = 'bbaaccaadd';
  const n = s.length;
  const t = s + s;
  const rows = [];
  let i = 0;
  let answer = 0;
  while (i < n) {
    answer = i;
    let j = i + 1;
    let k = i;
    while (j < 2 * n && t[k] <= t[j]) {
      k = t[k] < t[j] ? i : k + 1;
      j++;
    }
    const factors = [];
    const start = i;
    while (i <= k) {
      factors.push(t.slice(i, i + j - k));
      i += j - k;
    }
    rows.push([String(start), factors.join(' | '), i < n ? `next factor starts at ${i} < n` : `${i} ≥ n: stop`, `candidate ${answer}`]);
  }
  rows.push(['', `rotation from ${answer}`, `${t.slice(answer, answer + n)}`, 'minimal']);
  return table({
    title: 'Minimum rotation of "bbaaccaadd" via Duval on s + s',
    subtitle: 'the minimal rotation starts at the last Lyndon factor of s + s that begins before n',
    columns: ['i', 'Lyndon factors of s + s', 'continue?', 'answer'],
    columnWidths: [50, 300, 230, 130],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

export default {
  [`${base}/09-lyndon-factorization/images/duval.svg`]: lyndonTable(),
  [`${base}/10-minimum-rotation/images/rotation.svg`]: minimumRotationTable(),
  [`${base}/08-palindromic-tree/images/eertree.svg`]: eertreeTable(),
  [`${base}/07-suffix-automaton/images/states.svg`]: suffixAutomatonTable(),
  [`${base}/06-suffix-array/images/suffix-array.svg`]: suffixArrayTable(),
  [`${base}/05-aho-corasick/images/automaton.svg`]: ahoCorasickPicture(),
  [`${base}/01-string-hashing/images/prefix-hashes.svg`]: prefixHashTable(),
  [`${base}/02-prefix-function/images/prefix-function.svg`]: prefixFunctionTrace(),
  [`${base}/03-z-function/images/z-function.svg`]: zFunctionTrace(),
  [`${base}/04-manacher/images/manacher.svg`]: manacherTrace(),
};
