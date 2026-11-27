using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class VirtualTreeTests
{
    private static int BruteLca(RootedTree tree, int u, int v)
    {
        while (u != v)
        {
            if (tree.Depth[u] >= tree.Depth[v]) u = tree.Parent[u];
            else v = tree.Parent[v];
        }
        return u;
    }

    [Fact]
    public void KeepsKeysAndPairwiseLcas()
    {
        var small = TreeTraversal.AdjacencyFromEdges(8, [(0, 1), (0, 2), (1, 3), (1, 4), (4, 5), (2, 6), (6, 7)]);
        var builder = new VirtualTreeBuilder(small, 0);
        var tree = builder.Build([3, 5, 7]);
        Assert.Equal([0, 1, 3, 5, 7], tree.Vertices);
        Assert.Equal([-1, 0, 1, 1, 0], tree.Parent);
        Assert.Equal(7, builder.SteinerEdges([3, 5, 7]));
        var random = new Random(813);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var root = random.Next(n);
            var rooted = TreeTraversal.RootTree(adjacency, root);
            var vt = new VirtualTreeBuilder(adjacency, root);
            for (var q = 0; q < 20; q++)
            {
                var keys = Enumerable.Range(0, 1 + random.Next(Math.Min(n, 8))).Select(_ => random.Next(n)).ToList();
                var expected = new HashSet<int>(keys);
                foreach (var a in keys)
                    foreach (var b in keys)
                        expected.Add(BruteLca(rooted, a, b));
                var got = vt.Build(keys);
                Assert.Equal(expected.Count, got.Vertices.Length);
                Assert.True(expected.SetEquals(got.Vertices));
                for (var i = 0; i < got.Vertices.Length; i++)
                {
                    var a = rooted.Parent[got.Vertices[i]];
                    while (a >= 0 && !expected.Contains(a)) a = rooted.Parent[a];
                    Assert.Equal(a, got.Parent[i] < 0 ? -1 : got.Vertices[got.Parent[i]]);
                }
                var top = keys.Aggregate((x, y) => BruteLca(rooted, x, y));
                var covered = new HashSet<int>();
                foreach (var a in keys)
                    for (var x = a; x != top; x = rooted.Parent[x]) covered.Add(x);
                Assert.Equal(covered.Count, vt.SteinerEdges(keys));
            }
        }
    }
}
