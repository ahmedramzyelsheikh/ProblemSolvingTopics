using System.Numerics;

namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class BitmaskDp
{
    public static long TspMinCycle(IReadOnlyList<long[]> dist)
    {
        var n = dist.Count;
        if (n == 0) throw new ArgumentException("No cities.", nameof(dist));
        if (n == 1) return 0;
        const long none = long.MaxValue / 4;
        var full = 1 << n;
        var best = new long[full, n];
        for (var m = 0; m < full; m++)
            for (var v = 0; v < n; v++) best[m, v] = none;
        best[1, 0] = 0;
        for (var mask = 1; mask < full; mask += 2)
            for (var v = 0; v < n; v++)
            {
                if (best[mask, v] == none) continue;
                for (var w = 0; w < n; w++)
                {
                    if ((mask >> w & 1) == 1 || dist[v][w] < 0) continue;
                    var next = mask | 1 << w;
                    best[next, w] = Math.Min(best[next, w], best[mask, v] + dist[v][w]);
                }
            }
        var answer = none;
        for (var v = 1; v < n; v++)
            if (best[full - 1, v] != none && dist[v][0] >= 0) answer = Math.Min(answer, best[full - 1, v] + dist[v][0]);
        return answer == none ? -1 : answer;
    }

    public static long CountHamiltonianPaths(IReadOnlyList<List<int>> outgoing, long mod)
    {
        var n = outgoing.Count;
        if (n == 0) return 0;
        var full = 1 << n;
        var ways = new long[full, n];
        ways[1, 0] = 1 % mod;
        for (var mask = 1; mask < full; mask += 2)
        {
            if ((mask >> (n - 1) & 1) == 1 && mask != full - 1) continue;
            for (var v = 0; v < n; v++)
            {
                if (ways[mask, v] == 0) continue;
                foreach (var w in outgoing[v])
                {
                    if ((mask >> w & 1) == 1) continue;
                    var next = mask | 1 << w;
                    ways[next, w] = (ways[next, w] + ways[mask, v]) % mod;
                }
            }
        }
        return ways[full - 1, n - 1];
    }

    public static int MinRides(IReadOnlyList<int> weights, int capacity)
    {
        var n = weights.Count;
        if (weights.Any(w => w > capacity)) throw new ArgumentException("A person is heavier than the capacity.", nameof(weights));
        if (n == 0) return 0;
        var full = 1 << n;
        var best = Enumerable.Repeat((Rides: n + 1, Load: 0), full).ToArray();
        best[0] = (1, 0);
        for (var mask = 1; mask < full; mask++)
            for (var p = 0; p < n; p++)
            {
                if ((mask >> p & 1) == 0) continue;
                var option = best[mask ^ 1 << p];
                option = option.Load + weights[p] <= capacity ? (option.Rides, option.Load + weights[p]) : (option.Rides + 1, weights[p]);
                if (option.Rides < best[mask].Rides || (option.Rides == best[mask].Rides && option.Load < best[mask].Load)) best[mask] = option;
            }
        return best[full - 1].Rides;
    }

    public static long MinAssignment(IReadOnlyList<long[]> cost)
    {
        var n = cost.Count;
        var full = 1 << n;
        var best = Enumerable.Repeat(long.MaxValue, full).ToArray();
        best[0] = 0;
        for (var mask = 0; mask < full; mask++)
        {
            if (best[mask] == long.MaxValue) continue;
            var row = BitOperations.PopCount((uint)mask);
            if (row == n) continue;
            for (var column = 0; column < n; column++)
            {
                if ((mask >> column & 1) == 1) continue;
                var next = mask | 1 << column;
                best[next] = Math.Min(best[next], best[mask] + cost[row][column]);
            }
        }
        return best[full - 1];
    }
}
