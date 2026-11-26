using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class BridgesTests
{
    [Fact]
    public void MatchRemovalBruteForce()
    {
        List<(int U, int V)> edges = [(0, 1), (1, 2), (2, 0), (1, 3), (3, 4), (4, 5), (5, 3), (5, 6)];
        var found = Bridges.Find(7, edges);
        Assert.Equal([3, 7], found.Bridges);
        Assert.Equal([1, 3, 5], found.ArticulationPoints);
        Assert.Empty(Bridges.Find(2, [(0, 1), (1, 0)]).Bridges);
        var random = new Random(613);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(10);
            var edgesR = ConnectivityTestSupport.RandomEdges(n, random.Next(14), random);
            var result = Bridges.Find(n, edgesR);
            var baseCount = ConnectivityTestSupport.CountComponents(n, ConnectivityTestSupport.Reach(n, edgesR, false));
            var bridges = Enumerable.Range(0, edgesR.Count)
                .Where(id => ConnectivityTestSupport.CountComponents(n, ConnectivityTestSupport.Reach(n, edgesR, false, id)) > baseCount).ToList();
            Assert.Equal(bridges, result.Bridges);
            var cuts = new List<int>();
            for (var v = 0; v < n; v++)
            {
                var isolated = edgesR.All(e => (e.U == v) == (e.V == v));
                var r = ConnectivityTestSupport.Reach(n, edgesR, false, -1, v);
                if (ConnectivityTestSupport.CountComponents(n, r, v) > baseCount - (isolated ? 1 : 0)) cuts.Add(v);
            }
            Assert.Equal(cuts, result.ArticulationPoints);
        }
    }
}
