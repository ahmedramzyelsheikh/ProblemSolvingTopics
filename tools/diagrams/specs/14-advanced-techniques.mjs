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

export default {
  [`${base}/01-offline-queries/images/sweep.svg`]: offlineDistinctTrace(),
};
