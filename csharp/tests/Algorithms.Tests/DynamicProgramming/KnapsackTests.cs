using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class KnapsackTests
{
    [Fact]
    public void VariantsMatchExhaustiveSearch()
    {
        Assert.Equal(13, Knapsack.ZeroOne([4, 8, 5, 3], [5, 12, 8, 1], 10));
        Assert.Equal([0, 2], Knapsack.ZeroOneChoice([4, 8, 5, 3], [5, 12, 8, 1], 10));
        Assert.Equal(17, Knapsack.Unbounded([3, 4], [5, 7], 10));
        Assert.Equal([2, 4, 5, 6, 7, 8, 9, 11, 13], Knapsack.SubsetSums([4, 2, 5, 2]));
        var random = new Random(902);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(10);
            var w = Enumerable.Range(0, n).Select(_ => 1 + random.Next(9)).ToArray();
            var v = Enumerable.Range(0, n).Select(_ => (long)random.Next(20)).ToArray();
            var cnt = Enumerable.Range(0, n).Select(_ => random.Next(3)).ToArray();
            var cap = random.Next(30);
            long best = 0;
            var sums = new SortedSet<int>();
            for (var mask = 0; mask < 1 << n; mask++)
            {
                long weight = 0, value = 0;
                for (var i = 0; i < n; i++)
                    if ((mask >> i & 1) == 1)
                    {
                        weight += w[i];
                        value += v[i];
                    }
                if (weight > 0) sums.Add((int)weight);
                if (weight <= cap) best = Math.Max(best, value);
            }
            Assert.Equal(best, Knapsack.ZeroOne(w, v, cap));
            Assert.Equal(best, Knapsack.ByValue(w.Select(x => (long)x).ToArray(), v.Select(x => (int)x).ToArray(), cap));
            var chosen = Knapsack.ZeroOneChoice(w, v, cap);
            Assert.True(chosen.Sum(i => w[i]) <= cap);
            Assert.Equal(best, chosen.Sum(i => v[i]));
            Assert.Equal(sums.ToList(), Knapsack.SubsetSums(w));
            var unbounded = new long[cap + 1];
            for (var c = 0; c <= cap; c++)
                for (var i = 0; i < n; i++)
                    if (w[i] <= c) unbounded[c] = Math.Max(unbounded[c], unbounded[c - w[i]] + v[i]);
            Assert.Equal(unbounded[cap], Knapsack.Unbounded(w, v, cap));
            long bounded = 0;
            var take = new int[n];
            while (true)
            {
                long weight = 0, value = 0;
                for (var i = 0; i < n; i++)
                {
                    weight += (long)w[i] * take[i];
                    value += v[i] * take[i];
                }
                if (weight <= cap) bounded = Math.Max(bounded, value);
                var k = 0;
                while (k < n && take[k] == cnt[k]) take[k++] = 0;
                if (k == n) break;
                take[k]++;
            }
            Assert.Equal(bounded, Knapsack.Bounded(w, v, cnt, cap));
        }
    }
}
