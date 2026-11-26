using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class BellmanFordTests
{
    private const long Inf = Weighted.Unreachable;
    private const long MinusInf = Weighted.NegativeInfinity;

    [Fact]
    public void BellmanFordWithNegativeCycles()
    {
        List<WeightedEdge> edges = [new(0, 1, 4), new(0, 2, 5), new(1, 2, -3), new(2, 3, 2), new(3, 4, -1), new(4, 3, -2), new(5, 0, 1)];
        var r = BellmanFord.Run(6, edges, 0);
        Assert.True(r.NegativeCycle);
        Assert.Equal([0L, 4, 1, MinusInf, MinusInf, Inf], r.Distance);
        Assert.False(BellmanFord.Run(3, [new(0, 1, -5), new(1, 2, 3)], 0).NegativeCycle);
        Assert.Null(BellmanFord.FindNegativeCycle(3, [new(0, 1, 1), new(1, 2, 1)]));
        Assert.Equal([0], BellmanFord.FindNegativeCycle(1, [new(0, 0, -1)]));
        var random = new Random(602);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(9);
            var edgesR = WeightedTestSupport.RandomEdges(n, random.Next(18), -4, 10, random);
            var negative = WeightedTestSupport.OnNegativeCycle(n, edgesR);
            var reach = WeightedTestSupport.Reachability(n, edgesR);
            var relaxed = WeightedTestSupport.RelaxAllPairs(n, edgesR);
            var s = random.Next(n);
            var result = BellmanFord.Run(n, edgesR, s);
            var any = false;
            for (var v = 0; v < n; v++)
            {
                var minusInfinity = Enumerable.Range(0, n).Any(k => negative[k] && reach[s, k] && reach[k, v]);
                any |= minusInfinity;
                var expected = minusInfinity ? MinusInf : !reach[s, v] ? Inf : relaxed[s, v];
                Assert.Equal(expected, result.Distance[v]);
            }
            Assert.Equal(any, result.NegativeCycle);
            var cycle = BellmanFord.FindNegativeCycle(n, edgesR);
            Assert.Equal(negative.Any(x => x), cycle is not null);
            if (cycle is null) continue;
            Assert.Equal(cycle.Count, cycle.Distinct().Count());
            long total = 0;
            for (var i = 0; i < cycle.Count; i++)
            {
                var w = WeightedTestSupport.Cheapest(edgesR, cycle[i], cycle[(i + 1) % cycle.Count]);
                Assert.NotEqual(Inf, w);
                total += w;
            }
            Assert.True(total < 0);
        }
    }
}
