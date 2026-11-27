namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class MonotonicQueueDp
{
    public static long JumpGameMaxScore(IReadOnlyList<long> a, int k)
    {
        if (a.Count == 0) throw new ArgumentException("Empty array.", nameof(a));
        ArgumentOutOfRangeException.ThrowIfLessThan(k, 1);
        var n = a.Count;
        var best = new long[n];
        var window = new LinkedList<int>();
        best[0] = a[0];
        window.AddLast(0);
        for (var i = 1; i < n; i++)
        {
            while (window.First!.Value < i - k) window.RemoveFirst();
            best[i] = a[i] + best[window.First.Value];
            while (window.Count > 0 && best[window.Last!.Value] <= best[i]) window.RemoveLast();
            window.AddLast(i);
        }
        return best[n - 1];
    }

    public static long BoundedKnapsack(IReadOnlyList<int> weights, IReadOnlyList<long> values, IReadOnlyList<int> counts, int capacity)
    {
        if (weights.Count != values.Count || weights.Count != counts.Count) throw new ArgumentException("One value and count per weight.");
        var best = new long[capacity + 1];
        var next = new long[capacity + 1];
        var window = new LinkedList<(int T, long Key)>();
        for (var item = 0; item < weights.Count; item++)
        {
            int w = weights[item], c = counts[item];
            var v = values[item];
            if (w <= 0) throw new ArgumentException("Weights must be positive.", nameof(weights));
            for (var r = 0; r < w && r <= capacity; r++)
            {
                window.Clear();
                for (var t = 0; r + t * w <= capacity; t++)
                {
                    var key = best[r + t * w] - t * v;
                    while (window.Count > 0 && window.Last!.Value.Key <= key) window.RemoveLast();
                    window.AddLast((t, key));
                    while (window.First!.Value.T < t - c) window.RemoveFirst();
                    next[r + t * w] = window.First.Value.Key + t * v;
                }
            }
            (best, next) = (next, best);
        }
        return best[capacity];
    }
}
