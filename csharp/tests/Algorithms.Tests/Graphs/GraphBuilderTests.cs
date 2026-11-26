using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class GraphBuilderTests
{
    [Fact]
    public void RepresentationsAgree()
    {
        List<(int U, int V)> edges = [(0, 1), (1, 2), (2, 0), (2, 2)];
        var directed = GraphBuilder.FromEdges(3, edges, true);
        Assert.Equal([0, 2], directed[2]);
        Assert.Equal([1, 1, 2], GraphBuilder.InDegrees(directed));
        Assert.Equal([1, 0, 2, 2], GraphBuilder.FromEdges(3, edges, false)[2]);
        var matrix = GraphBuilder.AdjacencyMatrix(3, edges, false);
        Assert.Equal(1, matrix[0, 2]);
        Assert.Equal(1, matrix[2, 2]);
        Assert.Throws<ArgumentOutOfRangeException>(() => GraphBuilder.FromEdges(2, [(0, 2)], true));
        var random = new Random(501);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(20);
            var randomEdges = GraphTestSupport.RandomEdges(n, random.Next(60), random);
            foreach (var isDirected in new[] { true, false })
            {
                var lists = GraphBuilder.FromEdges(n, randomEdges, isDirected);
                var m = GraphBuilder.AdjacencyMatrix(n, randomEdges, isDirected);
                var compressed = new CompressedGraph(n, randomEdges, isDirected);
                Assert.Equal(n, compressed.VertexCount);
                for (var u = 0; u < n; u++)
                {
                    Assert.Equal(lists[u], compressed.Neighbours(u).ToArray());
                    for (var v = 0; v < n; v++)
                    {
                        var count = lists[u].Count(x => x == v);
                        Assert.Equal(!isDirected && u == v ? count / 2 : count, m[u, v]);
                    }
                }
            }
        }
    }
}
