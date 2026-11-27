using System.Numerics;
using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class HeavyLightTests
{
    [Fact]
    public void SegmentsCoverExactlyThePath()
    {
        var random = new Random(807);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(80);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var root = random.Next(n);
            var tree = TreeTraversal.RootTree(adjacency, root);
            var hld = new HeavyLight(adjacency, root);
            for (var v = 0; v < n; v++)
            {
                Assert.Equal(v, hld.VertexAt(hld.Position(v)));
                var (l, r) = hld.SubtreeRange(v);
                for (var i = l; i < r; i++) Assert.True(TreeFixtures.InSubtree(tree, v, hld.VertexAt(i)));
            }
            var bound = 2 * (32 - BitOperations.LeadingZeroCount((uint)n));
            for (var q = 0; q < 50; q++)
            {
                int u = random.Next(n), v = random.Next(n);
                var path = TreeFixtures.Path(tree, u, v);
                var w = path.MinBy(x => tree.Depth[x]);
                Assert.Equal(w, hld.Lca(u, v));
                foreach (var edges in new[] { false, true })
                {
                    var segments = hld.PathSegments(u, v, edges);
                    Assert.True(segments.Count <= bound);
                    var covered = segments.SelectMany(s => Enumerable.Range(s.Left, s.Right - s.Left).Select(hld.VertexAt)).Order().ToList();
                    var want = path.Where(x => !edges || x != w).Order().ToList();
                    Assert.Equal(want, covered);
                }
            }
        }
    }

    [Fact]
    public void PathAndSubtreeQueriesWithUpdates()
    {
        var random = new Random(808);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var tree = TreeTraversal.RootTree(adjacency, 0);
            var value = Enumerable.Range(0, n).Select(_ => (long)random.Next(41) - 20).ToArray();
            var queries = new PathQueries(adjacency, value, 0);
            for (var step = 0; step < 80; step++)
            {
                int u = random.Next(n), v = random.Next(n);
                if (random.Next(3) == 0)
                {
                    value[u] = random.Next(41) - 20;
                    queries.Set(u, value[u]);
                }
                var path = TreeFixtures.Path(tree, u, v);
                Assert.Equal(path.Sum(x => value[x]), queries.PathSum(u, v));
                Assert.Equal(path.Max(x => value[x]), queries.PathMax(u, v));
                var subtree = Enumerable.Range(0, n).Where(x => TreeFixtures.InSubtree(tree, u, x)).Sum(x => value[x]);
                Assert.Equal(subtree, queries.SubtreeSum(u));
            }
        }
    }
}
