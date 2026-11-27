namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class DivideAndConquerDp
{
    public static long PartitionMinCost(int n, int groups, Func<int, int, long> cost)
    {
        if (groups < 1 || groups > n) throw new ArgumentOutOfRangeException(nameof(groups), "Need 1 ≤ groups ≤ n.");
        const long none = long.MaxValue;
        var previous = Enumerable.Repeat(none, n + 1).ToArray();
        var current = new long[n + 1];
        for (var j = 1; j <= n; j++) previous[j] = cost(0, j);
        void Solve(int lo, int hi, int optLo, int optHi)
        {
            if (lo > hi) return;
            var mid = lo + (hi - lo) / 2;
            var best = none;
            var bestSplit = optLo;
            for (var i = optLo; i <= Math.Min(mid - 1, optHi); i++)
            {
                if (previous[i] == none) continue;
                var candidate = previous[i] + cost(i, mid);
                if (candidate < best)
                {
                    best = candidate;
                    bestSplit = i;
                }
            }
            current[mid] = best;
            Solve(lo, mid - 1, optLo, bestSplit);
            Solve(mid + 1, hi, bestSplit, optHi);
        }
        for (var g = 2; g <= groups; g++)
        {
            Array.Fill(current, none);
            Solve(g, n, g - 1, n - 1);
            (previous, current) = (current, previous);
        }
        return previous[n];
    }

    public static long MinSumOfSquaredGroups(IReadOnlyList<long> a, int groups)
    {
        var prefix = new long[a.Count + 1];
        for (var i = 0; i < a.Count; i++) prefix[i + 1] = prefix[i] + a[i];
        return PartitionMinCost(a.Count, groups, (i, j) => (prefix[j] - prefix[i]) * (prefix[j] - prefix[i]));
    }
}
