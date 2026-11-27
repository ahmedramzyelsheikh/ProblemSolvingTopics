using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class MonotonicQueueDpTests
{
    [Fact]
    public void MatchesQuadraticDp()
    {
        Assert.Equal(7, MonotonicQueueDp.JumpGameMaxScore([1, -1, -2, 4, -7, 3], 2));
        Assert.Equal(17, MonotonicQueueDp.JumpGameMaxScore([10, -5, -2, 4, 0, 3], 3));
        Assert.Equal(10, MonotonicQueueDp.BoundedKnapsack([2, 3], [3, 4], [3, 1], 7));
        var random = new Random(1101);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(30);
            var k = 1 + random.Next(6);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(41) - 20).ToArray();
            var best = Enumerable.Repeat(long.MinValue, n).ToArray();
            best[0] = a[0];
            for (var i = 1; i < n; i++)
                for (var j = Math.Max(0, i - k); j < i; j++) best[i] = Math.Max(best[i], best[j] + a[i]);
            Assert.Equal(best[n - 1], MonotonicQueueDp.JumpGameMaxScore(a, k));
            var items = 1 + random.Next(5);
            var w = Enumerable.Range(0, items).Select(_ => 1 + random.Next(6)).ToArray();
            var v = Enumerable.Range(0, items).Select(_ => (long)random.Next(15)).ToArray();
            var c = Enumerable.Range(0, items).Select(_ => random.Next(5)).ToArray();
            var cap = random.Next(40);
            var plain = new long[cap + 1];
            for (var i = 0; i < items; i++)
                for (var copy = 0; copy < c[i]; copy++)
                    for (var s = cap; s >= w[i]; s--) plain[s] = Math.Max(plain[s], plain[s - w[i]] + v[i]);
            Assert.Equal(plain[cap], MonotonicQueueDp.BoundedKnapsack(w, v, c, cap));
        }
    }
}
