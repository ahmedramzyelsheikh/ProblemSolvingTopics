using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class MoOnTreesTests
{
    [Fact]
    public void EntryExitOrderListsEveryVertexTwice()
    {
        var order = MoOnTrees.EntryExit(TreeTraversal.AdjacencyFromEdges(4, [(0, 1), (1, 2), (0, 3)]), 0);
        Assert.Equal([0, 1, 2, 2, 1, 3, 3, 0], order.Flat);
        Assert.Equal([0, 1, 2, 5], order.In);
        Assert.Equal([7, 4, 3, 6], order.Out);
    }

    [Fact]
    public void PathDistinctMatchesBruteForce()
    {
        var random = new Random(803);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(50);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var colours = Enumerable.Range(0, n).Select(_ => random.Next(8) * 100).ToArray();
            var tree = TreeTraversal.RootTree(adjacency, 0);
            var queries = Enumerable.Range(0, 60).Select(_ => (random.Next(n), random.Next(n))).ToArray();
            var got = MoOnTrees.PathDistinct(adjacency, colours, queries);
            for (var q = 0; q < queries.Length; q++)
            {
                var expected = TreeFixtures.Path(tree, queries[q].Item1, queries[q].Item2).Select(x => colours[x]).Distinct().Count();
                Assert.Equal(expected, got[q]);
            }
        }
    }
}
