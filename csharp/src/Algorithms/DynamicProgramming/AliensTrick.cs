namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class AliensTrick
{
    public static (long Value, int Count) BestSubarraysWithPenalty(IReadOnlyList<long> a, long penalty)
    {
        (long Value, int Count) outside = (0, 0), inside = (0, 0);
        var hasInside = false;
        static bool Better((long Value, int Count) x, (long Value, int Count) y) => x.Value > y.Value || (x.Value == y.Value && x.Count < y.Count);
        foreach (var x in a)
        {
            var extend = (inside.Value + x, inside.Count);
            var start = (outside.Value + x - penalty, outside.Count + 1);
            var nextInside = hasInside && Better(extend, start) ? extend : start;
            var nextOutside = hasInside && Better(inside, outside) ? inside : outside;
            inside = nextInside;
            outside = nextOutside;
            hasInside = true;
        }
        return hasInside && Better(inside, outside) ? inside : outside;
    }

    public static long MaxSumAtMostKSubarrays(IReadOnlyList<long> a, int k)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(k);
        if (k == 0 || a.Count == 0) return 0;
        var free = BestSubarraysWithPenalty(a, 0);
        if (free.Count <= k) return free.Value;
        long lo = 0, hi = a.Sum(Math.Abs) + 1;
        while (lo < hi)
        {
            var mid = lo + (hi - lo) / 2;
            if (BestSubarraysWithPenalty(a, mid).Count <= k) hi = mid;
            else lo = mid + 1;
        }
        return BestSubarraysWithPenalty(a, lo).Value + lo * k;
    }
}
