using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class TopologicalSortTests
{
    [Fact]
    public void OrdersAndCycleRejection()
    {
        var dag = GraphBuilder.FromEdges(6, [(5, 2), (5, 0), (4, 0), (4, 1), (2, 3), (3, 1)], true);
        Assert.Equal([4, 5, 0, 2, 3, 1], TopologicalSort.Smallest(dag));
        Assert.True(Respects(dag, TopologicalSort.Kahn(dag)!));
        Assert.True(Respects(dag, TopologicalSort.ByDfs(dag)!));
        var cyclic = GraphBuilder.FromEdges(3, [(0, 1), (1, 2), (2, 1)], true);
        Assert.Null(TopologicalSort.Kahn(cyclic));
        Assert.Null(TopologicalSort.ByDfs(cyclic));
        Assert.Null(TopologicalSort.Smallest(GraphBuilder.FromEdges(1, [(0, 0)], true)));
        var random = new Random(506);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(8);
            var g = GraphBuilder.FromEdges(n, GraphTestSupport.RandomEdges(n, random.Next(12), random), true);
            var d = GraphTestSupport.FloydWarshall(g);
            var cyclicGraph = Enumerable.Range(0, n).Any(u => g[u].Any(v => d[v, u] != -1));
            var kahn = TopologicalSort.Kahn(g);
            var dfs = TopologicalSort.ByDfs(g);
            var smallest = TopologicalSort.Smallest(g);
            Assert.Equal(!cyclicGraph, kahn is not null);
            Assert.Equal(!cyclicGraph, dfs is not null);
            Assert.Equal(!cyclicGraph, smallest is not null);
            if (cyclicGraph) continue;
            Assert.True(Respects(g, kahn!));
            Assert.True(Respects(g, dfs!));
            Assert.Equal(Permutations(n).First(p => Respects(g, p)), smallest);
        }
    }

    private static bool Respects(IReadOnlyList<List<int>> g, IReadOnlyList<int> order)
    {
        if (order.Count != g.Count) return false;
        var position = new int[g.Count];
        for (var i = 0; i < order.Count; i++) position[order[i]] = i;
        return Enumerable.Range(0, g.Count).All(u => g[u].All(v => position[u] < position[v]));
    }

    private static IEnumerable<List<int>> Permutations(int n)
    {
        var p = Enumerable.Range(0, n).ToArray();
        while (true)
        {
            yield return [.. p];
            var i = n - 2;
            while (i >= 0 && p[i] >= p[i + 1]) i--;
            if (i < 0) yield break;
            var j = n - 1;
            while (p[j] <= p[i]) j--;
            (p[i], p[j]) = (p[j], p[i]);
            Array.Reverse(p, i + 1, n - i - 1);
        }
    }
}
