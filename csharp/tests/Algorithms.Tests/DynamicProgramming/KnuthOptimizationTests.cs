using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class KnuthOptimizationTests
{
    [Fact]
    public void MatchesCubicIntervalDp()
    {
        Assert.Equal(18, KnuthOptimization.MergePiles([4, 1, 1, 4]));
        Assert.Equal(16, KnuthOptimization.MinCutCost(7, [1, 3, 4, 5]));
        Assert.Equal(22, KnuthOptimization.MinCutCost(9, [5, 6, 1, 4, 2]));
        var random = new Random(1105);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(25);
            var piles = Enumerable.Range(0, n).Select(_ => 1L + random.Next(30)).ToArray();
            Assert.Equal(IntervalDp.MergePiles(piles), KnuthOptimization.MergePiles(piles));
            long length = 2 + random.Next(40);
            var cuts = Enumerable.Range(0, random.Next(10)).Select(_ => 1L + random.Next((int)length - 1)).ToList();
            var points = new List<long> { 0 };
            points.AddRange(cuts.Distinct().Order());
            points.Add(length);
            var m = points.Count;
            var cost = new long[m, m];
            for (var gap = 2; gap < m; gap++)
                for (var i = 0; i + gap < m; i++)
                {
                    var j = i + gap;
                    var best = long.MaxValue;
                    for (var k = i + 1; k < j; k++) best = Math.Min(best, cost[i, k] + cost[k, j]);
                    cost[i, j] = best + points[j] - points[i];
                }
            Assert.Equal(cost[0, m - 1], KnuthOptimization.MinCutCost(length, cuts));
        }
    }
}
