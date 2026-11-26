namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record AllPairs(long[,] Distance, int[,] Next);

public static class FloydWarshall
{
    public static AllPairs Run(int n, IEnumerable<WeightedEdge> edges)
    {
        var d = new long[n, n];
        var next = new int[n, n];
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++)
            {
                d[i, j] = i == j ? 0 : Weighted.Unreachable;
                next[i, j] = i == j ? i : -1;
            }
        foreach (var e in edges)
        {
            if (e.Weight >= d[e.From, e.To]) continue;
            d[e.From, e.To] = e.Weight;
            next[e.From, e.To] = e.To;
        }
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
            {
                if (d[i, k] == Weighted.Unreachable) continue;
                for (var j = 0; j < n; j++)
                {
                    if (d[k, j] == Weighted.Unreachable || d[i, k] + d[k, j] >= d[i, j]) continue;
                    d[i, j] = d[i, k] + d[k, j];
                    next[i, j] = next[i, k];
                }
            }
        var negative = Enumerable.Range(0, n).Select(k => d[k, k] < 0).ToArray();
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++)
                for (var k = 0; k < n; k++)
                {
                    if (!negative[k] || d[i, k] == Weighted.Unreachable || d[k, j] == Weighted.Unreachable) continue;
                    d[i, j] = Weighted.NegativeInfinity;
                    next[i, j] = -1;
                    break;
                }
        return new AllPairs(d, next);
    }

    public static List<int> Path(AllPairs pairs, int from, int to)
    {
        var d = pairs.Distance[from, to];
        if (d == Weighted.Unreachable || d == Weighted.NegativeInfinity) return [];
        var path = new List<int> { from };
        for (var v = from; v != to;)
        {
            v = pairs.Next[v, to];
            path.Add(v);
        }
        return path;
    }

    public static bool[,] TransitiveClosure(bool[,] adjacency)
    {
        var n = adjacency.GetLength(0);
        var reach = (bool[,])adjacency.Clone();
        for (var v = 0; v < n; v++) reach[v, v] = true;
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
            {
                if (!reach[i, k]) continue;
                for (var j = 0; j < n; j++)
                    if (reach[k, j]) reach[i, j] = true;
            }
        return reach;
    }
}
