using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class TwoPointersTests
{
    private static long[] RandomArray(Random random, int maxN, int low, int high)
    {
        var a = new long[random.Next(maxN + 1)];
        for (var i = 0; i < a.Length; i++) a[i] = random.Next(low, high + 1);
        return a;
    }

    [Fact]
    public void PairWithSumOnASortedArray()
    {
        long[] a = [1, 2, 4, 7, 11, 15];
        var found = TwoPointers.PairWithSum(a, 15);
        Assert.NotNull(found);
        Assert.Equal(15, a[found.Value.I] + a[found.Value.J]);
        Assert.Null(TwoPointers.PairWithSum(a, 100));
        Assert.Null(TwoPointers.PairWithSum([5], 10));

        var random = new Random(1);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var s = RandomArray(random, 12, -10, 10);
            Array.Sort(s);
            long target = random.Next(-20, 21);
            var exists = false;
            for (var i = 0; i < s.Length; i++)
                for (var j = i + 1; j < s.Length; j++)
                    if (s[i] + s[j] == target) exists = true;
            var result = TwoPointers.PairWithSum(s, target);
            Assert.Equal(exists, result.HasValue);
            if (result is { } r) Assert.Equal(target, s[r.I] + s[r.J]);
        }
    }

    [Fact]
    public void CountPairsWithSumAtMost()
    {
        var random = new Random(2);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var s = RandomArray(random, 15, -10, 10);
            Array.Sort(s);
            long limit = random.Next(-20, 21);
            long expected = 0;
            for (var i = 0; i < s.Length; i++)
                for (var j = i + 1; j < s.Length; j++)
                    if (s[i] + s[j] <= limit) expected++;
            Assert.Equal(expected, TwoPointers.CountPairsWithSumAtMost(s, limit));
        }
    }

    [Fact]
    public void CountSubarraysWithSumOfPositiveNumbers()
    {
        Assert.Equal(3, TwoPointers.CountSubarraysWithSumPositive([2, 4, 1, 2, 7], 7));
        Assert.Equal(0, TwoPointers.CountSubarraysWithSumPositive([1, 2, 3], 0));
        var random = new Random(3);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var a = RandomArray(random, 15, 1, 5);
            long target = random.Next(15);
            long expected = 0;
            for (var l = 0; l < a.Length; l++)
            {
                long sum = 0;
                for (var r = l; r < a.Length; r++)
                {
                    sum += a[r];
                    if (sum == target) expected++;
                }
            }
            Assert.Equal(expected, TwoPointers.CountSubarraysWithSumPositive(a, target));
        }
    }

    [Fact]
    public void ThreeSumReturnsEachUniqueTripletOnce()
    {
        Assert.Equal([(-1L, -1L, 2L), (-1L, 0L, 1L)], TwoPointers.ThreeSum([-1, 0, 1, 2, -1, -4], 0));
        Assert.Single(TwoPointers.ThreeSum([0, 0, 0, 0], 0));
        var random = new Random(4);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = RandomArray(random, 10, -5, 5);
            long target = random.Next(-3, 4);
            var brute = new HashSet<(long, long, long)>();
            for (var i = 0; i < a.Length; i++)
                for (var j = i + 1; j < a.Length; j++)
                    for (var k = j + 1; k < a.Length; k++)
                        if (a[i] + a[j] + a[k] == target)
                        {
                            var t = new[] { a[i], a[j], a[k] }.Order().ToArray();
                            brute.Add((t[0], t[1], t[2]));
                        }
            var actual = TwoPointers.ThreeSum(a, target);
            Assert.Equal(brute.Count, actual.Count);
            Assert.True(brute.SetEquals(actual));
        }
    }

    [Fact]
    public void DedupeSortedInPlace()
    {
        long[] a = [1, 1, 2, 3, 3, 3, 7];
        Assert.Equal(4, TwoPointers.DedupeSorted(a));
        Assert.Equal([1L, 2, 3, 7], a[..4]);
        Assert.Equal(0, TwoPointers.DedupeSorted([]));
    }
}
