namespace ProblemSolving.Algorithms.Flows;

public static class GeneralMatching
{
    /// <summary>
    /// Edmonds' blossom algorithm: maximum matching in any graph, O(V³). Returns match[v] = partner of v, or −1.
    /// </summary>
    public static int[] Solve(int n, IReadOnlyList<IReadOnlyList<int>> adjacency)
    {
        var match = Enumerable.Repeat(-1, n).ToArray();
        var parent = new int[n];
        var baseOf = new int[n];
        var used = new bool[n];
        var inBlossom = new bool[n];

        int Lca(int a, int b)
        {
            var seen = new bool[n];
            while (true)
            {
                a = baseOf[a];
                seen[a] = true;
                if (match[a] < 0) break;
                a = parent[match[a]];
            }
            while (true)
            {
                b = baseOf[b];
                if (seen[b]) return b;
                b = parent[match[b]];
            }
        }

        void MarkPath(int v, int b, int child)
        {
            while (baseOf[v] != b)
            {
                inBlossom[baseOf[v]] = inBlossom[baseOf[match[v]]] = true;
                parent[v] = child;
                child = match[v];
                v = parent[match[v]];
            }
        }

        int FindPath(int root)
        {
            Array.Clear(used);
            Array.Fill(parent, -1);
            for (var i = 0; i < n; i++) baseOf[i] = i;
            used[root] = true;
            var queue = new Queue<int>();
            queue.Enqueue(root);
            while (queue.Count > 0)
            {
                var v = queue.Dequeue();
                foreach (var to in adjacency[v])
                {
                    if (baseOf[v] == baseOf[to] || match[v] == to) continue;
                    if (to == root || (match[to] >= 0 && parent[match[to]] >= 0))
                    {
                        var currentBase = Lca(v, to);
                        Array.Clear(inBlossom);
                        MarkPath(v, currentBase, to);
                        MarkPath(to, currentBase, v);
                        for (var i = 0; i < n; i++)
                        {
                            if (!inBlossom[baseOf[i]]) continue;
                            baseOf[i] = currentBase;
                            if (used[i]) continue;
                            used[i] = true;
                            queue.Enqueue(i);
                        }
                    }
                    else if (parent[to] < 0)
                    {
                        parent[to] = v;
                        if (match[to] < 0) return to;
                        used[match[to]] = true;
                        queue.Enqueue(match[to]);
                    }
                }
            }
            return -1;
        }

        for (var root = 0; root < n; root++)
        {
            if (match[root] >= 0) continue;
            var v = FindPath(root);
            while (v >= 0)
            {
                var pv = parent[v];
                var next = match[pv];
                match[v] = pv;
                match[pv] = v;
                v = next;
            }
        }
        return match;
    }

    public static int Size(int[] match) => match.Count(partner => partner >= 0) / 2;
}
