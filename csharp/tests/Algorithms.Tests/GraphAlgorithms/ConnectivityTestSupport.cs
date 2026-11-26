namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

internal static class ConnectivityTestSupport
{
    public static List<(int U, int V)> RandomEdges(int n, int m, Random random) =>
        Enumerable.Range(0, m).Select(_ => (random.Next(n), random.Next(n))).ToList();

    public static List<int>[] Directed(int n, IEnumerable<(int U, int V)> edges)
    {
        var graph = new List<int>[n];
        for (var i = 0; i < n; i++) graph[i] = [];
        foreach (var (u, v) in edges) graph[u].Add(v);
        return graph;
    }

    public static bool[,] Reach(int n, IReadOnlyList<(int U, int V)> edges, bool directed, int skipEdge = -1, int skipVertex = -1)
    {
        var r = new bool[n, n];
        for (var v = 0; v < n; v++) r[v, v] = v != skipVertex;
        for (var id = 0; id < edges.Count; id++)
        {
            if (id == skipEdge) continue;
            var (u, v) = edges[id];
            if (u == skipVertex || v == skipVertex) continue;
            r[u, v] = true;
            if (!directed) r[v, u] = true;
        }
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++)
                    if (r[i, k] && r[k, j]) r[i, j] = true;
        return r;
    }

    public static int CountComponents(int n, bool[,] r, int skipVertex = -1)
    {
        var seen = new bool[n];
        var count = 0;
        for (var v = 0; v < n; v++)
        {
            if (v == skipVertex || seen[v]) continue;
            count++;
            for (var u = 0; u < n; u++)
                if (r[v, u]) seen[u] = true;
        }
        return count;
    }
}
