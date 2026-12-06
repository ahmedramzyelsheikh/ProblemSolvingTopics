using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class MinCutTests
{
    [Fact]
    public void ValueSidesAndEdges()
    {
        var random = new Random(11201);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 2 + random.Next(7);
            var edges = FlowTestHelpers.RandomEdges(random, n, random.Next(16), 6);
            var g = new FlowNetwork(n);
            foreach (var (u, v, c) in edges) g.AddEdge(u, v, c);
            var (value, side, cutEdges) = MinCut.Find(g, 0, n - 1);
            Assert.Equal(FlowTestHelpers.BruteMinCut(n, edges, 0, n - 1), value);
            Assert.True(side[0]);
            Assert.False(side[n - 1]);
            foreach (var id in cutEdges) Assert.Equal(g.Capacity(id), g.Flow(id));
            Assert.Equal(value, cutEdges.Sum(g.Capacity));
        }
    }

    [Fact]
    public void ClosureEqualsTheBestClosedSubset()
    {
        var (example, set) = MinCut.MaxWeightClosure([5, -3, 4, -6], [(0, 1), (2, 3)]);
        Assert.Equal(2, example);
        Assert.Equal([true, true, false, false], set);
        var random = new Random(11202);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(9);
            var weight = Enumerable.Range(0, n).Select(_ => (long)random.Next(21) - 10).ToArray();
            var dependencies = Enumerable.Range(0, random.Next(12)).Select(_ => (random.Next(n), random.Next(n))).ToList();
            long best = 0;
            for (var mask = 0; mask < 1 << n; mask++)
            {
                if (!dependencies.All(d => (mask >> d.Item1 & 1) == 0 || (mask >> d.Item2 & 1) == 1)) continue;
                best = Math.Max(best, Enumerable.Range(0, n).Where(v => (mask >> v & 1) == 1).Sum(v => weight[v]));
            }
            var (value, chosen) = MinCut.MaxWeightClosure(weight, dependencies);
            Assert.Equal(best, value);
            Assert.Equal(value, Enumerable.Range(0, n).Where(v => chosen[v]).Sum(v => weight[v]));
            Assert.All(dependencies, d => Assert.True(!chosen[d.Item1] || chosen[d.Item2]));
        }
    }
}
