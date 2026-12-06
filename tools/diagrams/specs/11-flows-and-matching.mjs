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

export default {
  [`${base}/01-max-flow-edmonds-karp/images/augmenting-paths.svg`]: edmondsKarpTable(),
};
