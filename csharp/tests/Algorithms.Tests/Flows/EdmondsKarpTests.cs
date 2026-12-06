using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class EdmondsKarpTests
{
    [Fact]
    public void TextbookNetwork()
    {
        var g = new FlowNetwork(6);
        g.AddEdge(0, 1, 16);
        g.AddEdge(0, 2, 13);
        g.AddEdge(1, 2, 10);
        g.AddEdge(2, 1, 4);
        g.AddEdge(1, 3, 12);
        g.AddEdge(3, 2, 9);
        g.AddEdge(2, 4, 14);
        g.AddEdge(4, 3, 7);
        g.AddEdge(3, 5, 20);
        g.AddEdge(4, 5, 4);
        Assert.Equal(23, EdmondsKarp.MaxFlow(g, 0, 5));
        Assert.Equal(0, EdmondsKarp.MaxFlow(g, 0, 5));
    }

    [Fact]
    public void EqualsMinimumCutAndDecomposes()
    {
        var random = new Random(11001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 2 + random.Next(6);
            var edges = FlowTestHelpers.RandomEdges(random, n, random.Next(14));
            var g = new FlowNetwork(n);
            foreach (var (u, v, c) in edges) g.AddEdge(u, v, c);
            var value = EdmondsKarp.MaxFlow(g, 0, n - 1);
            Assert.Equal(FlowTestHelpers.BruteMinCut(n, edges, 0, n - 1), value);
            FlowTestHelpers.CheckValidFlow(g, 0, n - 1, value);
            long decomposed = 0;
            foreach (var (amount, path) in EdmondsKarp.Decompose(g, 0, n - 1))
            {
                Assert.True(amount > 0);
                Assert.Equal(0, path[0]);
                Assert.Equal(n - 1, path[^1]);
                decomposed += amount;
            }
            Assert.Equal(value, decomposed);
        }
    }
}
