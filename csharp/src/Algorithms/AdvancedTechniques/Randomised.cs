namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class Randomised
{
    /// <summary>k-th smallest element (0-based) by randomised quickselect, expected O(n).</summary>
    public static long Quickselect(IReadOnlyList<long> input, int k, Random random)
    {
        var a = input.ToArray();
        int low = 0, high = a.Length;
        while (true)
        {
            var pivot = a[low + random.Next(high - low)];
            int lt = low, i = low, gt = high;
            while (i < gt)
            {
                if (a[i] < pivot)
                {
                    (a[lt], a[i]) = (a[i], a[lt]);
                    lt++;
                    i++;
                }
                else if (a[i] > pivot)
                {
                    gt--;
                    (a[i], a[gt]) = (a[gt], a[i]);
                }
                else
                {
                    i++;
                }
            }
            if (k < lt) high = lt;
            else if (k >= gt) low = gt;
            else return pivot;
        }
    }

    /// <summary>Freivalds: is A·B = C (mod p)? Error probability ≤ 2^−rounds when the answer is "yes".</summary>
    public static bool Freivalds(long[][] a, long[][] b, long[][] c, int rounds, Random random, long p = 1_000_000_007)
    {
        var n = a.Length;
        long[] Multiply(long[][] m, long[] v)
        {
            var output = new long[n];
            for (var i = 0; i < n; i++)
            {
                for (var j = 0; j < n; j++) output[i] = (output[i] + m[i][j] % p * v[j]) % p;
            }
            return output;
        }
        for (var round = 0; round < rounds; round++)
        {
            var x = Enumerable.Range(0, n).Select(_ => (long)random.Next(2)).ToArray();
            if (!Multiply(a, Multiply(b, x)).SequenceEqual(Multiply(c, x))) return false;
        }
        return true;
    }

    /// <summary>Fisher–Yates: every permutation equally likely.</summary>
    public static void Shuffle<T>(IList<T> a, Random random)
    {
        for (var i = a.Count; i > 1; i--)
        {
            var j = random.Next(i);
            (a[i - 1], a[j]) = (a[j], a[i - 1]);
        }
    }

    /// <summary>Reservoir sampling: k items chosen uniformly from a stream of unknown length.</summary>
    public static List<T> ReservoirSample<T>(IEnumerable<T> stream, int k, Random random)
    {
        var sample = new List<T>();
        var i = 0;
        foreach (var item in stream)
        {
            if (sample.Count < k) sample.Add(item);
            else
            {
                var j = random.Next(i + 1);
                if (j < k) sample[j] = item;
            }
            i++;
        }
        return sample;
    }
}

/// <summary>Random multiset hashing: random 64-bit keys per value, range hash = wrapping sum of keys.</summary>
public sealed class RangeMultisetHash
{
    private readonly Dictionary<int, ulong> _keys = [];
    private readonly ulong[] _prefix;
    private readonly ulong[] _permutation;

    public RangeMultisetHash(IReadOnlyList<int> a, Random random)
    {
        _prefix = new ulong[a.Count + 1];
        for (var i = 0; i < a.Count; i++) _prefix[i + 1] = unchecked(_prefix[i] + Key(a[i], random));
        _permutation = new ulong[a.Count + 1];
        for (var k = 1; k <= a.Count; k++) _permutation[k] = unchecked(_permutation[k - 1] + Key(k, random));
    }

    /// <summary>Hash of a[l, r).</summary>
    public ulong Range(int l, int r) => unchecked(_prefix[r] - _prefix[l]);

    public bool SameMultiset(int l1, int r1, int l2, int r2) => r1 - l1 == r2 - l2 && Range(l1, r1) == Range(l2, r2);

    /// <summary>Does a[l, r) contain each of 1 … (r − l) exactly once?</summary>
    public bool IsPermutation(int l, int r) => Range(l, r) == _permutation[r - l];

    private ulong Key(int value, Random random)
    {
        if (!_keys.TryGetValue(value, out var key)) _keys[value] = key = (ulong)random.NextInt64() ^ ((ulong)random.Next() << 32);
        return key;
    }
}
