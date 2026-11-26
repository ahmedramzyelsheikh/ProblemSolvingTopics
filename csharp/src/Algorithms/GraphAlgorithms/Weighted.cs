namespace ProblemSolving.Algorithms.GraphAlgorithms;

public readonly record struct WeightedEdge(int From, int To, long Weight);

public static class Weighted
{
    public const long Unreachable = long.MaxValue;
    public const long NegativeInfinity = long.MinValue;

    public static List<(int To, long Weight)>[] Graph(int n, IEnumerable<WeightedEdge> edges, bool directed)
    {
        var graph = new List<(int To, long Weight)>[n];
        for (var i = 0; i < n; i++) graph[i] = [];
        foreach (var e in edges)
        {
            if (e.From < 0 || e.From >= n || e.To < 0 || e.To >= n) throw new ArgumentOutOfRangeException(nameof(edges), "Vertex out of range.");
            graph[e.From].Add((e.To, e.Weight));
            if (!directed) graph[e.To].Add((e.From, e.Weight));
        }
        return graph;
    }
}
