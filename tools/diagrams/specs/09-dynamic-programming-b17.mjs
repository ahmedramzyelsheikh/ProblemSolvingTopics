import { arrayTrace, circle, color, line, rect, svg, table, text } from '../lib.mjs';

const base = 'topics/09-dynamic-programming';

function elevatorTable() {
  const weights = [4, 6, 3];
  const capacity = 10;
  const n = weights.length;
  const best = Array(1 << n).fill(null);
  const from = Array(1 << n).fill('');
  best[0] = [1, 0];
  for (let mask = 1; mask < 1 << n; mask++) {
    for (let p = 0; p < n; p++) {
      if (!(mask >> p & 1)) continue;
      const [rides, load] = best[mask ^ (1 << p)];
      const option = load + weights[p] <= capacity ? [rides, load + weights[p]] : [rides + 1, weights[p]];
      if (!best[mask] || option[0] < best[mask][0] || (option[0] === best[mask][0] && option[1] < best[mask][1])) {
        best[mask] = option;
        from[mask] = `last person ${p} (w${weights[p]})`;
      }
    }
  }
  const rows = [];
  for (let mask = 0; mask < 1 << n; mask++) {
    const people = [...Array(n).keys()].filter((p) => mask >> p & 1).map((p) => `${p}`).join(', ') || '∅';
    rows.push([mask.toString(2).padStart(n, '0'), `{${people}}`, `(${best[mask][0]}, ${best[mask][1]})`, mask === 0 ? 'start: one empty ride' : from[mask]]);
  }
  return table({
    title: 'Bitmask DP: elevator rides, weights 4, 6, 3, capacity 10',
    subtitle: 'state = set of people already transported; value = (rides used, load of the last ride), compared lexicographically',
    columns: ['mask', 'people', '(rides, last load)', 'best transition'],
    columnWidths: [90, 120, 170, 260],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function sosPicture() {
  const f = [3, 1, 4, 1, 5, 9, 2, 6];
  const steps = [{ caption: 'f', values: f.map(String), note: 'f[mask]' }];
  let g = f.slice();
  for (let b = 0; b < 3; b++) {
    const next = g.slice();
    const fills = {};
    for (let mask = 0; mask < 8; mask++) {
      if (mask >> b & 1) {
        next[mask] += g[mask ^ (1 << b)];
        fills[mask] = color.yellowFill;
      }
    }
    g = next;
    steps.push({ caption: `bit ${b}`, values: g.map(String), fills, note: `if bit ${b} set: g[m] += g[m − 2^${b}]` });
  }
  steps[steps.length - 1].noteColor = color.green;
  steps[steps.length - 1].note = ['g[m] = Σ f[s] over s ⊆ m', `e.g. g[101] = f[000]+f[001]+f[100]+f[101] = ${f[0] + f[1] + f[4] + f[5]}`];
  return arrayTrace({
    title: 'SOS DP: sum over subsets one bit at a time',
    subtitle: 'after processing bits 0..b, g[m] sums f over masks that differ from m only in those bits: O(n 2ⁿ) instead of O(3ⁿ)',
    values: f.map(String),
    steps,
    indexLabels: [...Array(8).keys()].map((m) => m.toString(2).padStart(3, '0')),
    captionWidth: 80,
    noteWidth: 380,
    legendItems: [{ fill: color.yellowFill, label: 'masks updated in this pass' }],
  });
}

function digitTable() {
  const limit = '327';
  const target = 5;
  const counts = (positions, sum) => {
    if (sum < 0) return 0;
    const ways = Array(sum + 1).fill(0);
    ways[0] = 1;
    for (let p = 0; p < positions; p++) {
      const next = Array(sum + 1).fill(0);
      for (let s = 0; s <= sum; s++) for (let d = 0; d <= 9 && s + d <= sum; d++) next[s + d] += ways[s];
      for (let s = 0; s <= sum; s++) ways[s] = next[s];
    }
    return ways[sum];
  };
  const rows = [];
  let left = target;
  let total = 0;
  for (let pos = 0; pos < limit.length; pos++) {
    const digit = Number(limit[pos]);
    const free = limit.length - pos - 1;
    const parts = [];
    let sub = 0;
    for (let d = 0; d < digit; d++) {
      const c = counts(free, left - d);
      sub += c;
      if (c) parts.push(`${d}→${c}`);
    }
    total += sub;
    rows.push([`position ${pos}`, `limit digit ${digit}`, parts.length ? parts.join(', ') : 'none', String(sub), pos + 1 < limit.length ? `stay tight with ${digit}, need ${left - digit}` : 'equal to the bound: check it below']);
    left -= digit;
  }
  const own = [...limit].reduce((s, ch) => s + Number(ch), 0);
  rows.push(['bound itself', '', `${limit} has digit sum ${own}`, own === target ? '1' : '0', own === target ? 'counted' : 'not counted']);
  if (own === target) total += 1;
  rows.push(['total', '', '', String(total), `numbers in [0, 327] with digit sum ${target}`]);
  return table({
    title: 'Digit DP: count x ≤ 327 with digit sum 5',
    subtitle: 'walk the digits of the bound; a smaller digit frees every later position, a free suffix of length k with sum s is a table lookup',
    columns: ['step', 'bound', 'smaller digit → free count', 'added', 'continue'],
    columnWidths: [110, 120, 260, 70, 300],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function treePicture() {
  const parent = [-1, 0, 0, 1, 1, 2, 2];
  const weight = [3, 2, 5, 4, 1, 2, 6];
  const n = parent.length;
  const children = Array.from({ length: n }, () => []);
  parent.forEach((p, v) => {
    if (p >= 0) children[p].push(v);
  });
  const take = Array(n).fill(0);
  const skip = Array(n).fill(0);
  for (let v = n - 1; v >= 0; v--) {
    take[v] = weight[v];
    for (const c of children[v]) {
      take[v] += skip[c];
      skip[v] += Math.max(take[c], skip[c]);
    }
  }
  const chosen = new Set();
  const pick = (v, allowed) => {
    const useIt = allowed && take[v] >= skip[v];
    if (useIt) chosen.add(v);
    for (const c of children[v]) pick(c, !useIt);
  };
  pick(0, true);
  const pos = { 0: [320, 110], 1: [160, 210], 2: [480, 210], 3: [80, 320], 4: [240, 320], 5: [400, 320], 6: [560, 320] };
  const width = 1000;
  const height = 420;
  const parts = [
    text(24, 28, 'Tree DP: maximum-weight independent set', { size: 18, weight: 'bold' }),
    text(24, 52, 'each vertex keeps (take, skip) for its subtree; children are finished before the parent (reverse preorder)', { size: 13, fill: color.muted }),
  ];
  for (let v = 1; v < n; v++) parts.push(line(pos[parent[v]][0], pos[parent[v]][1], pos[v][0], pos[v][1], { stroke: color.border }));
  for (let v = 0; v < n; v++) {
    const [x, y] = pos[v];
    const on = chosen.has(v);
    parts.push(circle(x, y, 22, { fill: on ? color.greenFill : color.background, stroke: on ? color.green : color.border, strokeWidth: on ? 2.5 : 1.5 }));
    parts.push(text(x, y + 1, `w${weight[v]}`, { anchor: 'middle', size: 13, weight: 'bold', monospace: true }));
    parts.push(text(x, y + 40, `take ${take[v]} · skip ${skip[v]}`, { anchor: 'middle', size: 12, monospace: true }));
  }
  [
    'take[v] = w[v] + Σ skip[child]',
    'skip[v] = Σ max(take[child], skip[child])',
    `answer = max(${take[0]}, ${skip[0]}) = ${Math.max(take[0], skip[0])}`,
    'green = one optimal set',
  ].forEach((line2, k) => parts.push(text(640, 110 + k * 26, line2, { size: 13, monospace: true, fill: k === 2 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Tree DP');
}

function dicePicture() {
  const rounds = 2;
  let ways = [1];
  const steps = [{ caption: '0 dice', values: Array.from({ length: 13 }, (_, s) => (s === 0 ? '1' : '')), note: 'P(sum 0) = 1' }];
  for (let r = 1; r <= rounds; r++) {
    const next = Array(ways.length + 6).fill(0);
    ways.forEach((w, s) => {
      for (let f = 1; f <= 6; f++) next[s + f] += w;
    });
    ways = next;
    const denominator = 6 ** r;
    steps.push({
      caption: `${r} ${r === 1 ? 'die' : 'dice'}`,
      values: Array.from({ length: 13 }, (_, s) => (ways[s] ? String(ways[s]) : '')),
      fills: Object.fromEntries(ways.map((w, s) => [s, w ? color.blueFill : color.background])),
      note: `counts out of ${denominator}`,
    });
  }
  const fills = { 9: color.greenFill, 10: color.greenFill };
  steps.push({ caption: 'P(9 ≤ sum ≤ 10)', values: Array.from({ length: 13 }, (_, s) => (ways[s] ? String(ways[s]) : '')), fills, note: [`(${ways[9]} + ${ways[10]}) / 36 = ${(ways[9] + ways[10])}/36`], noteColor: color.green });
  return arrayTrace({
    title: 'Probability DP: distribution of the sum of dice',
    subtitle: 'p_r[s] = (1/6) Σ p_{r−1}[s − face]; shown as counts (×6ʳ) to keep the numbers exact',
    values: Array(13).fill(''),
    steps,
    cellWidth: 40,
    captionWidth: 150,
    noteWidth: 240,
  });
}

function profilePicture() {
  const rows = 4;
  const cols = 5;
  const cell = 52;
  const x0 = 60;
  const y0 = 90;
  const currentRow = 1;
  const currentCol = 2;
  const profileBits = { '1,2': 1, '1,3': 0, '1,4': 1, '2,0': 1, '2,1': 0 };
  const width = 860;
  const height = 400;
  const parts = [
    text(24, 28, 'Broken profile DP: domino tilings cell by cell', { size: 18, weight: 'bold' }),
    text(24, 52, 'the mask has one bit per column: is the next cell of that column already covered by a domino from the previous row?', { size: 13, fill: color.muted }),
  ];
  for (let r = 0; r < rows; r++) {
    for (let c = 0; c < cols; c++) {
      const key = `${r},${c}`;
      const before = r < currentRow || (r === currentRow && c < currentCol);
      const isCurrent = r === currentRow && c === currentCol;
      const inProfile = key in profileBits;
      const fill = isCurrent ? color.yellowFill : before ? color.grayFill : inProfile ? (profileBits[key] ? color.blueFill : color.background) : color.background;
      parts.push(rect(x0 + c * cell, y0 + r * cell, cell, cell, { fill, stroke: isCurrent ? color.orange : color.border, strokeWidth: isCurrent ? 2.5 : 1, radius: 0 }));
      if (inProfile) parts.push(text(x0 + c * cell + cell / 2, y0 + r * cell + cell / 2 + 1, String(profileBits[key]), { anchor: 'middle', size: 14, weight: 'bold', monospace: true }));
      if (before) parts.push(text(x0 + c * cell + cell / 2, y0 + r * cell + cell / 2 + 1, '✓', { anchor: 'middle', size: 14, fill: color.muted }));
    }
  }
  [
    'grey = already decided, yellow = current cell (1, 2)',
    'profile = the next 5 cells, one per column',
    '',
    'at the current cell:',
    '  bit = 1 → already covered: clear the bit, move on',
    '  bit = 0 → place a vertical domino: set the bit',
    '           (the cell below becomes covered)',
    '  bit = 0 → or a horizontal one: set the next bit',
    '           if the right neighbour is still free',
    '',
    'answer = ways[mask 0] after the last cell',
    'cost O(n · m · 2^min(n, m))',
  ].forEach((line2, k) => parts.push(text(360, 98 + k * 23, line2, { size: 13, monospace: true, fill: k === 10 ? color.green : color.text })));
  return svg(width, height, parts.join('\n'), 'Broken profile DP');
}

export default {
  [`${base}/08-bitmask-dp/images/elevator.svg`]: elevatorTable(),
  [`${base}/09-sos-dp/images/passes.svg`]: sosPicture(),
  [`${base}/10-digit-dp/images/tight-walk.svg`]: digitTable(),
  [`${base}/11-tree-dp/images/independent-set.svg`]: treePicture(),
  [`${base}/12-probability-dp/images/dice.svg`]: dicePicture(),
  [`${base}/13-broken-profile/images/profile.svg`]: profilePicture(),
};
