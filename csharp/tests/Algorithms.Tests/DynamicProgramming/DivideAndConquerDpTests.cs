using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class DivideAndConquerDpTests
{
    [Fact]
    public void MatchesQuadraticDp()
    {
        Assert.Equal(110, DivideAndConquerDp.MinSumOfSquaredGroups([2, 3, 1, 2, 2, 3, 4, 1], 3));
        Assert.Equal(164, DivideAndConquerDp.MinSumOfSquaredGroups([2, 3, 1, 2, 2, 3, 4, 1], 2));
        var random = new Random(1104);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(30);
            var groups = 1 + random.Next(n);
            var a = Enumerable.Range(0, n).Select(_ => 1L + random.Next(20)).ToArray();
            var prefix = new long[n + 1];
            for (var i = 0; i < n; i++) prefix[i + 1] = prefix[i] + a[i];
            var best = new long[groups + 1, n + 1];
            for (var g = 0; g <= groups; g++)
                for (var j = 0; j <= n; j++) best[g, j] = long.MaxValue;
            best[0, 0] = 0;
            for (var g = 1; g <= groups; g++)
                for (var j = 1; j <= n; j++)
                    for (var i = 0; i < j; i++)
                    {
                        if (best[g - 1, i] == long.MaxValue) continue;
                        var s = prefix[j] - prefix[i];
                        best[g, j] = Math.Min(best[g, j], best[g - 1, i] + s * s);
                    }
            Assert.Equal(best[groups, n], DivideAndConquerDp.MinSumOfSquaredGroups(a, groups));
        }
    }
}
