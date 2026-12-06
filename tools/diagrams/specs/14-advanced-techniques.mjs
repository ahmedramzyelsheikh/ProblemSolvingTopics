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

export default {
  [`${base}/02-cdq-divide-and-conquer/images/split.svg`]: cdqTable(),
  [`${base}/01-offline-queries/images/sweep.svg`]: offlineDistinctTrace(),
};
