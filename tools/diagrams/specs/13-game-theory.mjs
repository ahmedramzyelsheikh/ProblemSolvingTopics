import { arrayTrace, color, table } from '../lib.mjs';

const base = 'topics/13-game-theory';

function subtractionTrace() {
  const moves = [1, 3, 4];
  const n = 12;
  const win = Array(n + 1).fill(false);
  const steps = [];
  for (let i = 0; i <= n; i++) {
    const good = moves.find((m) => m <= i && !win[i - m]);
    win[i] = good !== undefined;
    const values = win.map((w, j) => (j <= i ? (w ? 'W' : 'L') : ''));
    const fills = {};
    for (let j = 0; j <= i; j++) fills[j] = win[j] ? color.greenFill : color.redFill;
    fills[i] = win[i] ? color.green : color.red;
    const tried = moves.filter((m) => m <= i).map((m) => `${i}−${m}=${i - m}:${win[i - m] ? 'W' : 'L'}`).join(' ');
    if (i < 9) {
      steps.push({
        caption: `n = ${i}`,
        values,
        fills: Object.fromEntries(Object.entries(fills).map(([k, v]) => [k, v === color.green ? color.greenFill : v === color.red ? color.redFill : v])),
        strokes: { [i]: win[i] ? color.green : color.red },
        note: i === 0 ? 'no move: lose' : `${tried || 'no move'} → ${win[i] ? `W (take ${good})` : 'L (all moves reach W)'}`,
      });
    }
  }
  steps.push({
    caption: 'all',
    values: win.map((w) => (w ? 'W' : 'L')),
    fills: Object.fromEntries(win.map((w, j) => [j, w ? color.greenFill : color.redFill])),
    note: 'losing positions: n mod 7 ∈ {0, 2}',
  });
  return arrayTrace({
    title: 'Winning and losing positions of the subtraction game {1, 3, 4}',
    subtitle: 'a position is W if some move reaches an L position, L if every move reaches W (or there is no move)',
    values: Array(n + 1).fill(''),
    steps,
    cellWidth: 36,
    captionWidth: 70,
    noteWidth: 400,
    legendItems: [
      { fill: color.greenFill, label: 'W: the player to move wins' },
      { fill: color.redFill, label: 'L: the player to move loses' },
    ],
  });
}

function nimTable() {
  const heaps = [3, 4, 5];
  const x = heaps.reduce((a, b) => a ^ b, 0);
  const bits = (v) => v.toString(2).padStart(3, '0').split('').join(' ');
  const rows = heaps.map((h, i) => [`heap ${i}`, String(h), bits(h), (h ^ x) < h ? `${h} → ${h ^ x} (remove ${h - (h ^ x)})` : `${h} ^ ${x} = ${h ^ x} > ${h}: not possible`]);
  rows.push(['XOR', String(x), bits(x), x ? 'non-zero: the player to move wins' : 'zero: the player to move loses']);
  const after = heaps.map((h) => ((h ^ x) < h && h === heaps.find((g) => (g ^ x) < g) ? h ^ x : h));
  rows.push(['after the move', after.join(', '), bits(after.reduce((a, b) => a ^ b, 0)), 'XOR 0: hand the opponent a losing position']);
  return table({
    title: 'Nim with heaps 3, 4, 5: XOR the binary columns',
    subtitle: 'a heap containing the highest set bit of the XOR can be reduced to heap ^ XOR, which makes the total XOR zero',
    columns: ['', 'size', 'binary (4 2 1)', 'heap ^ XOR'],
    columnWidths: [140, 90, 160, 380],
    rows,
    rowFills: { [rows.length - 2]: color.yellowFill, [rows.length - 1]: color.greenFill },
  });
}

function grundyTable() {
  const moves = [1, 3, 4];
  const g = [];
  const rows = [];
  for (let i = 0; i <= 10; i++) {
    const options = moves.filter((m) => m <= i).map((m) => g[i - m]);
    let mex = 0;
    while (options.includes(mex)) mex++;
    g.push(mex);
    rows.push([String(i), moves.filter((m) => m <= i).map((m) => `g(${i - m})=${g[i - m]}`).join(', ') || '— (no move)', `{${[...new Set(options)].sort((a, b) => a - b).join(', ')}}`, String(mex), mex ? 'W' : 'L']);
  }
  rows.push(['3 + 5 + 9', `g(3) ⊕ g(5) ⊕ g(9) = ${g[3]} ⊕ ${g[5]} ⊕ ${g[9]}`, '', String(g[3] ^ g[5] ^ g[9]), g[3] ^ g[5] ^ g[9] ? 'W' : 'L']);
  return table({
    title: 'Grundy numbers of the subtraction game {1, 3, 4}',
    subtitle: 'g(n) = mex of the values reachable in one move; g = 0 exactly at the losing positions; sums of games XOR',
    columns: ['heap', 'moves reach', 'reachable values', 'g = mex', 'alone'],
    columnWidths: [90, 330, 160, 90, 70],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, i === rows.length - 1 ? color.yellowFill : r[3] === '0' ? color.redFill : color.background])),
  });
}

function misereTable() {
  const memo = new Map();
  const solve = (heaps, misere) => {
    const key = `${misere}:${[...heaps].sort().join(',')}`;
    if (memo.has(key)) return memo.get(key);
    let any = false;
    let win = false;
    heaps.forEach((h, i) => {
      for (let t = 1; t <= h; t++) {
        any = true;
        const next = [...heaps];
        next[i] -= t;
        if (!solve(next, misere)) win = true;
      }
    });
    const result = any ? win : misere;
    memo.set(key, result);
    return result;
  };
  const positions = [[1], [1, 1], [1, 1, 1], [2], [2, 2], [1, 2], [1, 1, 2], [1, 2, 3], [2, 3], [1, 1, 1, 1]];
  const rows = positions.map((heaps) => {
    const x = heaps.reduce((a, b) => a ^ b, 0);
    const allSmall = heaps.every((h) => h <= 1);
    const rule = allSmall ? `all ≤ 1: ${heaps.length} ones → ${heaps.length % 2 ? 'odd → L' : 'even → W'}` : `some heap ≥ 2: XOR ${x} → ${x ? 'W' : 'L'}`;
    const normal = solve(heaps, false) ? 'W' : 'L';
    const misere = solve(heaps, true) ? 'W' : 'L';
    return [heaps.join(', '), String(x), normal, misere, rule];
  });
  return table({
    title: 'Normal Nim vs misère Nim on small positions (searched exhaustively)',
    subtitle: 'the two differ only when every heap has at most one stone; then parity of the 1-heaps decides',
    columns: ['heaps', 'XOR', 'normal', 'misère', 'misère rule'],
    columnWidths: [120, 70, 90, 90, 330],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[2] !== r[3] ? color.yellowFill : color.background])),
  });
}

function alphaBetaTable() {
  // A complete binary tree of depth 3: root MAX, then MIN, then MAX, leaves below.
  const leaves = [3, 5, 6, 9, 1, 2, 0, -1];
  const rows = [];
  const fmt = (x) => (x === -Infinity ? '−∞' : x === Infinity ? '+∞' : String(x));
  const search = (depth, index, alpha, beta, maximizing) => {
    const name = depth === 3 ? `leaf ${leaves[index]}` : `${maximizing ? 'MAX' : 'MIN'} ${'ABCDEFG'[(1 << depth) - 1 + index]}`;
    if (depth === 3) {
      rows.push([`${'  '.repeat(depth)}${name}`, fmt(alpha), fmt(beta), String(leaves[index]), '']);
      return leaves[index];
    }
    let best = maximizing ? -Infinity : Infinity;
    const row = [`${'  '.repeat(depth)}${name}`, fmt(alpha), fmt(beta), '', ''];
    rows.push(row);
    for (let c = 0; c < 2; c++) {
      const v = search(depth + 1, index * 2 + c, alpha, beta, !maximizing);
      if (maximizing) {
        best = Math.max(best, v);
        alpha = Math.max(alpha, best);
      } else {
        best = Math.min(best, v);
        beta = Math.min(beta, best);
      }
      if (alpha >= beta && c === 0) {
        row[4] = `cut: α = ${fmt(alpha)} ≥ β = ${fmt(beta)}, right child skipped`;
        break;
      }
    }
    row[3] = fmt(best);
    return best;
  };
  const value = search(0, 0, -Infinity, Infinity, true);
  rows.push(['root value', '', '', String(value), `minimax gives the same ${value}; ${leaves.length} leaves, fewer visited`]);
  return table({
    title: 'Alpha-beta on a depth-3 tree with leaves 3 5 6 9 1 2 0 −1',
    subtitle: 'α = what MAX is already guaranteed, β = what MIN is already guaranteed; once α ≥ β the rest of the node is irrelevant',
    columns: ['node (depth-first)', 'α on entry', 'β on entry', 'value', 'pruning'],
    columnWidths: [170, 100, 100, 80, 400],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, i === rows.length - 1 ? color.greenFill : r[4] ? color.yellowFill : color.background])),
  });
}

export default {
  [`${base}/05-minimax-alpha-beta/images/alpha-beta.svg`]: alphaBetaTable(),
  [`${base}/04-misere-games/images/misere-nim.svg`]: misereTable(),
  [`${base}/03-sprague-grundy/images/mex.svg`]: grundyTable(),
  [`${base}/02-nim/images/xor.svg`]: nimTable(),
  [`${base}/01-winning-and-losing-states/images/subtraction-game.svg`]: subtractionTrace(),
};
