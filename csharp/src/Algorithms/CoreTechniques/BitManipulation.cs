using System.Numerics;

namespace ProblemSolving.Algorithms.CoreTechniques;

public static class BitManipulation
{
    public static int PopCount(ulong x)
    {
        var count = 0;
        while (x != 0)
        {
            x &= x - 1;
            count++;
        }
        return count;
    }

    public static ulong LowestSetBit(ulong x) => x & (~x + 1);

    public static bool IsPowerOfTwo(ulong x) => x != 0 && (x & (x - 1)) == 0;

    public static int HighestBitIndex(ulong x) => x == 0 ? -1 : 63 - BitOperations.LeadingZeroCount(x);

    public static List<uint> Submasks(uint mask)
    {
        var result = new List<uint>();
        for (var sub = mask; ; sub = (sub - 1) & mask)
        {
            result.Add(sub);
            if (sub == 0) break;
        }
        return result;
    }

    public static List<uint> MasksWithKBits(int n, int k)
    {
        if (n is < 0 or > 30 || k < 0 || k > n) throw new ArgumentOutOfRangeException(nameof(k), "Need 0 <= k <= n <= 30.");
        if (k == 0) return [0];
        var result = new List<uint>();
        var limit = 1u << n;
        var x = (1u << k) - 1;
        while (x < limit)
        {
            result.Add(x);
            var lowest = x & (~x + 1);
            var ripple = x + lowest;
            x = (((ripple ^ x) >> 2) / lowest) | ripple;
        }
        return result;
    }

    public static uint[] GrayCode(int n)
    {
        if (n is < 0 or > 30) throw new ArgumentOutOfRangeException(nameof(n), "Need 0 <= n <= 30.");
        var result = new uint[1u << n];
        for (uint i = 0; i < result.Length; i++) result[i] = i ^ (i >> 1);
        return result;
    }

    public static ulong XorUpTo(ulong n) => (n % 4) switch
    {
        0 => n,
        1 => 1,
        2 => n + 1,
        _ => 0,
    };

    public static long MinSubsetDifference(IReadOnlyList<long> weights)
    {
        var n = weights.Count;
        if (n > 30) throw new ArgumentException("At most 30 weights.", nameof(weights));
        var total = weights.Sum();
        long subset = 0;
        var best = Math.Abs(total);
        uint previous = 0;
        for (uint i = 1; i < 1u << n; i++)
        {
            var code = i ^ (i >> 1);
            var flipped = code ^ previous;
            var bit = BitOperations.TrailingZeroCount(flipped);
            subset += (code & flipped) != 0 ? weights[bit] : -weights[bit];
            best = Math.Min(best, Math.Abs(total - 2 * subset));
            previous = code;
        }
        return best;
    }
}
