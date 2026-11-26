using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class EulerTourTests
{
    [Fact]
    public void SubtreesBecomeRanges()
    {
        var adjacency = TreeTraversal.AdjacencyFromEdges(6, [(0, 1), (0, 2), (1, 3), (1, 4), (2, 5)]);
        var tour = EulerTour.Build(adjacency, 0);
        Assert.Equal([0, 1, 3, 4, 2, 5], tour.Order);
        Assert.Equal([0, 1, 4, 2, 3, 5], tour.Tin);
        Assert.Equal([5, 3, 5, 2, 3, 5], tour.Tout);
        Assert.True(tour.IsAncestor(1, 4));
        Assert.False(tour.IsAncestor(1, 5));
        Assert.Equal([21L, 11, 9, 4, 5, 6], tour.SubtreeSums([1, 2, 3, 4, 5, 6]));
        Assert.Equal([0, 1, 3, 1, 4, 1, 0, 2, 5, 2, 0], EulerTour.Walk(adjacency, 0));
        var random = new Random(431);
        for (var iteration = 0; iteration < 150; iteration++)
        {
            var n = 1 + random.Next(40);
            var adj = TreeTraversal.AdjacencyFromEdges(n, TreeTestSupport.RandomTreeEdges(n, random));
            var root = random.Next(n);
            var t = EulerTour.Build(adj, root);
            var d = TreeTestSupport.AllPairsDistances(adj);
            var value = Enumerable.Range(0, n).Select(_ => (long)random.Next(1000)).ToArray();
            var sums = t.SubtreeSums(value);
            for (var u = 0; u < n; u++)
            {
                long expected = 0;
                for (var v = 0; v < n; v++)
                {
                    var ancestor = d[root, v] == d[root, u] + d[u, v];
                    Assert.Equal(ancestor, t.IsAncestor(u, v));
                    if (ancestor) expected += value[v];
                }
                Assert.Equal(expected, sums[u]);
            }
            var walk = EulerTour.Walk(adj, root);
            Assert.Equal(2 * n - 1, walk.Count);
            for (var i = 1; i < walk.Count; i++) Assert.Equal(1, d[walk[i - 1], walk[i]]);
        }
    }
}
