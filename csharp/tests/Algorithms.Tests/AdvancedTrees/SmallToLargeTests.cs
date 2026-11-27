using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class SmallToLargeTests
{
    [Fact]
    public void SubtreeStatisticsMatchBruteForce()
    {
        var small = TreeTraversal.AdjacencyFromEdges(5, [(0, 1), (0, 2), (2, 3), (2, 4)]);
        int[] colours = [1, 2, 3, 3, 2];
        Assert.Equal([3, 1, 2, 1, 1], SmallToLarge.SubtreeDistinctCounts(small, colours, 0));
        Assert.Equal([5L, 2, 3, 3, 2], SmallToLarge.SubtreeModeSums(small, colours, 0));
        var random = new Random(806);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var adjacency = TreeFixtures.RandomTree(n, random, iteration % 4 == 0);
            var c = Enumerable.Range(0, n).Select(_ => 1 + random.Next(6)).ToArray();
            var root = random.Next(n);
            var tree = TreeTraversal.RootTree(adjacency, root);
            var distinct = SmallToLarge.SubtreeDistinctCounts(adjacency, c, root);
            var modes = SmallToLarge.SubtreeModeSums(adjacency, c, root);
            for (var v = 0; v < n; v++)
            {
                var counts = Enumerable.Range(0, n).Where(x => TreeFixtures.InSubtree(tree, v, x)).GroupBy(x => c[x]).ToDictionary(g => g.Key, g => g.Count());
                var best = counts.Values.Max();
                Assert.Equal(counts.Count, distinct[v]);
                Assert.Equal(counts.Where(kv => kv.Value == best).Sum(kv => (long)kv.Key), modes[v]);
            }
        }
    }
}
