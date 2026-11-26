using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class BipartiteTests
{
    [Fact]
    public void ColouringOrOddCycle()
    {
        var square = Bipartite.Check(GraphBuilder.FromEdges(4, [(0, 1), (1, 2), (2, 3), (3, 0)], false));
        Assert.True(square.IsBipartite);
        Assert.Equal([0, 1, 0, 1], square.Colour);
        var pentagon = Bipartite.Check(GraphBuilder.FromEdges(5, [(0, 1), (1, 2), (2, 3), (3, 4), (4, 0)], false));
        Assert.False(pentagon.IsBipartite);
        Assert.Equal(5, pentagon.OddCycle.Count);
        Assert.Equal([0], Bipartite.Check(GraphBuilder.FromEdges(1, [(0, 0)], false)).OddCycle);
        var random = new Random(509);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(10);
            var edges = GraphTestSupport.RandomEdges(n, random.Next(14), random);
            var g = GraphBuilder.FromEdges(n, edges, false);
            var expected = Enumerable.Range(0, 1 << n).Any(mask => edges.All(e => (mask >> e.U & 1) != (mask >> e.V & 1)));
            var r = Bipartite.Check(g);
            Assert.Equal(expected, r.IsBipartite);
            if (r.IsBipartite)
            {
                foreach (var (u, v) in edges) Assert.NotEqual(r.Colour[u], r.Colour[v]);
                continue;
            }
            var c = r.OddCycle;
            Assert.Equal(1, c.Count % 2);
            Assert.Equal(c.Count, c.Distinct().Count());
            for (var i = 0; i < c.Count; i++) Assert.True(GraphTestSupport.HasEdge(g, c[i], c[(i + 1) % c.Count]));
        }
    }
}
