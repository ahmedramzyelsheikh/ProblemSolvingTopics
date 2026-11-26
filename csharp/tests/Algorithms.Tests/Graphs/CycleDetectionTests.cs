using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class CycleDetectionTests
{
    [Fact]
    public void DirectedCyclesExistExactlyWhenFound()
    {
        Assert.Equal([0, 1, 2], CycleDetection.FindDirected(GraphBuilder.FromEdges(3, [(0, 1), (1, 2), (2, 0)], true)));
        Assert.Equal([1], CycleDetection.FindDirected(GraphBuilder.FromEdges(2, [(1, 1)], true)));
        Assert.Null(CycleDetection.FindDirected(GraphBuilder.FromEdges(3, [(0, 1), (0, 2), (1, 2)], true)));
        var random = new Random(507);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(15);
            var g = GraphBuilder.FromEdges(n, GraphTestSupport.RandomEdges(n, random.Next(20), random), true);
            var d = GraphTestSupport.FloydWarshall(g);
            var expected = Enumerable.Range(0, n).Any(u => g[u].Any(v => d[v, u] != -1));
            var cycle = CycleDetection.FindDirected(g);
            Assert.Equal(expected, cycle is not null);
            if (cycle is null) continue;
            Assert.Equal(cycle.Count, cycle.Distinct().Count());
            for (var i = 0; i < cycle.Count; i++) Assert.True(GraphTestSupport.HasEdge(g, cycle[i], cycle[(i + 1) % cycle.Count]));
        }
    }

    [Fact]
    public void UndirectedCyclesIncludingLoopsAndParallelEdges()
    {
        Assert.Null(CycleDetection.FindUndirected(3, [(0, 1), (1, 2)]));
        Assert.Equal(2, CycleDetection.FindUndirected(2, [(0, 1), (1, 0)])!.Count);
        Assert.Equal([1], CycleDetection.FindUndirected(2, [(1, 1)]));
        var random = new Random(508);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(15);
            var edges = GraphTestSupport.RandomEdges(n, random.Next(16), random);
            var components = DepthFirstSearch.ConnectedComponents(GraphBuilder.FromEdges(n, edges, false));
            var expected = edges.Count > n - components.Count;
            var cycle = CycleDetection.FindUndirected(n, edges);
            Assert.Equal(expected, cycle is not null);
            if (cycle is null) continue;
            Assert.Equal(cycle.Count, cycle.Distinct().Count());
            var available = edges.Select(e => (Math.Min(e.U, e.V), Math.Max(e.U, e.V))).ToList();
            for (var i = 0; i < cycle.Count; i++)
            {
                var u = cycle[i];
                var v = cycle[(i + 1) % cycle.Count];
                Assert.True(available.Remove((Math.Min(u, v), Math.Max(u, v))));
            }
        }
    }
}
