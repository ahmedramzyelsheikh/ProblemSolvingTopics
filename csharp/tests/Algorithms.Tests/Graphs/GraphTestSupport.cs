namespace ProblemSolving.Algorithms.Tests.Graphs;

internal static class GraphTestSupport
{
    public static List<(int U, int V)> RandomEdges(int n, int m, Random random) =>
        Enumerable.Range(0, m).Select(_ => (random.Next(n), random.Next(n))).ToList();

    public static int[,] FloydWarshall(IReadOnlyList<List<int>> graph)
    {
        var n = graph.Count;
        const int inf = 1 << 29;
        var d = new int[n, n];
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++) d[i, j] = i == j ? 0 : inf;
        for (var v = 0; v < n; v++)
            foreach (var u in graph[v]) d[v, u] = Math.Min(d[v, u], 1);
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++) d[i, j] = Math.Min(d[i, j], d[i, k] + d[k, j]);
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++)
                if (d[i, j] >= inf) d[i, j] = -1;
        return d;
    }

    public static bool HasEdge(IReadOnlyList<List<int>> graph, int u, int v) => graph[u].Contains(v);
}
