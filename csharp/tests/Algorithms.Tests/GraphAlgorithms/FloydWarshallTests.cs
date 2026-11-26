using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class FloydWarshallTests
{
    private const long Inf = Weighted.Unreachable;
    private const long MinusInf = Weighted.NegativeInfinity;

    [Fact]
    public void FloydWarshallMatchesBellmanFord()
    {
        var pairs = FloydWarshall.Run(4, [new(0, 1, 3), new(1, 2, -2), new(0, 2, 4), new(2, 3, 1)]);
        Assert.Equal(2, pairs.Distance[0, 3]);
        Assert.Equal([0, 1, 2, 3], FloydWarshall.Path(pairs, 0, 3));
        Assert.Equal(Inf, pairs.Distance[3, 0]);
        var negative = FloydWarshall.Run(3, [new(0, 1, 1), new(1, 1, -1), new(1, 2, 1)]);
        Assert.Equal(MinusInf, negative.Distance[0, 2]);
        Assert.Equal(Inf, negative.Distance[2, 0]);
        var random = new Random(603);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(9);
            var edges = WeightedTestSupport.RandomEdges(n, random.Next(20), -3, 10, random);
            var all = FloydWarshall.Run(n, edges);
            for (var s = 0; s < n; s++)
            {
                Assert.Equal(BellmanFord.Run(n, edges, s).Distance, WeightedTestSupport.Row(all.Distance, s));
                for (var t = 0; t < n; t++)
                {
                    var path = FloydWarshall.Path(all, s, t);
                    var d = all.Distance[s, t];
                    if (d == Inf || d == MinusInf)
                    {
                        Assert.Empty(path);
                        continue;
                    }
                    long total = 0;
                    for (var i = 1; i < path.Count; i++) total += WeightedTestSupport.Cheapest(edges, path[i - 1], path[i]);
                    Assert.Equal(d, total);
                }
            }
            var adjacency = new bool[n, n];
            foreach (var e in edges) adjacency[e.From, e.To] = true;
            Assert.Equal(WeightedTestSupport.Reachability(n, edges), FloydWarshall.TransitiveClosure(adjacency));
        }
    }
}
