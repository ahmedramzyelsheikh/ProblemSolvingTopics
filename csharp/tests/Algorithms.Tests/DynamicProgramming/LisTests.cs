using System.Numerics;
using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class LisTests
{
    [Fact]
    public void LengthsIndicesAndCountsMatchBruteForce()
    {
        long[] a = [3, 1, 4, 1, 5, 9, 2, 6];
        Assert.Equal(4, Lis.Length(a));
        Assert.Equal(4, Lis.Length(a, strict: false));
        Assert.Equal(3, Lis.Length([2, 2, 2], strict: false));
        Assert.Equal(0, Lis.Length([]));
        var random = new Random(903);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = random.Next(13);
            var v = Enumerable.Range(0, n).Select(_ => (long)random.Next(8)).ToArray();
            int strict = 0, loose = 0;
            long count = 0;
            for (var mask = 1; mask < 1 << n; mask++)
            {
                long last = -1;
                bool inc = true, nondec = true, first = true;
                for (var i = 0; i < n; i++)
                {
                    if ((mask >> i & 1) == 0) continue;
                    if (!first)
                    {
                        if (v[i] <= last) inc = false;
                        if (v[i] < last) nondec = false;
                    }
                    first = false;
                    last = v[i];
                }
                var bits = BitOperations.PopCount((uint)mask);
                if (nondec) loose = Math.Max(loose, bits);
                if (!inc) continue;
                if (bits > strict)
                {
                    strict = bits;
                    count = 0;
                }
                if (bits == strict) count++;
            }
            Assert.Equal(strict, Lis.Length(v));
            Assert.Equal(loose, Lis.Length(v, strict: false));
            var indices = Lis.Indices(v);
            Assert.Equal(strict, indices.Count);
            for (var i = 1; i < indices.Count; i++)
            {
                Assert.True(indices[i - 1] < indices[i]);
                Assert.True(v[indices[i - 1]] < v[indices[i]]);
            }
            Assert.Equal((strict, n == 0 ? 0L : count), Lis.Count(v, 1_000_000_007));
        }
    }
}
