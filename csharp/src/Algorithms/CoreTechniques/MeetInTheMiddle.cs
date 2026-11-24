using System.Numerics;

namespace ProblemSolving.Algorithms.CoreTechniques;

public static class MeetInTheMiddle
{
    public static long[] SubsetSums(IReadOnlyList<long> a)
    {
        if (a.Count > 25) throw new ArgumentException("At most 25 elements.", nameof(a));
        var sums = new long[1 << a.Count];
        for (var mask = 1; mask < sums.Length; mask++)
        {
            var bit = BitOperations.TrailingZeroCount(mask);
            sums[mask] = sums[mask & (mask - 1)] + a[bit];
        }
        return sums;
    }

    public static long CountSubsetsWithSum(IReadOnlyList<long> a, long target)
    {
        var (left, right) = HalfSums(a);
        Array.Sort(right);
        long count = 0;
        foreach (var s in left)
        {
            count += BinarySearch.UpperBound(right, target - s) - BinarySearch.LowerBound(right, target - s);
        }
        return count;
    }

    public static long ClosestSubsetSum(IReadOnlyList<long> a, long goal)
    {
        var (left, right) = HalfSums(a);
        Array.Sort(left);
        Array.Sort(right);
        var best = Math.Abs(goal);
        int i = 0, j = right.Length;
        while (i < left.Length && j > 0)
        {
            var sum = left[i] + right[j - 1];
            best = Math.Min(best, Math.Abs(sum - goal));
            if (sum < goal) i++;
            else if (sum > goal) j--;
            else return 0;
        }
        return best;
    }

    public static long MaxSubsetSumMod(IReadOnlyList<long> a, long m)
    {
        if (m <= 0) throw new ArgumentOutOfRangeException(nameof(m), "Modulus must be positive.");
        var (left, right) = HalfSums(a);
        for (var i = 0; i < left.Length; i++) left[i] = (left[i] % m + m) % m;
        for (var i = 0; i < right.Length; i++) right[i] = (right[i] % m + m) % m;
        Array.Sort(right);
        long best = 0;
        foreach (var x in left)
        {
            var index = BinarySearch.LowerBound(right, m - x);
            if (index > 0) best = Math.Max(best, x + right[index - 1]);
            best = Math.Max(best, (x + right[^1]) % m);
        }
        return best;
    }

    private static (long[] Left, long[] Right) HalfSums(IReadOnlyList<long> a)
    {
        if (a.Count > 50) throw new ArgumentException("At most 50 elements.", nameof(a));
        var middle = a.Count / 2;
        return (SubsetSums(a.Take(middle).ToArray()), SubsetSums(a.Skip(middle).ToArray()));
    }
}
