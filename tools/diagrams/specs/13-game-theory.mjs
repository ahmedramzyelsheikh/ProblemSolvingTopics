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

export default {
  [`${base}/01-winning-and-losing-states/images/subtraction-game.svg`]: subtractionTrace(),
};
