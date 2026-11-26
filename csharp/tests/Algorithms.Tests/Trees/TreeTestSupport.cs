namespace ProblemSolving.Algorithms.Tests.Trees;

internal static class TreeTestSupport
{
    public static List<(int U, int V)> RandomTreeEdges(int n, Random random)
    {
        var label = Enumerable.Range(0, n).OrderBy(_ => random.Next()).ToArray();
        var edges = new List<(int U, int V)>();
        for (var v = 1; v < n; v++) edges.Add((label[random.Next(v)], label[v]));
        return edges;
    }

    public static int[,] AllPairsDistances(IReadOnlyList<List<int>> adjacency)
    {
        var n = adjacency.Count;
        var d = new int[n, n];
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++) d[i, j] = i == j ? 0 : 1 << 29;
        for (var v = 0; v < n; v++)
            foreach (var u in adjacency[v]) d[v, u] = 1;
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++) d[i, j] = Math.Min(d[i, j], d[i, k] + d[k, j]);
        return d;
    }
}
