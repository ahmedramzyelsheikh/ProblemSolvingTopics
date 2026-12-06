namespace ProblemSolving.Algorithms.Flows;

/// <summary>
/// Flows where every edge must carry between Low and High units. Reduction: send Low on every edge for free, record
/// the imbalance at each vertex, and let a plain max flow from a new source S' to a new sink T' repair it; the bounds
/// are satisfiable exactly when that flow saturates S'.
/// </summary>
public sealed class FlowWithDemands(int n)
{
    private readonly List<(int From, int To, long Low, long High)> _edges = [];
    private readonly List<long> _flow = [];

    public int AddEdge(int from, int to, long low, long high)
    {
        _edges.Add((from, to, low, high));
        _flow.Add(0);
        return _edges.Count - 1;
    }

    /// <summary>Flow on edge i (including its lower bound) after the last successful call.</summary>
    public long Flow(int i) => _flow[i];

    public bool FeasibleCirculation() => Solve(-1, -1, Goal.Feasible).HasValue;

    /// <summary>The largest s → t flow within the bounds, or null if no feasible flow exists.</summary>
    public long? MaxFlow(int source, int sink) => Solve(source, sink, Goal.Maximum);

    /// <summary>The smallest non-negative s → t flow within the bounds, or null if no feasible flow exists.</summary>
    public long? MinFlow(int source, int sink) => Solve(source, sink, Goal.Minimum);

    private enum Goal
    {
        Feasible,
        Maximum,
        Minimum,
    }

    private long? Solve(int source, int sink, Goal goal)
    {
        int superSource = n, superSink = n + 1;
        var g = new FlowNetwork(n + 2);
        var excess = new long[n];
        var ids = new List<int>();
        long infinity = 1;
        foreach (var (from, to, low, high) in _edges)
        {
            if (low > high) return null;
            ids.Add(g.AddEdge(from, to, high - low));
            excess[to] += low;
            excess[from] -= low;
            infinity += high;
        }
        long required = 0;
        for (var v = 0; v < n; v++)
        {
            if (excess[v] > 0)
            {
                g.AddEdge(superSource, v, excess[v]);
                required += excess[v];
            }
            else if (excess[v] < 0)
            {
                g.AddEdge(v, superSink, -excess[v]);
            }
        }
        var back = goal == Goal.Feasible ? -1 : g.AddEdge(sink, source, infinity);
        if (Dinic.Run(g, superSource, superSink) != required) return null;
        long value = 0;
        if (back >= 0)
        {
            value = g.Flow(back);
            g.Push(back, -value);
            if (goal == Goal.Maximum)
            {
                value += Dinic.Run(g, source, sink);
            }
            else
            {
                g.Push(back, g.Capacity(back));
                value -= new Dinic(g).MaxFlow(sink, source, value);
            }
        }
        for (var i = 0; i < _edges.Count; i++) _flow[i] = _edges[i].Low + g.Flow(ids[i]);
        return value;
    }
}
