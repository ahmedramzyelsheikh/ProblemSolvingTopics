using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class JohnsonTests
{
    private const long Inf = Weighted.Unreachable;
    private const long MinusInf = Weighted.NegativeInfinity;

    [Fact]
    public void JohnsonMatchesFloydWarshall()
    {
        List<WeightedEdge> edges = [new(0, 1, -2), new(1, 2, 3), new(0, 2, 2), new(2, 0, 1)];
        var h = Johnson.Potentials(3, edges)!;
        foreach (var e in edges) Assert.True(e.Weight + h[e.From] - h[e.To] >= 0);
        Assert.Equal(-1, Johnson.AllPairs(3, edges)![2][1]);
        Assert.Null(Johnson.AllPairs(2, [new(0, 1, -3), new(1, 0, 2)]));
        var random = new Random(604);
        var compared = 0;
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(10);
            var edgesR = WeightedTestSupport.RandomEdges(n, random.Next(20), -3, 12, random);
            var expected = FloydWarshall.Run(n, edgesR).Distance;
            var negative = expected.Cast<long>().Any(x => x == MinusInf);
            var got = Johnson.AllPairs(n, edgesR);
            Assert.Equal(!negative, got is not null);
            if (got is null) continue;
            for (var s = 0; s < n; s++) Assert.Equal(WeightedTestSupport.Row(expected, s), got[s]);
            compared++;
        }
        Assert.True(compared > 100);
    }
}
