using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class CentroidDecompositionTests
{
    private static int[] DistancesFrom(List<int>[] adjacency, int source)
    {
        var dist = Enumerable.Repeat(-1, adjacency.Length).ToArray();
        var pending = new Queue<int>();
        dist[source] = 0;
        pending.Enqueue(source);
        while (pending.Count > 0)
        {
            var u = pending.Dequeue();
            foreach (var v in adjacency[u])
            {
                if (dist[v] >= 0) continue;
                dist[v] = dist[u] + 1;
                pending.Enqueue(v);
            }
        }
        return dist;
    }

    [Fact]
    public void DecompositionIsBalancedWithTrueDistances()
    {
        var random = new Random(811);
        for (var iteration = 0; iteration < 80; iteration++)
        {
            var n = 1 + random.Next(80);
            var adjacency = TreeFixtures.RandomTree(n, random, iteration % 3 == 0);
            var cd = new CentroidDecomposition(adjacency);
            var component = new int[n];
            for (var v = 0; v < n; v++)
            {
                var list = cd.Ancestors(v);
                Assert.Equal((v, 0), list[^1]);
                Assert.Equal(cd.Level(v) + 1, list.Count);
                Assert.True(1 << (list.Count - 1) <= n);
                var dist = DistancesFrom(adjacency, v);
                for (var i = 0; i < list.Count; i++)
                {
                    Assert.Equal(dist[list[i].Centroid], list[i].Distance);
                    component[list[i].Centroid]++;
                    if (i > 0) Assert.Equal(list[i - 1].Centroid, cd.Parent(list[i].Centroid));
                }
            }
            for (var c = 0; c < n; c++)
                if (cd.Parent(c) >= 0) Assert.True(2 * component[c] <= component[cd.Parent(c)]);
            Assert.Equal(n, component[cd.Root]);
        }
    }

    [Fact]
    public void FixedLengthPathsAndNearestMarked()
    {
        Assert.Equal(3, CentroidDecomposition.CountPathsOfLength(TreeTraversal.AdjacencyFromEdges(5, [(0, 1), (1, 2), (2, 3), (3, 4)]), 2));
        var random = new Random(812);
        for (var iteration = 0; iteration < 80; iteration++)
        {
            var n = 1 + random.Next(60);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var dist = Enumerable.Range(0, n).Select(v => DistancesFrom(adjacency, v)).ToArray();
            for (var length = 1; length <= 6; length++)
            {
                long expected = 0;
                for (var u = 0; u < n; u++)
                    for (var v = u + 1; v < n; v++)
                        if (dist[u][v] == length) expected++;
                Assert.Equal(expected, CentroidDecomposition.CountPathsOfLength(adjacency, length));
            }
            var nearest = new NearestMarked(adjacency);
            var marked = new List<int>();
            for (var step = 0; step < 60; step++)
            {
                var v = random.Next(n);
                if (random.Next(2) == 0)
                {
                    nearest.Mark(v);
                    marked.Add(v);
                }
                Assert.Equal(marked.Count == 0 ? -1 : marked.Min(m => dist[v][m]), nearest.Nearest(v));
            }
        }
    }
}
