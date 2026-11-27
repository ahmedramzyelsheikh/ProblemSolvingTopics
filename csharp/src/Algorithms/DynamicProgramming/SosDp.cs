using System.Numerics;

namespace ProblemSolving.Algorithms.DynamicProgramming;

public sealed record BitCounts(long[] Subsets, long[] Supersets, long[] Intersecting);

public static class SosDp
{
    public static void SumOverSubsets(long[] f)
    {
        var bits = BitCount(f.Length);
        for (var b = 0; b < bits; b++)
            for (var mask = 0; mask < f.Length; mask++)
                if ((mask >> b & 1) == 1) f[mask] += f[mask ^ 1 << b];
    }

    public static void SumOverSupersets(long[] f)
    {
        var bits = BitCount(f.Length);
        for (var b = 0; b < bits; b++)
            for (var mask = 0; mask < f.Length; mask++)
                if ((mask >> b & 1) == 0) f[mask] += f[mask | 1 << b];
    }

    public static void SubsetMobius(long[] f)
    {
        var bits = BitCount(f.Length);
        for (var b = 0; b < bits; b++)
            for (var mask = 0; mask < f.Length; mask++)
                if ((mask >> b & 1) == 1) f[mask] -= f[mask ^ 1 << b];
    }

    public static BitCounts BitProblem(IReadOnlyList<int> values, int bits)
    {
        var size = 1 << bits;
        var frequency = new long[size];
        foreach (var x in values)
        {
            if (x < 0 || x >= size) throw new ArgumentOutOfRangeException(nameof(values));
            frequency[x]++;
        }
        var below = (long[])frequency.Clone();
        var above = (long[])frequency.Clone();
        SumOverSubsets(below);
        SumOverSupersets(above);
        var n = values.Count;
        return new BitCounts(
            values.Select(x => below[x]).ToArray(),
            values.Select(x => above[x]).ToArray(),
            values.Select(x => n - below[(size - 1) ^ x]).ToArray());
    }

    private static int BitCount(int size)
    {
        if (size == 0 || (size & (size - 1)) != 0) throw new ArgumentException("Size must be a power of two.");
        return BitOperations.TrailingZeroCount(size);
    }
}
