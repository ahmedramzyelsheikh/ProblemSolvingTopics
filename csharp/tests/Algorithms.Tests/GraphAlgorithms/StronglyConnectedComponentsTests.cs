using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class StronglyConnectedComponentsTests
{
    [Fact]
    public void TarjanAndKosarajuAgreeWithMutualReachability()
    {
        var graph = ConnectivityTestSupport.Directed(6, [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 3), (5, 4)]);
        foreach (var scc in new[] { StronglyConnectedComponents.Tarjan(graph), StronglyConnectedComponents.Kosaraju(graph) })
        {
            Assert.Equal(3, scc.Count);
            Assert.Equal(scc.Component[0], scc.Component[2]);
            Assert.Equal(scc.Component[3], scc.Component[4]);
            Assert.True(scc.Component[0] < scc.Component[3]);
            Assert.True(scc.Component[5] < scc.Component[4]);
        }
        var random = new Random(611);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(15);
            var edges = ConnectivityTestSupport.RandomEdges(n, random.Next(30), random);
            var g = ConnectivityTestSupport.Directed(n, edges);
            var r = ConnectivityTestSupport.Reach(n, edges, true);
            foreach (var scc in new[] { StronglyConnectedComponents.Tarjan(g), StronglyConnectedComponents.Kosaraju(g) })
            {
                for (var u = 0; u < n; u++)
                    for (var v = 0; v < n; v++) Assert.Equal(r[u, v] && r[v, u], scc.Component[u] == scc.Component[v]);
                for (var c = 0; c < scc.Count; c++)
                    foreach (var d in scc.Dag[c]) Assert.True(c < d);
                foreach (var (u, v) in edges) Assert.True(scc.Component[u] <= scc.Component[v]);
            }
        }
    }
}
