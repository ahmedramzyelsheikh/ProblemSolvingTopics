using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class DagDpTests
{
    [Fact]
    public void PathsMatchExhaustiveWalks()
    {
        WeightedArc[] arcs = [new(0, 1, 1), new(1, 3, 1), new(0, 2, 1), new(2, 3, 1), new(3, 4, 1), new(0, 4, 1)];
        var longest = DagDp.LongestPaths(5, arcs, 0);
        Assert.Equal(3, longest.Distance[4]);
        Assert.Equal(4, DagDp.PathTo(longest, 0, 4).Count);
        Assert.Equal(1, DagDp.ShortestPaths(5, arcs, 0).Distance[4]);
        Assert.Equal(3, DagDp.CountPaths(5, arcs, 0, 1_000_000_007)[4]);
        Assert.Throws<ArgumentException>(() => DagDp.Order(2, [new(0, 1, 1), new(1, 0, 1)]));
        var random = new Random(907);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(8);
            var label = Enumerable.Range(0, n).ToArray();
            random.Shuffle(label);
            var edges = new List<WeightedArc>();
            for (var i = 0; i < n; i++)
                for (var j = i + 1; j < n; j++)
                    if (random.Next(3) == 0) edges.Add(new WeightedArc(label[i], label[j], random.Next(21) - 10));
            var source = random.Next(n);
            var bestLong = Enumerable.Repeat(long.MinValue, n).ToArray();
            var bestShort = Enumerable.Repeat(long.MaxValue, n).ToArray();
            var ways = new long[n];
            void Walk(int v, long length)
            {
                bestLong[v] = Math.Max(bestLong[v], length);
                bestShort[v] = Math.Min(bestShort[v], length);
                ways[v]++;
                foreach (var e in edges)
                    if (e.From == v) Walk(e.To, length + e.Weight);
            }
            Walk(source, 0);
            var lp = DagDp.LongestPaths(n, edges, source);
            var sp = DagDp.ShortestPaths(n, edges, source);
            var cp = DagDp.CountPaths(n, edges, source, 1_000_000_007);
            for (var v = 0; v < n; v++)
            {
                Assert.Equal(bestLong[v], lp.Distance[v]);
                Assert.Equal(bestShort[v], sp.Distance[v]);
                Assert.Equal(ways[v], cp[v]);
                var route = DagDp.PathTo(lp, source, v);
                if (bestLong[v] == long.MinValue)
                {
                    Assert.Empty(route);
                    continue;
                }
                Assert.Equal(source, route[0]);
                Assert.Equal(v, route[^1]);
                long length = 0;
                for (var i = 0; i + 1 < route.Count; i++) length += edges.Single(e => e.From == route[i] && e.To == route[i + 1]).Weight;
                Assert.Equal(bestLong[v], length);
            }
        }
    }
}
