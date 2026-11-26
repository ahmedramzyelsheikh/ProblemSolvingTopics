using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class EulerPathTests
{
    [Fact]
    public void PathsAndCircuits()
    {
        List<(int U, int V)> edges = [(0, 1), (1, 2), (2, 0), (0, 3)];
        var path = EulerPath.Find(4, edges, false);
        Assert.NotNull(path);
        Assert.True(UsesEveryEdgeOnce(edges, path, false));
        Assert.Contains(path[0], new[] { 0, 3 });
        Assert.Equal(3, EulerPath.Find(4, edges, false, 3)![0]);
        Assert.Null(EulerPath.Find(4, edges, false, 1));
        Assert.Equal([1, 2, 0, 1], EulerPath.Find(3, [(0, 1), (1, 2), (2, 0)], true, 1));
        Assert.Null(EulerPath.Find(4, [(0, 1), (2, 3)], true));
        Assert.Equal([0], EulerPath.Find(3, [], true));
        var random = new Random(615);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(5);
            var edgesR = ConnectivityTestSupport.RandomEdges(n, random.Next(7), random);
            foreach (var directed in new[] { true, false })
            {
                var got = EulerPath.Find(n, edgesR, directed);
                Assert.Equal(BruteForce(n, edgesR, directed), got is not null);
                if (got is not null) Assert.True(UsesEveryEdgeOnce(edgesR, got, directed));
            }
        }
    }

    private static (int, int) Key(int u, int v, bool directed) => directed ? (u, v) : (Math.Min(u, v), Math.Max(u, v));

    private static bool UsesEveryEdgeOnce(List<(int U, int V)> edges, List<int> path, bool directed)
    {
        if (path.Count != edges.Count + 1) return false;
        var available = edges.Select(e => Key(e.U, e.V, directed)).ToList();
        for (var i = 1; i < path.Count; i++)
            if (!available.Remove(Key(path[i - 1], path[i], directed))) return false;
        return true;
    }

    private static bool BruteForce(int n, List<(int U, int V)> edges, bool directed)
    {
        var used = new bool[edges.Count];
        bool Extend(int u, int depth)
        {
            if (depth == edges.Count) return true;
            for (var id = 0; id < edges.Count; id++)
            {
                if (used[id]) continue;
                var next = edges[id].U == u ? edges[id].V : !directed && edges[id].V == u ? edges[id].U : -1;
                if (next == -1) continue;
                used[id] = true;
                if (Extend(next, depth + 1)) return true;
                used[id] = false;
            }
            return false;
        }
        return Enumerable.Range(0, n).Any(s => Extend(s, 0));
    }
}
