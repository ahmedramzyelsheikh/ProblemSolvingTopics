namespace ProblemSolving.Algorithms.CoreTechniques;

public static class SlidingWindow
{
    public static long[] Max(IReadOnlyList<long> a, int k) => Extremes(a, k, (back, current) => back <= current);

    public static long[] Min(IReadOnlyList<long> a, int k) => Extremes(a, k, (back, current) => back >= current);

    public static int LongestUniqueSubstring(string s)
    {
        var nextAllowed = new Dictionary<char, int>();
        int left = 0, best = 0;
        for (var right = 0; right < s.Length; right++)
        {
            if (nextAllowed.TryGetValue(s[right], out var allowed)) left = Math.Max(left, allowed);
            nextAllowed[s[right]] = right + 1;
            best = Math.Max(best, right - left + 1);
        }
        return best;
    }

    public static int ShortestSubarrayWithSumAtLeast(IReadOnlyList<long> positive, long target)
    {
        var best = int.MaxValue;
        long sum = 0;
        var left = 0;
        for (var right = 0; right < positive.Count; right++)
        {
            sum += positive[right];
            while (left <= right && sum >= target)
            {
                best = Math.Min(best, right - left + 1);
                sum -= positive[left++];
            }
        }
        return best == int.MaxValue ? 0 : best;
    }

    public static int LongestSubarrayWithRangeAtMost(IReadOnlyList<long> a, long limit)
    {
        var maxima = new LinkedList<int>();
        var minima = new LinkedList<int>();
        int left = 0, best = 0;
        for (var right = 0; right < a.Count; right++)
        {
            while (maxima.Count > 0 && a[maxima.Last!.Value] <= a[right]) maxima.RemoveLast();
            maxima.AddLast(right);
            while (minima.Count > 0 && a[minima.Last!.Value] >= a[right]) minima.RemoveLast();
            minima.AddLast(right);
            while (a[maxima.First!.Value] - a[minima.First!.Value] > limit)
            {
                left++;
                if (maxima.First.Value < left) maxima.RemoveFirst();
                if (minima.First.Value < left) minima.RemoveFirst();
            }
            best = Math.Max(best, right - left + 1);
        }
        return best;
    }

    public static long CountSubarraysWithAtMostKDistinct(IReadOnlyList<long> a, int k)
    {
        var count = new Dictionary<long, int>();
        int distinct = 0, left = 0;
        long total = 0;
        for (var right = 0; right < a.Count; right++)
        {
            count[a[right]] = count.GetValueOrDefault(a[right]) + 1;
            if (count[a[right]] == 1) distinct++;
            while (distinct > k)
            {
                if (--count[a[left]] == 0) distinct--;
                left++;
            }
            total += right + 1 - left;
        }
        return total;
    }

    public static long CountSubarraysWithExactlyKDistinct(IReadOnlyList<long> a, int k) =>
        k == 0 ? 0 : CountSubarraysWithAtMostKDistinct(a, k) - CountSubarraysWithAtMostKDistinct(a, k - 1);

    private static long[] Extremes(IReadOnlyList<long> a, int k, Func<long, long, bool> dominated)
    {
        if (k <= 0 || k > a.Count) throw new ArgumentOutOfRangeException(nameof(k), "Window size must be in [1, n].");
        var window = new LinkedList<int>();
        var result = new long[a.Count - k + 1];
        for (var i = 0; i < a.Count; i++)
        {
            while (window.Count > 0 && dominated(a[window.Last!.Value], a[i])) window.RemoveLast();
            window.AddLast(i);
            if (window.First!.Value + k <= i) window.RemoveFirst();
            if (i + 1 >= k) result[i + 1 - k] = a[window.First.Value];
        }
        return result;
    }
}
