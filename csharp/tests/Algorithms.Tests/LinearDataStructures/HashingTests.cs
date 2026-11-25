using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class HashingTests
{
    [Fact]
    public void OpenAddressingMapMatchesDictionary()
    {
        var random = new Random(101);
        var mine = new OpenAddressingMap();
        var reference = new Dictionary<long, long>();
        for (var step = 0; step < 100000; step++)
        {
            long key = random.Next(2000) - 1000;
            var op = random.Next(4);
            if (op < 2)
            {
                var value = random.NextInt64();
                mine.Put(key, value);
                reference[key] = value;
            }
            else if (op == 2)
            {
                Assert.Equal(reference.Remove(key), mine.Remove(key));
            }
            else
            {
                Assert.Equal(reference.TryGetValue(key, out var expected), mine.TryGet(key, out var actual));
                Assert.Equal(expected, actual);
            }
            Assert.Equal(reference.Count, mine.Count);
        }
        Assert.True(mine.Capacity >= 2 * mine.Count);
    }

    [Fact]
    public void IdentityHashCollapsesOnAdversarialKeys()
    {
        var naive = new OpenAddressingMap(randomized: false);
        var safe = new OpenAddressingMap();
        const int n = 2000;
        for (long i = 0; i < n; i++)
        {
            naive.Put(i << 20, i);
            safe.Put(i << 20, i);
        }
        Assert.True(naive.MaxProbeLength >= n / 2);
        Assert.True(safe.MaxProbeLength < 40);
        for (long i = 0; i < n; i++)
        {
            Assert.True(naive.TryGet(i << 20, out var a) && a == i);
            Assert.True(safe.TryGet(i << 20, out var b) && b == i);
        }
    }

    [Fact]
    public void SplitMixSpreadsConsecutiveKeys()
    {
        var lowBits = Enumerable.Range(0, 1000).Select(i => Hashing.SplitMix64((ulong)i) & 1023).Distinct().Count();
        Assert.True(lowBits > 550);
    }

    [Fact]
    public void TwoSumWithAHashMap()
    {
        Assert.Equal((0, 1), Hashing.TwoSumIndices([2, 7, 11, 15], 9));
        Assert.Null(Hashing.TwoSumIndices([1, 2, 3], 100));
        Assert.NotNull(Hashing.TwoSumIndices([3, 3], 6));
        var random = new Random(102);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(12)).Select(_ => (long)random.Next(-10, 11)).ToArray();
            long target = random.Next(-20, 21);
            var exists = false;
            for (var i = 0; i < a.Length; i++)
                for (var j = i + 1; j < a.Length; j++)
                    exists |= a[i] + a[j] == target;
            var result = Hashing.TwoSumIndices(a, target);
            Assert.Equal(exists, result.HasValue);
            if (result is { } r) Assert.True(r.I < r.J && a[r.I] + a[r.J] == target);
        }
    }

    [Fact]
    public void LongestConsecutiveRun()
    {
        Assert.Equal(4, Hashing.LongestConsecutiveRun([100, 4, 200, 1, 3, 2]));
        Assert.Equal(0, Hashing.LongestConsecutiveRun([]));
        Assert.Equal(9, Hashing.LongestConsecutiveRun([0, 3, 7, 2, 5, 8, 4, 6, 0, 1]));
        var random = new Random(103);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(15)).Select(_ => (long)random.Next(30)).ToArray();
            var sorted = a.Distinct().Order().ToArray();
            int best = 0, run = 0;
            for (var i = 0; i < sorted.Length; i++)
            {
                run = i > 0 && sorted[i] == sorted[i - 1] + 1 ? run + 1 : 1;
                best = Math.Max(best, run);
            }
            Assert.Equal(best, Hashing.LongestConsecutiveRun(a));
        }
    }
}
