namespace ProblemSolving.Algorithms.Flows;

/// <summary>
/// Dinic: BFS builds the level graph, DFS with per-vertex edge pointers pushes a blocking flow.
/// O(V²E) in general, O(E√V) on unit-capacity networks. Adds to the flow already in g.
/// </summary>
public sealed class Dinic(FlowNetwork g)
{
    private readonly int[] _level = new int[g.Size];
    private readonly int[] _next = new int[g.Size];

    /// <summary>Level of every vertex in the last BFS (−1 = unreachable).</summary>
    public IReadOnlyList<int> Levels => _level;

    public long MaxFlow(int source, int sink, long limit = long.MaxValue)
    {
        long total = 0;
        while (total < limit && BuildLevels(source, sink))
        {
            Array.Clear(_next);
            while (total < limit)
            {
                var pushed = Push(source, sink, limit - total);
                if (pushed == 0) break;
                total += pushed;
            }
        }
        return total;
    }

    public static long Run(FlowNetwork g, int source, int sink) => new Dinic(g).MaxFlow(source, sink);

    /// <summary>Maximum set of edge-disjoint source → sink paths (each directed edge used at most once).</summary>
    public static List<List<int>> EdgeDisjointPaths(int n, IEnumerable<(int U, int V)> edges, int source, int sink)
    {
        var g = new FlowNetwork(n);
        foreach (var (u, v) in edges) g.AddEdge(u, v, 1);
        Run(g, source, sink);
        var paths = new List<List<int>>();
        foreach (var (amount, path) in EdmondsKarp.Decompose(g, source, sink))
        {
            for (long k = 0; k < amount; k++) paths.Add(path);
        }
        return paths;
    }

    private bool BuildLevels(int source, int sink)
    {
        Array.Fill(_level, -1);
        _level[source] = 0;
        var queue = new Queue<int>();
        queue.Enqueue(source);
        while (queue.Count > 0)
        {
            var v = queue.Dequeue();
            foreach (var id in g.Out(v))
            {
                if (g.Residual(id) <= 0 || _level[g.To(id)] >= 0) continue;
                _level[g.To(id)] = _level[v] + 1;
                queue.Enqueue(g.To(id));
            }
        }
        return _level[sink] >= 0;
    }

    private long Push(int v, int sink, long amount)
    {
        if (v == sink) return amount;
        var edges = g.Out(v);
        for (; _next[v] < edges.Count; _next[v]++)
        {
            var id = edges[_next[v]];
            var u = g.To(id);
            if (_level[u] != _level[v] + 1 || g.Residual(id) <= 0) continue;
            var got = Push(u, sink, Math.Min(amount, g.Residual(id)));
            if (got <= 0) continue;
            g.Push(id, got);
            return got;
        }
        return 0;
    }
}
