using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class LcaTests
{
    [Fact]
    public void BinaryLiftingAndEulerLcaMatchBruteForce()
    {
        var small = TreeTraversal.AdjacencyFromEdges(7, [(0, 1), (0, 2), (1, 3), (1, 4), (4, 5), (2, 6)]);
        var lifting = new BinaryLifting(small, 0);
        Assert.Equal(1, lifting.Lca(3, 5));
        Assert.Equal(0, lifting.Lca(5, 6));
        Assert.Equal(1, lifting.KthAncestor(5, 2));
        Assert.Equal(-1, lifting.KthAncestor(5, 4));
        Assert.Equal(4, lifting.Distance(3, 6));
        Assert.Equal(2, lifting.KthOnPath(3, 6, 3));
        var random = new Random(801);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(70);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var root = random.Next(n);
            var tree = TreeTraversal.RootTree(adjacency, root);
            var bl = new BinaryLifting(adjacency, root);
            var euler = new EulerLca(adjacency, root);
            for (var q = 0; q < 60; q++)
            {
                int u = random.Next(n), v = random.Next(n);
                var path = TreeFixtures.Path(tree, u, v);
                var w = path.MinBy(x => tree.Depth[x]);
                Assert.Equal(w, bl.Lca(u, v));
                Assert.Equal(w, euler.Lca(u, v));
                Assert.Equal(path.Count - 1, bl.Distance(u, v));
                var k = random.Next(path.Count + 1);
                Assert.Equal(k < path.Count ? path[k] : -1, bl.KthOnPath(u, v, k));
                var steps = random.Next(n + 1);
                var a = u;
                for (var s = 0; s < steps && a >= 0; s++) a = tree.Parent[a];
                Assert.Equal(a, bl.KthAncestor(u, steps));
            }
        }
    }

    [Fact]
    public void SuccessorLiftingJumps()
    {
        var random = new Random(802);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var n = 1 + random.Next(40);
            var next = Enumerable.Range(0, n).Select(_ => random.Next(n)).ToArray();
            var lifting = new SuccessorLifting(next, 1000);
            for (var q = 0; q < 40; q++)
            {
                var start = random.Next(n);
                var steps = random.Next(1001);
                var v = start;
                for (var s = 0; s < steps; s++) v = next[v];
                Assert.Equal(v, lifting.Jump(start, steps));
            }
        }
        var big = new SuccessorLifting([1, 2, 0], 1_000_000_000_000_000_000L);
        Assert.Equal(1, big.Jump(0, 1_000_000_000_000_000_000L));
        Assert.Throws<ArgumentOutOfRangeException>(() => big.Jump(0, -1));
    }
}
