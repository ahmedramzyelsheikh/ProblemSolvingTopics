namespace ProblemSolving.Algorithms.Flows;

public static class MinCut
{
    /// <summary>
    /// Minimum s–t cut: max flow, then the residual reachable set S (SourceSide); Edges are the forward edges S → V \ S.
    /// </summary>
    public static (long Value, bool[] SourceSide, List<int> Edges) Find(FlowNetwork g, int source, int sink)
    {
        var solver = new Dinic(g);
        var value = solver.MaxFlow(source, sink);
        var side = Enumerable.Range(0, g.Size).Select(v => solver.Levels[v] >= 0).ToArray();
        var edges = new List<int>();
        for (var id = 0; id < g.EdgeCount; id += 2)
        {
            if (side[g.From(id)] && !side[g.To(id)]) edges.Add(id);
        }
        return (value, side, edges);
    }

    /// <summary>
    /// Maximum-weight closure (project selection): the best total weight of a set in which choosing a forces choosing
    /// b for every dependency (a, b).
    /// </summary>
    public static (long Value, bool[] Chosen) MaxWeightClosure(IReadOnlyList<long> weight, IEnumerable<(int A, int B)> dependencies)
    {
        var n = weight.Count;
        int source = n, sink = n + 1;
        var g = new FlowNetwork(n + 2);
        long positive = 0;
        var infinity = 1 + weight.Sum(Math.Abs);
        for (var v = 0; v < n; v++)
        {
            if (weight[v] > 0)
            {
                g.AddEdge(source, v, weight[v]);
                positive += weight[v];
            }
            else if (weight[v] < 0)
            {
                g.AddEdge(v, sink, -weight[v]);
            }
        }
        foreach (var (a, b) in dependencies) g.AddEdge(a, b, infinity);
        var (value, side, _) = Find(g, source, sink);
        return (positive - value, side[..n]);
    }
}
