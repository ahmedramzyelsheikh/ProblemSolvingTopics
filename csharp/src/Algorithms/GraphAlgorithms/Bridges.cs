namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record BridgesAndCuts(List<int> Bridges, List<int> ArticulationPoints);

public static class Bridges
{
    internal static List<(int To, int Id)>[] Incidence(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var incident = new List<(int To, int Id)>[n];
        for (var i = 0; i < n; i++) incident[i] = [];
        for (var id = 0; id < edges.Count; id++)
        {
            var (u, v) = edges[id];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new ArgumentOutOfRangeException(nameof(edges), "Vertex out of range.");
            incident[u].Add((v, id));
            if (u != v) incident[v].Add((u, id));
        }
        return incident;
    }

    public static BridgesAndCuts Find(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var graph = Incidence(n, edges);
        var tin = Enumerable.Repeat(-1, n).ToArray();
        var low = new int[n];
        var parentEdge = Enumerable.Repeat(-1, n).ToArray();
        var next = new int[n];
        var children = new int[n];
        var cut = new bool[n];
        var bridges = new List<int>();
        var timer = 0;
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (tin[root] != -1) continue;
            tin[root] = low[root] = timer++;
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] < graph[u].Count)
                {
                    var (v, id) = graph[u][next[u]++];
                    if (id == parentEdge[u]) continue;
                    if (tin[v] != -1)
                    {
                        low[u] = Math.Min(low[u], tin[v]);
                        continue;
                    }
                    parentEdge[v] = id;
                    tin[v] = low[v] = timer++;
                    children[u]++;
                    path.Add(v);
                    continue;
                }
                path.RemoveAt(path.Count - 1);
                if (path.Count == 0)
                {
                    if (children[u] >= 2) cut[u] = true;
                    continue;
                }
                var p = path[^1];
                low[p] = Math.Min(low[p], low[u]);
                if (low[u] > tin[p]) bridges.Add(parentEdge[u]);
                if (low[u] >= tin[p] && p != root) cut[p] = true;
            }
        }
        bridges.Sort();
        return new BridgesAndCuts(bridges, Enumerable.Range(0, n).Where(v => cut[v]).ToList());
    }
}
