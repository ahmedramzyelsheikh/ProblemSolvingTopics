using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class ZeroOneBfsTests
{
    [Fact]
    public void MatchesBellmanFord()
    {
        var graph = new List<(int To, int Weight)>[4];
        for (var i = 0; i < 4; i++) graph[i] = [];
        graph[0].Add((1, 1));
        graph[0].Add((2, 0));
        graph[2].Add((1, 0));
        graph[1].Add((3, 1));
        Assert.Equal([0, 0, 0, 1], ZeroOneBfs.Run(graph, 0));
        graph[3].Add((0, 2));
        Assert.Throws<ArgumentException>(() => ZeroOneBfs.Run(graph, 0));
        var random = new Random(505);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(25);
            var g = new List<(int To, int Weight)>[n];
            for (var i = 0; i < n; i++) g[i] = [];
            var m = random.Next(60);
            for (var i = 0; i < m; i++) g[random.Next(n)].Add((random.Next(n), random.Next(2)));
            var source = random.Next(n);
            var d = Enumerable.Repeat(-1, n).ToArray();
            d[source] = 0;
            for (var round = 0; round < n; round++)
                for (var u = 0; u < n; u++)
                {
                    if (d[u] == -1) continue;
                    foreach (var (v, w) in g[u])
                        if (d[v] == -1 || d[u] + w < d[v]) d[v] = d[u] + w;
                }
            Assert.Equal(d, ZeroOneBfs.Run(g, source));
        }
    }
}
