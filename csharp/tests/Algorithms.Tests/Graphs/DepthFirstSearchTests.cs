using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class DepthFirstSearchTests
{
    [Fact]
    public void TimesNestAndComponentsMatchReachability()
    {
        var graph = GraphBuilder.FromEdges(5, [(0, 1), (1, 2), (0, 3)], true);
        var result = DepthFirstSearch.Run(graph);
        Assert.Equal([0, 1, 2, 3, 4], result.Preorder);
        Assert.Equal([2, 1, 3, 0, 4], result.Postorder);
        Assert.Equal([0, 1, 2, 5, 8], result.Tin);
        Assert.Equal([7, 4, 3, 6, 9], result.Tout);
        var components = DepthFirstSearch.ConnectedComponents(GraphBuilder.FromEdges(5, [(0, 1), (3, 4)], false));
        Assert.Equal(3, components.Count);
        Assert.Equal([0, 0, 1, 2, 2], components.Id);
        var random = new Random(503);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(25);
            var edges = GraphTestSupport.RandomEdges(n, random.Next(40), random);
            var g = GraphBuilder.FromEdges(n, edges, true);
            var r = DepthFirstSearch.Run(g);
            Assert.Equal(n, r.Preorder.Count);
            Assert.Equal(n, r.Postorder.Count);
            for (var v = 0; v < n; v++)
            {
                Assert.True(r.Tin[v] < r.Tout[v]);
                var p = r.Parent[v];
                if (p == -1) continue;
                Assert.True(GraphTestSupport.HasEdge(g, p, v));
                Assert.True(r.Tin[p] < r.Tin[v] && r.Tout[v] < r.Tout[p]);
            }
            foreach (var (u, v) in edges) Assert.False(r.Tin[v] > r.Tout[u]);
            var undirected = GraphBuilder.FromEdges(n, edges, false);
            var c = DepthFirstSearch.ConnectedComponents(undirected);
            var du = GraphTestSupport.FloydWarshall(undirected);
            for (var u = 0; u < n; u++)
                for (var v = 0; v < n; v++) Assert.Equal(du[u, v] != -1, c.Id[u] == c.Id[v]);
            Assert.Equal(c.Id.Max() + 1, c.Count);
        }
    }
}
