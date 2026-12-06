import { arrayTrace, color, table } from '../lib.mjs';

const base = 'topics/14-advanced-techniques';

function offlineDistinctTrace() {
  const a = [1, 2, 1, 3, 2, 1];
  const queries = [[0, 4], [1, 2], [2, 2], [0, 2], [3, 5]];
  const byRight = queries.map((q, i) => ({ l: q[0], r: q[1], i })).sort((x, y) => x.r - y.r);
  const marks = Array(a.length).fill(0);
  const last = new Map();
  const steps = [];
  let next = 0;
  for (let r = 0; r < a.length; r++) {
    const moved = last.has(a[r]) ? `unmark ${last.get(a[r])}, ` : '';
    if (last.has(a[r])) marks[last.get(a[r])] = 0;
    marks[r] = 1;
    last.set(a[r], r);
    const answered = [];
    while (next < byRight.length && byRight[next].r === r) {
      const { l } = byRight[next];
      const count = marks.slice(l, r + 1).reduce((s, x) => s + x, 0);
      answered.push(`[${l}, ${r}] → ${count}`);
      next++;
    }
    const fills = {};
    marks.forEach((m, j) => {
      if (j <= r) fills[j] = m ? color.greenFill : color.grayFill;
    });
    steps.push({
      caption: `r = ${r}`,
      values: marks.map((m, j) => (j <= r ? String(m) : '')),
      fills,
      note: [`a[${r}] = ${a[r]}: ${moved}mark ${r}`, answered.length ? `answer ${answered.join(', ')}` : ''],
    });
  }
  return arrayTrace({
    title: 'Offline distinct-values queries: sweep the right end',
    subtitle: 'a = 1 2 1 3 2 1; queries sorted by r; mark only the last occurrence of each value; answer = marks in [l, r]',
    values: a.map(String),
    indexLabels: a.map((v, i) => `${i}:${v}`),
    steps,
    captionWidth: 70,
    noteWidth: 330,
    legendItems: [
      { fill: color.greenFill, label: 'last occurrence so far (counted)' },
      { fill: color.grayFill, label: 'an older copy (not counted)' },
    ],
  });
}

function cdqTable() {
  const pts = [[1, 4, 2], [2, 1, 3], [3, 3, 1], [4, 2, 4], [5, 5, 3], [6, 1, 1], [7, 4, 4], [8, 2, 2]];
  const left = pts.slice(0, 4).sort((x, y) => x[1] - y[1]);
  const right = pts.slice(4).sort((x, y) => x[1] - y[1]);
  const name = (p) => `(${p.join(',')})`;
  const rows = [];
  const inTree = [];
  let next = 0;
  for (const p of right) {
    const added = [];
    while (next < left.length && left[next][1] <= p[1]) {
      inTree.push(left[next][2]);
      added.push(name(left[next]));
      next++;
    }
    const counted = inTree.filter((c) => c <= p[2]).length;
    rows.push([name(p), added.length ? added.join(' ') : '—', `{${[...inTree].sort((x, y) => x - y).join(', ')}}`, `#(c ≤ ${p[2]}) = ${counted}`]);
  }
  return table({
    title: 'CDQ: the top-level split of 8 points (a, b, c) sorted by a',
    subtitle: `left half (smaller a): ${pts.slice(0, 4).map(name).join(' ')}; right half: ${pts.slice(4).map(name).join(' ')}; both merged by b`,
    columns: ['right point (by b)', 'left points with b ≤ it, added', 'c values in the Fenwick tree', 'left points it dominates'],
    columnWidths: [160, 260, 230, 220],
    rows,
  });
}

function parallelBinarySearchTable() {
  const m = 6;
  const owner = [0, 1, 2, 0, 1, 2];
  const updates = [[0, 2, 1], [3, 5, 2], [0, 5, 1], [1, 4, 3], [2, 2, 4], [0, 1, 2], [5, 5, 3]];
  const need = [4, 9, 20];
  const k = updates.length;
  const low = need.map(() => 1);
  const high = need.map(() => k + 1);
  const rows = [];
  for (let round = 1; ; round++) {
    const mids = need.map((_, i) => (low[i] < high[i] ? Math.floor((low[i] + high[i]) / 2) : null));
    if (mids.every((x) => x === null)) break;
    const value = Array(m).fill(0);
    const cells = [];
    for (let t = 1; t <= k; t++) {
      const [l, r, x] = updates[t - 1];
      for (let p = l; p <= r; p++) value[p] += x;
      need.forEach((target, i) => {
        if (mids[i] !== t) return;
        const total = owner.reduce((s, o, p) => s + (o === i ? value[p] : 0), 0);
        const before = `[${low[i]}, ${high[i]}]`;
        if (total >= target) high[i] = t;
        else low[i] = t + 1;
        cells[i] = `${before} mid ${t}: ${total} ${total >= target ? '≥' : '<'} ${target}`;
      });
    }
    rows.push([String(round), ...need.map((_, i) => cells[i] ?? `done: ${low[i] === k + 1 ? 'never' : low[i]}`)]);
  }
  rows.push(['answer', ...need.map((_, i) => (low[i] === k + 1 ? 'never' : `after update ${low[i]}`))]);
  return table({
    title: 'Parallel binary search: 3 members, 7 range-add updates',
    subtitle: 'each round: one sweep over the updates, every member checked at its own midpoint; log k rounds in total',
    columns: ['round', 'member 0 (need 4)', 'member 1 (need 9)', 'member 2 (need 20)'],
    columnWidths: [80, 270, 270, 270],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function subsetSumTrace() {
  const weights = [3, 5, 9];
  const limit = 20;
  let bits = Array(limit + 1).fill(0);
  bits[0] = 1;
  const steps = [{ caption: 'start', values: bits.map(String), fills: { 0: color.greenFill }, note: 'only the empty sum 0' }];
  for (const w of weights) {
    const next = [...bits];
    const fresh = {};
    for (let s = limit; s >= w; s--) {
      if (bits[s - w] && !bits[s]) {
        next[s] = 1;
        fresh[s] = color.yellowFill;
      }
    }
    bits = next;
    const fills = {};
    bits.forEach((b, s) => {
      if (b) fills[s] = fresh[s] ?? color.greenFill;
    });
    steps.push({ caption: `|= << ${w}`, values: bits.map(String), fills, note: `bits |= bits << ${w}: ${Object.keys(fresh).length} new sum${Object.keys(fresh).length === 1 ? '' : 's'}` });
  }
  return arrayTrace({
    title: 'Subset sums with a bitset: weights 3, 5, 9, sums up to 20',
    subtitle: 'one shift-and-OR per weight updates 64 sums per machine operation: O(n · W / 64)',
    values: bits.map(String),
    steps,
    cellWidth: 32,
    captionWidth: 80,
    noteWidth: 290,
    legendItems: [
      { fill: color.greenFill, label: 'reachable before' },
      { fill: color.yellowFill, label: 'new with this weight' },
    ],
  });
}

function multisetHashTable() {
  const a = [2, 1, 3, 3, 1, 2, 4];
  const key = { 1: 731, 2: 158, 3: 902, 4: 467 };  // illustrative keys; real ones are random 64-bit numbers
  const prefix = [0];
  a.forEach((x) => prefix.push(prefix[prefix.length - 1] + key[x]));
  const permutationHash = [0];
  for (let k = 1; k <= a.length; k++) permutationHash.push(permutationHash[k - 1] + (key[k] ?? 0));
  const ranges = [[0, 3], [1, 4], [3, 6], [3, 7], [2, 4]];
  const rows = ranges.map(([l, r]) => {
    const h = prefix[r] - prefix[l];
    const target = permutationHash[r - l];
    const values = a.slice(l, r);
    const truth = [...values].sort().join(',') === Array.from({ length: r - l }, (_, i) => i + 1).join(',');
    return [`a[${l}, ${r}) = ${values.join(' ')}`, `${prefix[r]} − ${prefix[l]} = ${h}`, `{1..${r - l}} → ${target}`, h === target ? 'permutation' : 'not', truth ? 'yes' : 'no'];
  });
  return table({
    title: 'Random multiset hashing: is a[l, r) a permutation of 1 … r − l?',
    subtitle: 'keys 1→731, 2→158, 3→902, 4→467 (random in practice); range hash = prefix difference of keys',
    columns: ['range', 'hash = Σ keys', 'hash of {1, …, len}', 'verdict', 'true answer'],
    columnWidths: [210, 190, 190, 120, 110],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[3] === 'permutation' ? color.greenFill : color.background])),
  });
}

function localMinimumDialogue() {
  const a = [Infinity, 7, 3, 9, 10, 6, 8, 2, 5, 4, 1, Infinity];  // a[1..10] hidden, a[0] = a[11] = ∞
  const n = 10;
  let low = 1;
  let high = n;
  let questions = 0;
  const rows = [];
  while (low < high) {
    const mid = Math.floor((low + high) / 2);
    questions += 2;
    const left = a[mid];
    const right = a[mid + 1];
    const before = `[${low}, ${high}]`;
    if (left < right) high = mid;
    else low = mid + 1;
    rows.push([before, `? ${mid} → ${left};  ? ${mid + 1} → ${right}`, left < right ? `a[${mid}] < a[${mid + 1}]: go left` : `a[${mid}] > a[${mid + 1}]: go right`, `[${low}, ${high}]`, String(questions)]);
  }
  rows.push(['', `answer ! ${low}`, `a[${low}] = ${a[low]} < a[${low - 1}] = ${a[low - 1]}, a[${low + 1}] = ${a[low + 1] === Infinity ? '∞' : a[low + 1]}`, '', String(questions)]);
  return table({
    title: 'Interactive local minimum: hidden permutation 7 3 9 10 6 8 2 5 4 1',
    subtitle: 'invariant: the left end is lower than its left neighbour, the right end lower than its right neighbour',
    columns: ['interval', 'questions to the judge', 'reasoning', 'new interval', 'asked'],
    columnWidths: [100, 270, 330, 120, 70],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function havelHakimiTable() {
  const names = 'ABCDEF';
  const remaining = [3, 3, 2, 2, 1, 1];
  const rows = [];
  const edges = [];
  for (;;) {
    const order = remaining.map((d, v) => [d, v]).filter(([d]) => d > 0).sort((x, y) => y[0] - x[0] || x[1] - y[1]);
    if (!order.length) break;
    const [d, v] = order[0];
    const targets = order.slice(1, d + 1).map(([, u]) => u);
    const state = order.map(([deg, u]) => `${names[u]}:${deg}`).join(' ');
    if (targets.length < d) {
      rows.push([state, `${names[v]} needs ${d}`, 'not enough vertices: not graphic', '']);
      break;
    }
    remaining[v] = 0;
    targets.forEach((u) => {
      remaining[u]--;
      edges.push(`${names[v]}${names[u]}`);
    });
    rows.push([state, `${names[v]} (degree ${d})`, targets.map((u) => names[u]).join(', '), edges.slice(-d).join(' ')]);
  }
  rows.push(['all degrees 0', '', 'graphic', edges.join(' ')]);
  return table({
    title: 'Havel–Hakimi on degrees 3 3 2 2 1 1',
    subtitle: 'connect the vertex with the largest remaining degree d to the d next-largest vertices; repeat',
    columns: ['remaining degrees (sorted)', 'take', 'connect to', 'edges added'],
    columnWidths: [280, 150, 230, 240],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

export default {
  [`${base}/07-constructive-problems/images/havel-hakimi.svg`]: havelHakimiTable(),
  [`${base}/06-interactive-problems/images/local-minimum.svg`]: localMinimumDialogue(),
  [`${base}/05-randomised-algorithms/images/multiset-hash.svg`]: multisetHashTable(),
  [`${base}/04-bitset-optimisation/images/subset-sums.svg`]: subsetSumTrace(),
  [`${base}/03-parallel-binary-search/images/rounds.svg`]: parallelBinarySearchTable(),
  [`${base}/02-cdq-divide-and-conquer/images/split.svg`]: cdqTable(),
  [`${base}/01-offline-queries/images/sweep.svg`]: offlineDistinctTrace(),
};
