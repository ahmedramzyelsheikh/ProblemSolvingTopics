using System.Numerics;
using ProblemSolving.Algorithms.GraphAlgorithms;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class MinimumSpanningTreeTests
{
    [Fact]
    public void AllAlgorithmsMatchBruteForce()
    {
        List<WeightedEdge> edges = [new(0, 1, 4), new(0, 2, 1), new(1, 2, 2), new(1, 3, 5), new(2, 3, 8), new(3, 4, 3)];
        Assert.Equal(11, MinimumSpanningTree.Kruskal(5, edges).Weight);
        Assert.Equal(11, MinimumSpanningTree.Prim(5, edges).Weight);
        Assert.Equal(11, MinimumSpanningTree.Boruvka(5, edges).Weight);
        const long inf = Weighted.Unreachable;
        Assert.Equal(3, MinimumSpanningTree.PrimDense(new long[,] { { inf, 4, 1 }, { 4, inf, 2 }, { 1, 2, inf } }));
        Assert.Null(MinimumSpanningTree.PrimDense(new long[,] { { inf, inf }, { inf, inf } }));
        var random = new Random(605);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(7);
            var m = random.Next(11);
            var edgesR = WeightedTestSupport.RandomEdges(n, m, -5, 10, random);
            var all = new DisjointSetUnion(n);
            foreach (var e in edgesR) all.Unite(e.From, e.To);
            var components = all.Components;
            long? best = null;
            for (var mask = 0; mask < 1 << m; mask++)
            {
                if (BitOperations.PopCount((uint)mask) != n - components) continue;
                var dsu = new DisjointSetUnion(n);
                long total = 0;
                var forest = true;
                for (var i = 0; i < m && forest; i++)
                {
                    if ((mask >> i & 1) == 0) continue;
                    forest = dsu.Unite(edgesR[i].From, edgesR[i].To);
                    total += edgesR[i].Weight;
                }
                if (forest && (best is null || total < best)) best = total;
            }
            Assert.NotNull(best);
            foreach (var forest in new[] { MinimumSpanningTree.Kruskal(n, edgesR), MinimumSpanningTree.Prim(n, edgesR), MinimumSpanningTree.Boruvka(n, edgesR) })
            {
                Assert.Equal(best, forest.Weight);
                Assert.Equal(components, forest.Components);
                var dsu = new DisjointSetUnion(n);
                long total = 0;
                foreach (var id in forest.Edges)
                {
                    Assert.True(dsu.Unite(edgesR[id].From, edgesR[id].To));
                    total += edgesR[id].Weight;
                }
                Assert.Equal(forest.Weight, total);
                Assert.Equal(components, dsu.Components);
            }
            var matrix = new long[n, n];
            for (var i = 0; i < n; i++)
                for (var j = 0; j < n; j++) matrix[i, j] = inf;
            foreach (var e in edgesR)
            {
                if (e.From == e.To) continue;
                var w = Math.Min(matrix[e.From, e.To], e.Weight);
                matrix[e.From, e.To] = w;
                matrix[e.To, e.From] = w;
            }
            var dense = MinimumSpanningTree.PrimDense(matrix);
            Assert.Equal(components == 1, dense is not null);
            if (dense is not null) Assert.Equal(best, dense);
        }
    }
}
