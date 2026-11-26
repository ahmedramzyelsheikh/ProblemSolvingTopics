namespace ProblemSolving.Algorithms.Graphs;

public static class CycleDetection
{
    public static List<int>? FindDirected(IReadOnlyList<List<int>> graph)
    {
        var n = graph.Count;
        var state = new int[n];
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var next = new int[n];
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (state[root] != 0) continue;
            state[root] = 1;
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] < graph[u].Count)
                {
                    var v = graph[u][next[u]++];
                    if (state[v] == 1)
                    {
                        var cycle = new List<int>();
                        for (var x = u; x != v; x = parent[x]) cycle.Add(x);
                        cycle.Add(v);
                        cycle.Reverse();
                        return cycle;
                    }
                    if (state[v] == 0)
                    {
                        state[v] = 1;
                        parent[v] = u;
                        path.Add(v);
                    }
                }
                else
                {
                    state[u] = 2;
                    path.RemoveAt(path.Count - 1);
                }
            }
        }
        return null;
    }

    public static List<int>? FindUndirected(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var adjacency = new List<(int To, int Id)>[n];
        for (var i = 0; i < n; i++) adjacency[i] = [];
        for (var id = 0; id < edges.Count; id++)
        {
            var (u, v) = edges[id];
            GraphBuilder.CheckVertex(n, u);
            GraphBuilder.CheckVertex(n, v);
            if (u == v) return [u];
            adjacency[u].Add((v, id));
            adjacency[v].Add((u, id));
        }
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var parentEdge = Enumerable.Repeat(-1, n).ToArray();
        var depth = Enumerable.Repeat(-1, n).ToArray();
        var next = new int[n];
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (depth[root] != -1) continue;
            depth[root] = 0;
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] == adjacency[u].Count)
                {
                    path.RemoveAt(path.Count - 1);
                    continue;
                }
                var (v, id) = adjacency[u][next[u]++];
                if (id == parentEdge[u]) continue;
                if (depth[v] == -1)
                {
                    depth[v] = depth[u] + 1;
                    parent[v] = u;
                    parentEdge[v] = id;
                    path.Add(v);
                    continue;
                }
                if (depth[v] > depth[u]) continue;
                var cycle = new List<int>();
                for (var x = u; x != v; x = parent[x]) cycle.Add(x);
                cycle.Add(v);
                cycle.Reverse();
                return cycle;
            }
        }
        return null;
    }
}
