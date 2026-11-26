using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

internal static class WeightedTestSupport
{
    public static List<WeightedEdge> RandomEdges(int n, int m, long low, long high, Random random) =>
        Enumerable.Range(0, m).Select(_ => new WeightedEdge(random.Next(n), random.Next(n), random.NextInt64(low, high + 1))).ToList();

    public static long[,] RelaxAllPairs(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var d = new long[n, n];
        for (var s = 0; s < n; s++)
        {
            for (var v = 0; v < n; v++) d[s, v] = s == v ? 0 : Weighted.Unreachable;
            for (var round = 0; round < n; round++)
                foreach (var e in edges)
                    if (d[s, e.From] != Weighted.Unreachable && d[s, e.From] + e.Weight < d[s, e.To]) d[s, e.To] = d[s, e.From] + e.Weight;
        }
        return d;
    }

    public static bool[,] Reachability(int n, IEnumerable<WeightedEdge> edges)
    {
        var r = new bool[n, n];
        for (var v = 0; v < n; v++) r[v, v] = true;
        foreach (var e in edges) r[e.From, e.To] = true;
        for (var k = 0; k < n; k++)
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++)
                    if (r[i, k] && r[k, j]) r[i, j] = true;
        return r;
    }

    public static bool[] OnNegativeCycle(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var result = new bool[n];
        for (var s = 0; s < n; s++)
        {
            var walk = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
            walk[s] = 0;
            for (var step = 0; step < 2 * n + 2; step++)
            {
                var next = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
                foreach (var e in edges)
                    if (walk[e.From] != Weighted.Unreachable) next[e.To] = Math.Min(next[e.To], walk[e.From] + e.Weight);
                walk = next;
                if (walk[s] != Weighted.Unreachable && walk[s] < 0) result[s] = true;
            }
        }
        return result;
    }

    public static long Cheapest(IEnumerable<WeightedEdge> edges, int from, int to)
    {
        var matching = edges.Where(e => e.From == from && e.To == to).Select(e => e.Weight).ToList();
        return matching.Count == 0 ? Weighted.Unreachable : matching.Min();
    }

    public static long[] Row(long[,] matrix, int row) =>
        Enumerable.Range(0, matrix.GetLength(1)).Select(j => matrix[row, j]).ToArray();
}
