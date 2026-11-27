namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class IntervalDp
{
    public static (long Cost, string Order) MatrixChain(IReadOnlyList<long> dims)
    {
        if (dims.Count < 2) throw new ArgumentException("Need at least one matrix.", nameof(dims));
        var n = dims.Count - 1;
        var cost = new long[n, n];
        var split = new int[n, n];
        for (var length = 2; length <= n; length++)
            for (var i = 0; i + length <= n; i++)
            {
                var j = i + length - 1;
                cost[i, j] = long.MaxValue;
                for (var k = i; k < j; k++)
                {
                    var candidate = cost[i, k] + cost[k + 1, j] + dims[i] * dims[k + 1] * dims[j + 1];
                    if (candidate < cost[i, j])
                    {
                        cost[i, j] = candidate;
                        split[i, j] = k;
                    }
                }
            }
        string Render(int i, int j) => i == j ? $"A{i + 1}" : $"({Render(i, split[i, j])}{Render(split[i, j] + 1, j)})";
        return (cost[0, n - 1], Render(0, n - 1));
    }

    public static long MergePiles(IReadOnlyList<long> piles)
    {
        var n = piles.Count;
        if (n == 0) return 0;
        var prefix = new long[n + 1];
        for (var i = 0; i < n; i++) prefix[i + 1] = prefix[i] + piles[i];
        var cost = new long[n, n];
        for (var length = 2; length <= n; length++)
            for (var i = 0; i + length <= n; i++)
            {
                var j = i + length - 1;
                var best = long.MaxValue;
                for (var k = i; k < j; k++) best = Math.Min(best, cost[i, k] + cost[k + 1, j]);
                cost[i, j] = best + prefix[j + 1] - prefix[i];
            }
        return cost[0, n - 1];
    }

    public static long RemovalGame(IReadOnlyList<long> a)
    {
        var n = a.Count;
        if (n == 0) return 0;
        var diff = new long[n, n];
        for (var i = 0; i < n; i++) diff[i, i] = a[i];
        for (var length = 2; length <= n; length++)
            for (var i = 0; i + length <= n; i++)
            {
                var j = i + length - 1;
                diff[i, j] = Math.Max(a[i] - diff[i + 1, j], a[j] - diff[i, j - 1]);
            }
        return (a.Sum() + diff[0, n - 1]) / 2;
    }
}
