namespace ProblemSolving.Algorithms.GraphAlgorithms;

public static class Johnson
{
    public static long[]? Potentials(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var extended = edges.Concat(Enumerable.Range(0, n).Select(v => new WeightedEdge(n, v, 0))).ToList();
        var result = BellmanFord.Run(n + 1, extended, n);
        return result.NegativeCycle ? null : result.Distance[..n];
    }

    public static long[][]? AllPairs(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var h = Potentials(n, edges);
        if (h is null) return null;
        var reweighted = Weighted.Graph(n, edges.Select(e => e with { Weight = e.Weight + h[e.From] - h[e.To] }), true);
        var distance = new long[n][];
        for (var s = 0; s < n; s++)
        {
            var row = Dijkstra.Run(reweighted, s).Distance;
            for (var v = 0; v < n; v++)
                if (row[v] != Weighted.Unreachable) row[v] += h[v] - h[s];
            distance[s] = row;
        }
        return distance;
    }
}
