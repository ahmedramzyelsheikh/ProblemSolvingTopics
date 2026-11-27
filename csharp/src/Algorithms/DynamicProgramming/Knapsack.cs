namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class Knapsack
{
    public static long ZeroOne(IReadOnlyList<int> weights, IReadOnlyList<long> values, int capacity)
    {
        CheckItems(weights.Count, values.Count);
        var best = new long[capacity + 1];
        for (var i = 0; i < weights.Count; i++)
            for (var c = capacity; c >= weights[i]; c--) best[c] = Math.Max(best[c], best[c - weights[i]] + values[i]);
        return best[capacity];
    }

    public static List<int> ZeroOneChoice(IReadOnlyList<int> weights, IReadOnlyList<long> values, int capacity)
    {
        CheckItems(weights.Count, values.Count);
        var n = weights.Count;
        var best = new long[n + 1, capacity + 1];
        for (var i = 1; i <= n; i++)
            for (var c = 0; c <= capacity; c++)
            {
                best[i, c] = best[i - 1, c];
                if (weights[i - 1] <= c) best[i, c] = Math.Max(best[i, c], best[i - 1, c - weights[i - 1]] + values[i - 1]);
            }
        var chosen = new List<int>();
        for (int i = n, c = capacity; i > 0; i--)
        {
            if (best[i, c] == best[i - 1, c]) continue;
            chosen.Add(i - 1);
            c -= weights[i - 1];
        }
        chosen.Reverse();
        return chosen;
    }

    public static long Unbounded(IReadOnlyList<int> weights, IReadOnlyList<long> values, int capacity)
    {
        CheckItems(weights.Count, values.Count);
        var best = new long[capacity + 1];
        for (var c = 1; c <= capacity; c++)
            for (var i = 0; i < weights.Count; i++)
                if (weights[i] <= c) best[c] = Math.Max(best[c], best[c - weights[i]] + values[i]);
        return best[capacity];
    }

    public static long Bounded(IReadOnlyList<int> weights, IReadOnlyList<long> values, IReadOnlyList<int> counts, int capacity)
    {
        CheckItems(weights.Count, values.Count);
        CheckItems(weights.Count, counts.Count);
        var splitWeights = new List<int>();
        var splitValues = new List<long>();
        for (var i = 0; i < weights.Count; i++)
        {
            var left = counts[i];
            for (var take = 1; left > 0; take *= 2)
            {
                var part = Math.Min(take, left);
                splitWeights.Add(weights[i] * part);
                splitValues.Add(values[i] * part);
                left -= part;
            }
        }
        return ZeroOne(splitWeights, splitValues, capacity);
    }

    public static List<int> SubsetSums(IReadOnlyList<int> values)
    {
        if (values.Any(v => v < 0)) throw new ArgumentException("Values must be non-negative.", nameof(values));
        var total = values.Sum();
        var reachable = new bool[total + 1];
        reachable[0] = true;
        foreach (var v in values)
            for (var s = total; s >= v; s--) reachable[s] |= reachable[s - v];
        return Enumerable.Range(1, total).Where(s => reachable[s]).ToList();
    }

    public static long ByValue(IReadOnlyList<long> weights, IReadOnlyList<int> values, long capacity)
    {
        CheckItems(weights.Count, values.Count);
        var total = values.Sum();
        var lightest = Enumerable.Repeat(long.MaxValue, total + 1).ToArray();
        lightest[0] = 0;
        for (var i = 0; i < weights.Count; i++)
            for (var s = total; s >= values[i]; s--)
                if (lightest[s - values[i]] != long.MaxValue) lightest[s] = Math.Min(lightest[s], lightest[s - values[i]] + weights[i]);
        for (var s = total; s > 0; s--)
            if (lightest[s] <= capacity) return s;
        return 0;
    }

    private static void CheckItems(int a, int b)
    {
        if (a != b) throw new ArgumentException("Every item needs a weight and a value.");
    }
}
