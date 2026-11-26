using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class BreadthFirstSearchTests
{
    [Fact]
    public void DistancesPathsAndOrigins()
    {
        var graph = GraphBuilder.FromEdges(6, [(0, 1), (1, 2), (0, 3), (3, 2), (2, 4)], false);
        var result = BreadthFirstSearch.Run(graph, 0);
        Assert.Equal([0, 1, 2, 1, 3, -1], result.Distance);
        Assert.Equal(4, BreadthFirstSearch.ReconstructPath(result, 4).Count);
        Assert.Empty(BreadthFirstSearch.ReconstructPath(result, 5));
        var multi = BreadthFirstSearch.MultiSource(graph, [0, 4]);
        Assert.Equal([0, 1, 1, 1, 0, -1], multi.Distance);
        Assert.Equal(4, multi.Origin[2]);
        var random = new Random(502);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(25);
            var g = GraphBuilder.FromEdges(n, GraphTestSupport.RandomEdges(n, random.Next(50), random), random.Next(2) == 0);
            var d = GraphTestSupport.FloydWarshall(g);
            var sources = Enumerable.Range(0, 1 + random.Next(3)).Select(_ => random.Next(n)).ToList();
            var r = BreadthFirstSearch.MultiSource(g, sources);
            for (var v = 0; v < n; v++)
            {
                var reach = sources.Select(s => d[s, v]).Where(x => x != -1).ToList();
                var best = reach.Count == 0 ? -1 : reach.Min();
                Assert.Equal(best, r.Distance[v]);
                if (best == -1) continue;
                Assert.Equal(best, d[r.Origin[v], v]);
                var path = BreadthFirstSearch.ReconstructPath(r, v);
                Assert.Equal(best + 1, path.Count);
                Assert.Equal(r.Origin[v], path[0]);
                for (var i = 1; i < path.Count; i++) Assert.True(GraphTestSupport.HasEdge(g, path[i - 1], path[i]));
            }
        }
    }
}
