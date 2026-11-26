using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class BiconnectedComponentsTests
{
    [Fact]
    public void TwoEdgeConnectedAndBlocks()
    {
        List<(int U, int V)> edges = [(0, 1), (1, 2), (2, 0), (1, 3), (3, 4), (4, 5), (5, 3), (5, 6)];
        var twoEdge = BiconnectedComponents.TwoEdgeConnected(7, edges);
        Assert.Equal(3, twoEdge.Count);
        Assert.Equal(twoEdge.Id[0], twoEdge.Id[2]);
        Assert.Equal(twoEdge.Id[3], twoEdge.Id[5]);
        Assert.NotEqual(twoEdge.Id[1], twoEdge.Id[3]);
        var blocks = BiconnectedComponents.Blocks(7, edges).Select(b => string.Join(",", b)).Order().ToList();
        Assert.Equal(["0,1,2", "3", "4,5,6", "7"], blocks);
        var random = new Random(614);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(9);
            var edgesR = ConnectivityTestSupport.RandomEdges(n, random.Next(13), random);
            var c = BiconnectedComponents.TwoEdgeConnected(n, edgesR);
            var baseReach = ConnectivityTestSupport.Reach(n, edgesR, false);
            var without = Enumerable.Range(0, edgesR.Count).Select(id => ConnectivityTestSupport.Reach(n, edgesR, false, id)).ToList();
            for (var u = 0; u < n; u++)
                for (var v = 0; v < n; v++)
                    Assert.Equal(baseReach[u, v] && without.All(r => r[u, v]), c.Id[u] == c.Id[v]);
            var owner = Enumerable.Repeat(-1, edgesR.Count).ToArray();
            var found = BiconnectedComponents.Blocks(n, edgesR);
            for (var b = 0; b < found.Count; b++)
                foreach (var id in found[b])
                {
                    Assert.Equal(-1, owner[id]);
                    owner[id] = b;
                }
            Assert.DoesNotContain(-1, owner);
            var withoutVertex = Enumerable.Range(0, n).Select(v => ConnectivityTestSupport.Reach(n, edgesR, false, -1, v)).ToList();
            for (var e = 0; e < edgesR.Count; e++)
                for (var f = e + 1; f < edgesR.Count; f++)
                {
                    bool expected;
                    if (edgesR[e].U == edgesR[e].V || edgesR[f].U == edgesR[f].V)
                    {
                        expected = false;
                    }
                    else if (new HashSet<int> { edgesR[e].U, edgesR[e].V, edgesR[f].U, edgesR[f].V }.Count <= 2)
                    {
                        expected = true;
                    }
                    else
                    {
                        var separated = false;
                        for (var v = 0; v < n && !separated; v++)
                        {
                            var a = edgesR[e].U == v ? edgesR[e].V : edgesR[e].U;
                            var b = edgesR[f].U == v ? edgesR[f].V : edgesR[f].U;
                            if (a == v || b == v) continue;
                            if (!withoutVertex[v][a, b]) separated = true;
                        }
                        expected = !separated && baseReach[edgesR[e].U, edgesR[f].U];
                    }
                    Assert.Equal(expected, owner[e] == owner[f]);
                }
        }
    }
}
