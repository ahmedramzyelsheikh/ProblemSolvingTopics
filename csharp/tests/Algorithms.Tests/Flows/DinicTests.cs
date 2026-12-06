using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class DinicTests
{
    [Fact]
    public void AgreesWithEdmondsKarp()
    {
        var random = new Random(11101);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 2 + random.Next(25);
            var m = random.Next(90);
            var a = new FlowNetwork(n);
            var b = new FlowNetwork(n);
            for (var i = 0; i < m; i++)
            {
                int u = random.Next(n), v = random.Next(n);
                long c = random.Next(3) == 0 ? random.Next(1_000_000_000) : random.Next(10);
                a.AddEdge(u, v, c);
                b.AddEdge(u, v, c);
            }
            var solver = new Dinic(a);
            var value = solver.MaxFlow(0, n - 1);
            Assert.Equal(EdmondsKarp.MaxFlow(b, 0, n - 1), value);
            FlowTestHelpers.CheckValidFlow(a, 0, n - 1, value);
            Assert.True(solver.Levels[n - 1] < 0);
            long cut = 0;
            for (var id = 0; id < a.EdgeCount; id += 2)
            {
                if (solver.Levels[a.From(id)] >= 0 && solver.Levels[a.To(id)] < 0) cut += a.Capacity(id);
            }
            Assert.Equal(value, cut);
        }
    }

    [Fact]
    public void LimitedFlowAndEdgeDisjointPaths()
    {
        var g = new FlowNetwork(2);
        g.AddEdge(0, 1, 10);
        Assert.Equal(4, new Dinic(g).MaxFlow(0, 1, 4));
        Assert.Equal(6, Dinic.Run(g, 0, 1));

        var random = new Random(11102);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 2 + random.Next(8);
            var edges = Enumerable.Range(0, random.Next(20)).Select(_ => (random.Next(n), random.Next(n))).ToList();
            var check = new FlowNetwork(n);
            foreach (var (u, v) in edges) check.AddEdge(u, v, 1);
            var expected = EdmondsKarp.MaxFlow(check, 0, n - 1);
            var paths = Dinic.EdgeDisjointPaths(n, edges, 0, n - 1);
            Assert.Equal(expected, paths.Count);
            var available = edges.GroupBy(e => e).ToDictionary(group => group.Key, group => group.Count());
            foreach (var path in paths)
            {
                Assert.Equal(0, path[0]);
                Assert.Equal(n - 1, path[^1]);
                for (var i = 0; i + 1 < path.Count; i++) Assert.True(--available[(path[i], path[i + 1])] >= 0);
            }
        }
    }
}
