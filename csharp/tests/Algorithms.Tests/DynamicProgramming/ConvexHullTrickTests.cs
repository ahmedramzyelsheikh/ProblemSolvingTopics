using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class ConvexHullTrickTests
{
    [Fact]
    public void MinimumOfLinesMatchesBruteForce()
    {
        var random = new Random(1102);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var tree = new LiChaoTree(-50, 50);
            var lines = new List<Line>();
            for (var step = 0; step < 40; step++)
            {
                if (lines.Count == 0 || random.Next(2) == 0)
                {
                    var line = new Line(random.Next(41) - 20, random.Next(201) - 100);
                    lines.Add(line);
                    tree.AddLine(line.Slope, line.Intercept);
                }
                long x = random.Next(101) - 50;
                Assert.Equal(lines.Min(l => l.At(x)), tree.Query(x));
            }
            var hull = new MonotoneCht();
            var sorted = new List<Line>();
            long slope = 30, at = -40;
            for (var step = 0; step < 40; step++)
            {
                if (sorted.Count == 0 || random.Next(2) == 0)
                {
                    slope -= random.Next(3);
                    var line = new Line(slope, random.Next(201) - 100);
                    sorted.Add(line);
                    hull.AddLine(line.Slope, line.Intercept);
                }
                at += random.Next(3);
                Assert.Equal(sorted.Min(l => l.At(at)), hull.Query(at));
            }
        }
    }

    [Fact]
    public void FrogMatchesQuadraticDp()
    {
        Assert.Equal(20, ConvexHullTrick.FrogMinCost([1, 2, 3, 4, 5], 6));
        var random = new Random(1103);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(25);
            var h = new long[n];
            long current = random.Next(10);
            for (var i = 0; i < n; i++) h[i] = current += 1 + random.Next(10);
            long c = random.Next(50);
            var best = Enumerable.Repeat(long.MaxValue, n).ToArray();
            best[0] = 0;
            for (var j = 1; j < n; j++)
                for (var i = 0; i < j; i++) best[j] = Math.Min(best[j], best[i] + (h[j] - h[i]) * (h[j] - h[i]) + c);
            Assert.Equal(best[n - 1], ConvexHullTrick.FrogMinCost(h, c));
        }
    }
}
