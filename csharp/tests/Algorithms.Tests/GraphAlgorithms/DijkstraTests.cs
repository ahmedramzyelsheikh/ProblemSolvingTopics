using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class DijkstraTests
{
    private const long Inf = Weighted.Unreachable;
    private const long MinusInf = Weighted.NegativeInfinity;

    [Fact]
    public void DijkstraMatchesRelaxation()
    {
        List<WeightedEdge> edges = [new(0, 1, 4), new(0, 2, 1), new(2, 1, 2), new(1, 3, 1), new(2, 3, 5)];
        var paths = Dijkstra.Run(Weighted.Graph(5, edges, true), 0);
        Assert.Equal([0L, 3, 1, 4, Inf], paths.Distance);
        Assert.Equal([0, 2, 1, 3], Dijkstra.PathTo(paths, 3));
        Assert.Empty(Dijkstra.PathTo(paths, 4));
        Assert.Throws<ArgumentException>(() => Dijkstra.Run(Weighted.Graph(2, [new(0, 1, -1)], true), 0));
        var random = new Random(601);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(20);
            var edgesR = WeightedTestSupport.RandomEdges(n, random.Next(60), 0, 20, random);
            var directed = random.Next(2) == 0;
            var all = directed ? edgesR : edgesR.Concat(edgesR.Select(e => new WeightedEdge(e.To, e.From, e.Weight))).ToList();
            var expected = WeightedTestSupport.RelaxAllPairs(n, all);
            var matrix = new long[n, n];
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++) matrix[i, j] = Inf;
            foreach (var e in all) matrix[e.From, e.To] = Math.Min(matrix[e.From, e.To], e.Weight);
            var s = random.Next(n);
            var r = Dijkstra.Run(Weighted.Graph(n, edgesR, directed), s);
            Assert.Equal(WeightedTestSupport.Row(expected, s), r.Distance);
            Assert.Equal(WeightedTestSupport.Row(expected, s), Dijkstra.Dense(matrix, s));
            for (var v = 0; v < n; v++)
            {
                var path = Dijkstra.PathTo(r, v);
                if (r.Distance[v] == Inf)
                {
                    Assert.Empty(path);
                    continue;
                }
                Assert.Equal(s, path[0]);
                long total = 0;
                for (var i = 1; i < path.Count; i++) total += matrix[path[i - 1], path[i]];
                Assert.Equal(r.Distance[v], total);
            }
        }
    }
}
