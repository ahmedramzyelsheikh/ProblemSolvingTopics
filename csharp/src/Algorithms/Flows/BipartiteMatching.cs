namespace ProblemSolving.Algorithms.Flows;

/// <summary>A matching between left vertices 0 .. L − 1 and right vertices 0 .. R − 1 (−1 = unmatched).</summary>
public sealed record BipartiteMatching(int Size, int[] MatchLeft, int[] MatchRight)
{
    /// <summary>Kuhn's algorithm: one augmenting-path DFS per left vertex, O(V·E).</summary>
    public static BipartiteMatching Kuhn(int left, int right, IReadOnlyList<IReadOnlyList<int>> adjacency)
    {
        var matchLeft = Enumerable.Repeat(-1, left).ToArray();
        var matchRight = Enumerable.Repeat(-1, right).ToArray();
        var visited = Enumerable.Repeat(-1, left).ToArray();
        bool TryAugment(int u, int stamp)
        {
            if (visited[u] == stamp) return false;
            visited[u] = stamp;
            foreach (var v in adjacency[u])
            {
                if (matchRight[v] >= 0 && !TryAugment(matchRight[v], stamp)) continue;
                matchLeft[u] = v;
                matchRight[v] = u;
                return true;
            }
            return false;
        }
        var size = 0;
        for (var u = 0; u < left; u++)
        {
            if (TryAugment(u, u)) size++;
        }
        return new BipartiteMatching(size, matchLeft, matchRight);
    }

    /// <summary>Hopcroft–Karp: BFS layers from all free left vertices, then disjoint augmenting paths, O(E√V).</summary>
    public static BipartiteMatching HopcroftKarp(int left, int right, IReadOnlyList<IReadOnlyList<int>> adjacency)
    {
        var matchLeft = Enumerable.Repeat(-1, left).ToArray();
        var matchRight = Enumerable.Repeat(-1, right).ToArray();
        var layer = new int[left];
        var next = new int[left];
        bool Bfs()
        {
            var queue = new Queue<int>();
            var found = false;
            for (var u = 0; u < left; u++)
            {
                layer[u] = matchLeft[u] < 0 ? 0 : -1;
                if (layer[u] == 0) queue.Enqueue(u);
            }
            while (queue.Count > 0)
            {
                var u = queue.Dequeue();
                foreach (var v in adjacency[u])
                {
                    var w = matchRight[v];
                    if (w < 0) found = true;
                    else if (layer[w] < 0)
                    {
                        layer[w] = layer[u] + 1;
                        queue.Enqueue(w);
                    }
                }
            }
            return found;
        }
        bool Dfs(int u)
        {
            for (; next[u] < adjacency[u].Count; next[u]++)
            {
                var v = adjacency[u][next[u]];
                var w = matchRight[v];
                if (w >= 0 && (layer[w] != layer[u] + 1 || !Dfs(w))) continue;
                matchLeft[u] = v;
                matchRight[v] = u;
                return true;
            }
            layer[u] = -1;
            return false;
        }
        var size = 0;
        while (Bfs())
        {
            Array.Clear(next);
            for (var u = 0; u < left; u++)
            {
                if (matchLeft[u] < 0 && Dfs(u)) size++;
            }
        }
        return new BipartiteMatching(size, matchLeft, matchRight);
    }

    /// <summary>König: a minimum vertex cover (left part, right part) built from this maximum matching.</summary>
    public (List<int> Left, List<int> Right) MinimumVertexCover(IReadOnlyList<IReadOnlyList<int>> adjacency)
    {
        var seenLeft = new bool[MatchLeft.Length];
        var seenRight = new bool[MatchRight.Length];
        var queue = new Queue<int>();
        for (var u = 0; u < MatchLeft.Length; u++)
        {
            if (MatchLeft[u] >= 0) continue;
            seenLeft[u] = true;
            queue.Enqueue(u);
        }
        while (queue.Count > 0)
        {
            var u = queue.Dequeue();
            foreach (var v in adjacency[u])
            {
                if (seenRight[v] || MatchLeft[u] == v) continue;
                seenRight[v] = true;
                var w = MatchRight[v];
                if (w < 0 || seenLeft[w]) continue;
                seenLeft[w] = true;
                queue.Enqueue(w);
            }
        }
        return (Enumerable.Range(0, MatchLeft.Length).Where(u => !seenLeft[u]).ToList(),
                Enumerable.Range(0, MatchRight.Length).Where(v => seenRight[v]).ToList());
    }
}
