using ProblemSolving.Algorithms.AdvancedTrees;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class RerootingTests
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
    public void SumsOfDistancesAndEccentricities()
    {
        var star = TreeTraversal.AdjacencyFromEdges(6, [(0, 1), (0, 2), (2, 3), (2, 4), (2, 5)]);
        Assert.Equal([8L, 12, 6, 10, 10, 10], Rerooting.SumOfDistances(star));
        Assert.Equal([2, 3, 2, 3, 3, 3], Rerooting.FarthestDistances(star));
        var random = new Random(804);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var adjacency = TreeFixtures.RandomTree(n, random);
            var sums = Rerooting.SumOfDistances(adjacency);
            var far = Rerooting.FarthestDistances(adjacency);
            for (var v = 0; v < n; v++)
            {
                var dist = DistancesFrom(adjacency, v);
                Assert.Equal(dist.Sum(x => (long)x), sums[v]);
                Assert.Equal(dist.Max(), far[v]);
            }
        }
    }

    [Fact]
    public void CustomCombinationCountsVertices()
    {
        var random = new Random(805);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var n = 1 + random.Next(40);
            var sizes = Rerooting.Reroot(TreeFixtures.RandomTree(n, random), 0L, (a, b) => a + b, (s, _, _) => s, (acc, _) => acc + 1);
            Assert.All(sizes, s => Assert.Equal(n, s));
        }
    }
}
