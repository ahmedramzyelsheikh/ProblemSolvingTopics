namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class DpBasics
{
    public static long CountDiceSums(int n, long mod)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var ways = new long[n + 1];
        ways[0] = 1 % mod;
        for (var s = 1; s <= n; s++)
            for (var d = 1; d <= 6 && d <= s; d++) ways[s] = (ways[s] + ways[s - d]) % mod;
        return ways[n];
    }

    public static int MinCoins(IReadOnlyList<int> coins, int target)
    {
        RequirePositive(coins);
        var best = Enumerable.Repeat(int.MaxValue, target + 1).ToArray();
        best[0] = 0;
        for (var s = 1; s <= target; s++)
            foreach (var c in coins)
                if (c <= s && best[s - c] != int.MaxValue) best[s] = Math.Min(best[s], best[s - c] + 1);
        return best[target] == int.MaxValue ? -1 : best[target];
    }

    public static long CountOrderedCoinSums(IReadOnlyList<int> coins, int target, long mod)
    {
        RequirePositive(coins);
        var ways = new long[target + 1];
        ways[0] = 1 % mod;
        for (var s = 1; s <= target; s++)
            foreach (var c in coins)
                if (c <= s) ways[s] = (ways[s] + ways[s - c]) % mod;
        return ways[target];
    }

    public static long CountCoinCombinations(IReadOnlyList<int> coins, int target, long mod)
    {
        RequirePositive(coins);
        var ways = new long[target + 1];
        ways[0] = 1 % mod;
        foreach (var c in coins)
            for (var s = c; s <= target; s++) ways[s] = (ways[s] + ways[s - c]) % mod;
        return ways[target];
    }

    public static int MinDigitRemovals(int n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var steps = new int[n + 1];
        for (var x = 1; x <= n; x++)
        {
            var best = int.MaxValue;
            for (var rest = x; rest > 0; rest /= 10)
            {
                var d = rest % 10;
                if (d > 0) best = Math.Min(best, steps[x - d] + 1);
            }
            steps[x] = best;
        }
        return steps[n];
    }

    private static void RequirePositive(IReadOnlyList<int> coins)
    {
        if (coins.Any(c => c <= 0)) throw new ArgumentException("Coin values must be positive.", nameof(coins));
    }
}
