import { color, table } from '../lib.mjs';

const base = 'topics/11-flows-and-matching';

// A small residual network: edges [from, to, capacity]; the reverse of edge i is i ^ 1.
function network(n, list) {
  const to = [];
  const cap = [];
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v, c] of list) {
    adj[u].push(to.length);
    to.push(v);
    cap.push(c);
    adj[v].push(to.length);
    to.push(u);
    cap.push(0);
  }
  return { n, to, cap, adj, from: (id) => to[id ^ 1] };
}

const textbook = [[0, 1, 16], [0, 2, 13], [1, 2, 10], [2, 1, 4], [1, 3, 12], [3, 2, 9], [2, 4, 14], [4, 3, 7], [3, 5, 20], [4, 5, 4]];
const names = ['s', 'a', 'b', 'c', 'd', 't'];

function edmondsKarpTable() {
  const g = network(6, textbook);
  const rows = [];
  let total = 0;
  for (;;) {
    const parent = Array(6).fill(-1);
    const seen = Array(6).fill(false);
    seen[0] = true;
    const queue = [0];
    while (queue.length && !seen[5]) {
      const v = queue.shift();
      for (const id of g.adj[v]) {
        if (!seen[g.to[id]] && g.cap[id] > 0) {
          seen[g.to[id]] = true;
          parent[g.to[id]] = id;
          queue.push(g.to[id]);
        }
      }
    }
    if (!seen[5]) {
      const side = seen.map((s, v) => (s ? names[v] : null)).filter(Boolean);
      rows.push(['', 'no residual path from s to t', '', '', String(total), `min cut S = {${side.join(', ')}}`]);
      break;
    }
    let bottleneck = Infinity;
    const path = [5];
    for (let v = 5; v !== 0; v = g.from(parent[v])) {
      bottleneck = Math.min(bottleneck, g.cap[parent[v]]);
      path.push(g.from(parent[v]));
    }
    const reversed = [];
    for (let v = 5; v !== 0; v = g.from(parent[v])) {
      if (parent[v] % 2 === 1) reversed.push(`${names[g.from(parent[v])]}→${names[v]}`);
      g.cap[parent[v]] -= bottleneck;
      g.cap[parent[v] ^ 1] += bottleneck;
    }
    total += bottleneck;
    rows.push([String(rows.length + 1), path.reverse().map((v) => names[v]).join(' → '), String(path.length - 1), String(bottleneck), String(total), reversed.length ? `undoes ${reversed.join(', ')}` : '']);
  }
  return table({
    title: 'Edmonds–Karp on the CLRS network (s = 0, t = 5)',
    subtitle: 'each round: BFS finds a shortest path in the residual graph, push its bottleneck, add reverse capacity',
    columns: ['round', 'augmenting path (BFS)', 'edges', 'bottleneck', 'total flow', 'note'],
    columnWidths: [70, 330, 70, 100, 100, 200],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function dinicTable() {
  const g = network(6, textbook);
  const rows = [];
  let total = 0;
  for (let phase = 1; ; phase++) {
    const level = Array(6).fill(-1);
    level[0] = 0;
    const queue = [0];
    while (queue.length) {
      const v = queue.shift();
      for (const id of g.adj[v]) {
        if (g.cap[id] > 0 && level[g.to[id]] < 0) {
          level[g.to[id]] = level[v] + 1;
          queue.push(g.to[id]);
        }
      }
    }
    const levels = names.map((name, v) => `${name}:${level[v] < 0 ? '–' : level[v]}`).join(' ');
    if (level[5] < 0) {
      rows.push([String(phase), levels, 't unreachable: stop', '', String(total)]);
      break;
    }
    const next = Array(6).fill(0);
    const pushes = [];
    const dfs = (v, amount, path) => {
      if (v === 5) return [amount, path];
      for (; next[v] < g.adj[v].length; next[v]++) {
        const id = g.adj[v][next[v]];
        const u = g.to[id];
        if (level[u] !== level[v] + 1 || g.cap[id] <= 0) continue;
        const [got, full] = dfs(u, Math.min(amount, g.cap[id]), [...path, u]);
        if (got > 0) {
          g.cap[id] -= got;
          g.cap[id ^ 1] += got;
          return [got, full];
        }
      }
      return [0, path];
    };
    let blocking = 0;
    for (;;) {
      const [got, path] = dfs(0, Infinity, [0]);
      if (!got) break;
      blocking += got;
      pushes.push(`${path.map((v) => names[v]).join('→')} +${got}`);
    }
    total += blocking;
    rows.push([String(phase), levels, pushes.join(', '), String(blocking), String(total)]);
  }
  return table({
    title: 'Dinic on the same network: one BFS + one blocking flow per phase',
    subtitle: 'only edges from level i to level i + 1 are used; a phase ends when the level graph has no s–t path left',
    columns: ['phase', 'levels', 'paths of the blocking flow', 'pushed', 'total'],
    columnWidths: [70, 260, 300, 80, 70],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function maxFlowInPlace(g, s, t) {
  let total = 0;
  for (;;) {
    const parent = Array(g.n).fill(-1);
    const seen = Array(g.n).fill(false);
    seen[s] = true;
    const queue = [s];
    while (queue.length) {
      const v = queue.shift();
      for (const id of g.adj[v]) {
        if (!seen[g.to[id]] && g.cap[id] > 0) {
          seen[g.to[id]] = true;
          parent[g.to[id]] = id;
          queue.push(g.to[id]);
        }
      }
    }
    if (!seen[t]) return { total, seen };
    let bottleneck = Infinity;
    for (let v = t; v !== s; v = g.from(parent[v])) bottleneck = Math.min(bottleneck, g.cap[parent[v]]);
    for (let v = t; v !== s; v = g.from(parent[v])) {
      g.cap[parent[v]] -= bottleneck;
      g.cap[parent[v] ^ 1] += bottleneck;
    }
    total += bottleneck;
  }
}

function closureTable() {
  const items = [['A', 8], ['B', 5], ['C', 3], ['X', -6], ['Y', -4]];
  const requires = [[0, 3], [1, 3], [1, 4], [2, 4]];
  const S = 5;
  const T = 6;
  const label = (v) => (v === S ? 's' : v === T ? 't' : items[v][0]);
  const list = [];
  items.forEach(([, w], v) => {
    if (w > 0) list.push([S, v, w]);
    else list.push([v, T, -w]);
  });
  requires.forEach(([a, b]) => list.push([a, b, 100]));
  const g = network(7, list);
  const original = list.map(([, , c]) => c);
  const { total, seen } = maxFlowInPlace(g, S, T);
  const rows = list.map(([u, v, c], i) => {
    const crosses = seen[u] && !seen[v];
    const meaning = u === S ? `profit of ${label(v)}` : v === T ? `cost of ${label(u)}` : `${label(u)} needs ${label(v)}`;
    return [`${label(u)} → ${label(v)}`, c === 100 ? '∞' : String(c), String(original[i] - g.cap[2 * i]), meaning, crosses ? 'in the cut' : ''];
  });
  const positive = items.filter(([, w]) => w > 0).reduce((a, [, w]) => a + w, 0);
  const chosen = items.filter((_, v) => seen[v]).map(([name]) => name);
  rows.push(['', '', String(total), `profit = ${positive} − ${total} = ${positive - total}`, `choose {${chosen.join(', ')}}`]);
  return table({
    title: 'Project selection as a minimum cut',
    subtitle: 'projects A(+8) B(+5) C(+3) need tools X(−6) Y(−4); source side of the min cut = the best set to take',
    columns: ['edge', 'capacity', 'flow', 'meaning', 'cut'],
    columnWidths: [100, 90, 70, 260, 200],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, i === rows.length - 1 ? color.greenFill : r[4] ? color.yellowFill : color.background])),
  });
}

function minCostFlowTable() {
  const label = ['s', 'a', 'b', 't'];
  const list = [[0, 1, 2, 1], [0, 2, 1, 2], [1, 2, 1, 1], [1, 3, 1, 3], [2, 3, 2, 1]];
  const g = network(4, list.map(([u, v, c]) => [u, v, c]));
  const cost = [];
  list.forEach(([, , , w]) => cost.push(w, -w));
  const rows = [];
  let flow = 0;
  let total = 0;
  for (;;) {
    const dist = Array(4).fill(Infinity);
    const parent = Array(4).fill(-1);
    dist[0] = 0;
    for (let round = 0; round < 4; round++) {
      for (let v = 0; v < 4; v++) {
        if (dist[v] === Infinity) continue;
        for (const id of g.adj[v]) {
          if (g.cap[id] > 0 && dist[v] + cost[id] < dist[g.to[id]]) {
            dist[g.to[id]] = dist[v] + cost[id];
            parent[g.to[id]] = id;
          }
        }
      }
    }
    if (dist[3] === Infinity) {
      rows.push(['', 'no residual path', '', '', String(flow), String(total)]);
      break;
    }
    let push = Infinity;
    const path = [3];
    const backwards = [];
    for (let v = 3; v !== 0; v = g.from(parent[v])) {
      push = Math.min(push, g.cap[parent[v]]);
      path.push(g.from(parent[v]));
      if (parent[v] % 2 === 1) backwards.push(`${label[g.from(parent[v])]}→${label[v]}`);
    }
    for (let v = 3; v !== 0; v = g.from(parent[v])) {
      g.cap[parent[v]] -= push;
      g.cap[parent[v] ^ 1] += push;
    }
    flow += push;
    total += push * dist[3];
    rows.push([
      String(rows.length + 1),
      path.reverse().map((v) => label[v]).join(' → ') + (backwards.length ? ` (uses ${backwards.join(', ')} backwards)` : ''),
      String(dist[3]),
      String(push),
      String(flow),
      String(total),
    ]);
  }
  return table({
    title: 'Successive shortest paths: cheapest residual path first',
    subtitle: 'edges (capacity, cost): s→a (2, 1), s→b (1, 2), a→b (1, 1), a→t (1, 3), b→t (2, 1); path costs never decrease',
    columns: ['round', 'cheapest residual path', 'path cost', 'push', 'flow', 'cost'],
    columnWidths: [70, 390, 100, 70, 70, 70],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function kuhnTable() {
  const left = ['Ann', 'Bob', 'Cid', 'Dee'];
  const right = ['x', 'y', 'z', 'w'];
  const adjacency = [[0, 1], [0], [1, 2], [2, 3]];
  const matchRight = Array(4).fill(-1);
  const matchLeft = Array(4).fill(-1);
  const rows = [];
  adjacency.forEach((_, start) => {
    const visited = new Set();
    let path = [];
    const augment = (u, trail) => {
      if (visited.has(u)) return false;
      visited.add(u);
      for (const v of adjacency[u]) {
        const next = [...trail, `${left[u]}–${right[v]}`];
        if (matchRight[v] < 0) {
          path = next;
          matchLeft[u] = v;
          matchRight[v] = u;
          return true;
        }
        if (augment(matchRight[v], [...next, `${right[v]}=${left[matchRight[v]]}`])) {
          matchLeft[u] = v;
          matchRight[v] = u;
          return true;
        }
      }
      return false;
    };
    const found = augment(start, []);
    const matching = matchLeft.map((v, u) => (v < 0 ? null : `${left[u]}–${right[v]}`)).filter(Boolean).join(', ');
    rows.push([left[start], found ? path.join('  ') : 'no augmenting path', String(matchLeft.filter((v) => v >= 0).length), matching]);
  });
  return table({
    title: 'Kuhn\'s algorithm: one augmenting path per left vertex',
    subtitle: 'Ann: x y · Bob: x · Cid: y z · Dee: z w;  "a–b" = free edge taken, "b=c" = matched edge given back',
    columns: ['left vertex', 'augmenting path (alternating)', 'size', 'matching after'],
    columnWidths: [100, 330, 60, 280],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function hungarianTable() {
  const cost = [[9, 2, 7, 8], [6, 4, 3, 7], [5, 8, 1, 8], [7, 6, 9, 4]];
  const n = 4;
  const u = Array(n + 1).fill(0);
  const v = Array(n + 1).fill(0);
  const owner = Array(n + 1).fill(0);
  const way = Array(n + 1).fill(0);
  const rows = [];
  for (let row = 1; row <= n; row++) {
    owner[0] = row;
    let column = 0;
    const best = Array(n + 1).fill(Infinity);
    const used = Array(n + 1).fill(false);
    const deltas = [];
    do {
      used[column] = true;
      const i = owner[column];
      let delta = Infinity;
      let next = 0;
      for (let j = 1; j <= n; j++) {
        if (used[j]) continue;
        const reduced = cost[i - 1][j - 1] - u[i] - v[j];
        if (reduced < best[j]) {
          best[j] = reduced;
          way[j] = column;
        }
        if (best[j] < delta) {
          delta = best[j];
          next = j;
        }
      }
      for (let j = 0; j <= n; j++) {
        if (used[j]) {
          u[owner[j]] += delta;
          v[j] -= delta;
        } else best[j] -= delta;
      }
      deltas.push(`δ=${delta}→c${next - 1}`);
      column = next;
    } while (owner[column] !== 0);
    do {
      const previous = way[column];
      owner[column] = owner[previous];
      column = previous;
    } while (column !== 0);
    const assignment = [];
    for (let j = 1; j <= n; j++) if (owner[j]) assignment.push(`r${owner[j] - 1}→c${j - 1}`);
    assignment.sort();
    rows.push([`r${row - 1}`, deltas.join(', '), `u = ${u.slice(1).join(' ')}`, `v = ${v.slice(1).join(' ')}`, assignment.join(' ')]);
  }
  const total = owner.slice(1).reduce((sum, r, j) => sum + (r ? cost[r - 1][j] : 0), 0);
  rows.push(['', `Σ u + Σ v = ${u.slice(1).reduce((a, b) => a + b, 0) + v.slice(1).reduce((a, b) => a + b, 0)} (LP duality)`, '', '', `cost = ${total}`]);
  return table({
    title: 'Hungarian algorithm on rows 9 2 7 8 · 6 4 3 7 · 5 8 1 8 · 7 6 9 4',
    subtitle: 'add one row at a time; raise potentials by δ until a free column is tight; c[i][j] − u[i] − v[j] ≥ 0 always',
    columns: ['row added', 'potential raises (δ, column reached)', 'row potentials', 'column potentials', 'assignment'],
    columnWidths: [90, 250, 140, 150, 230],
    rows,
    rowFills: { [rows.length - 1]: color.greenFill },
  });
}

function demandsTable() {
  const names = ['a', 'b', 'c'];
  const bounded = [[0, 1, 2, 5], [1, 2, 1, 3], [2, 0, 2, 4], [1, 0, 0, 2]];
  const excess = [0, 0, 0];
  const rows = bounded.map(([u, v, low, high]) => {
    excess[v] += low;
    excess[u] -= low;
    return [`${names[u]} → ${names[v]}`, `[${low}, ${high}]`, `capacity ${high - low}`, low ? `${names[v]} +${low}, ${names[u]} −${low}` : 'no lower bound'];
  });
  const extra = [];
  excess.forEach((e, v) => {
    if (e > 0) extra.push([`S' → ${names[v]}`, '', `capacity ${e}`, `${names[v]} received ${e} more than it sent`]);
    if (e < 0) extra.push([`${names[v]} → T'`, '', `capacity ${-e}`, `${names[v]} sent ${-e} more than it received`]);
  });
  const list = [...bounded.map(([u, v, low, high]) => [u, v, high - low])];
  const S = 3;
  const T = 4;
  extra.forEach((row) => {
    const [label] = row;
    const v = names.indexOf(label.startsWith("S'") ? label.slice(-1) : label[0]);
    const cap = Number(row[2].split(' ')[1]);
    list.push(label.startsWith("S'") ? [S, v, cap] : [v, T, cap]);
  });
  const g = network(5, list);
  const { total } = maxFlowInPlace(g, S, T);
  const required = excess.filter((e) => e > 0).reduce((a, b) => a + b, 0);
  const flows = bounded.map(([u, v, low], i) => `${names[u]}→${names[v]} = ${low + (list[i][2] - g.cap[2 * i])}`);
  const all = [...rows, ...extra, ['max flow S\' → T\'', '', `${total} of ${required}`, total === required ? 'saturated: feasible' : 'not saturated: infeasible']];
  all.push(['circulation', '', '', flows.join(', ')]);
  return table({
    title: 'Lower bounds: a → b [2, 5], b → c [1, 3], c → a [2, 4], b → a [0, 2]',
    subtitle: 'pay every lower bound up front, then let S\' and T\' repair the imbalance with an ordinary max flow',
    columns: ['edge', '[low, high]', 'in the new network', 'effect'],
    columnWidths: [150, 110, 170, 360],
    rows: all,
    rowFills: { [all.length - 2]: color.greenFill, [all.length - 1]: color.greenFill },
  });
}

function blossomTable() {
  const n = 6;
  const adjacency = [[1, 4], [0, 2], [1, 3, 5], [2, 4], [3, 0], [2]];
  const match = Array(n).fill(-1);
  const parent = Array(n).fill(-1);
  const base = [...Array(n).keys()];
  const used = Array(n).fill(false);
  const rows = [];
  const lca = (a, b) => {
    const seen = Array(n).fill(false);
    for (;;) {
      a = base[a];
      seen[a] = true;
      if (match[a] < 0) break;
      a = parent[match[a]];
    }
    for (;;) {
      b = base[b];
      if (seen[b]) return b;
      b = parent[match[b]];
    }
  };
  let inBlossom;
  const markPath = (v, b, child) => {
    while (base[v] !== b) {
      inBlossom[base[v]] = inBlossom[base[match[v]]] = true;
      parent[v] = child;
      child = match[v];
      v = parent[match[v]];
    }
  };
  const findPath = (root, events) => {
    used.fill(false);
    parent.fill(-1);
    for (let i = 0; i < n; i++) base[i] = i;
    used[root] = true;
    const queue = [root];
    while (queue.length) {
      const v = queue.shift();
      for (const to of adjacency[v]) {
        if (base[v] === base[to] || match[v] === to) continue;
        if (to === root || (match[to] >= 0 && parent[match[to]] >= 0)) {
          const b = lca(v, to);
          inBlossom = Array(n).fill(false);
          markPath(v, b, to);
          markPath(to, b, v);
          const members = [];
          for (let i = 0; i < n; i++) {
            if (inBlossom[base[i]]) {
              members.push(i);
              base[i] = b;
              if (!used[i]) {
                used[i] = true;
                queue.push(i);
              }
            }
          }
          events.push(`edge ${v}–${to} links two even vertices: contract {${[b, ...members].sort((x, y) => x - y).join(', ')}} into ${b}`);
        } else if (parent[to] < 0) {
          parent[to] = v;
          if (match[to] < 0) return to;
          events.push(`${to} is matched to ${match[to]}: tree grows ${v} → ${to} ⇒ ${match[to]}`);
          used[match[to]] = true;
          queue.push(match[to]);
        }
      }
    }
    return -1;
  };
  for (let root = 0; root < n; root++) {
    if (match[root] >= 0) continue;
    const events = [];
    let v = findPath(root, events);
    if (v < 0) {
      rows.push([String(root), events.join('; ') || '—', 'no augmenting path', '']);
      continue;
    }
    const path = [v];
    while (v >= 0) {
      const pv = parent[v];
      const next = match[pv];
      match[v] = pv;
      match[pv] = v;
      path.push(pv);
      if (next >= 0) path.push(next);
      v = next;
    }
    const pairs = [];
    for (let i = 0; i < n; i++) if (match[i] > i) pairs.push(`${i}–${match[i]}`);
    events.forEach((e) => rows.push([String(root), e, '', '']));
    rows.push([String(root), 'free vertex reached', `augment ${path.reverse().join(' ')}`, pairs.join(', ')]);
  }
  return table({
    title: 'Blossom algorithm: pentagon 0-1-2-3-4-0 with a tail 2-5',
    subtitle: 'BFS from each free root over alternating paths; an edge between two even vertices closes an odd cycle',
    columns: ['root', 'event', 'augmenting path', 'matching'],
    columnWidths: [60, 520, 150, 170],
    rows,
    rowFills: Object.fromEntries(rows.map((r, i) => [i, r[1].startsWith('edge') ? color.yellowFill : r[3] ? color.greenFill : color.background])),
  });
}

export default {
  [`${base}/08-general-matching/images/blossom.svg`]: blossomTable(),
  [`${base}/07-flows-with-demands/images/reduction.svg`]: demandsTable(),
  [`${base}/06-hungarian-algorithm/images/potentials.svg`]: hungarianTable(),
  [`${base}/05-bipartite-matching/images/kuhn.svg`]: kuhnTable(),
  [`${base}/04-min-cost-max-flow/images/shortest-paths.svg`]: minCostFlowTable(),
  [`${base}/03-min-cut/images/project-selection.svg`]: closureTable(),
  [`${base}/02-dinic/images/phases.svg`]: dinicTable(),
  [`${base}/01-max-flow-edmonds-karp/images/augmenting-paths.svg`]: edmondsKarpTable(),
};
