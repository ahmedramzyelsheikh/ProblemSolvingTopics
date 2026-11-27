namespace ProblemSolving.Algorithms.DynamicProgramming;

public readonly record struct WeightedArc(int From, int To, long Weight);

public sealed record DagPaths(long[] Distance, int[] Parent);

public static class DagDp
{
    public static List<int> Order(int n, IReadOnlyList<WeightedArc> arcs)
    {
        var indegree = new int[n];
        var outgoing = new List<int>[n];
        for (var v = 0; v < n; v++) outgoing[v] = [];
        foreach (var arc in arcs)
        {
            if (arc.From < 0 || arc.From >= n || arc.To < 0 || arc.To >= n) throw new ArgumentOutOfRangeException(nameof(arcs));
            outgoing[arc.From].Add(arc.To);
            indegree[arc.To]++;
        }
        var order = Enumerable.Range(0, n).Where(v => indegree[v] == 0).ToList();
        for (var i = 0; i < order.Count; i++)
            foreach (var w in outgoing[order[i]])
                if (--indegree[w] == 0) order.Add(w);
        if (order.Count != n) throw new ArgumentException("The graph has a cycle.", nameof(arcs));
        return order;
    }

    public static DagPaths LongestPaths(int n, IReadOnlyList<WeightedArc> arcs, int source) => BestPaths(n, arcs, source, true);

    public static DagPaths ShortestPaths(int n, IReadOnlyList<WeightedArc> arcs, int source) => BestPaths(n, arcs, source, false);

    public static List<int> PathTo(DagPaths paths, int source, int target)
    {
        if (paths.Distance[target] is long.MinValue or long.MaxValue) return [];
        var path = new List<int>();
        for (var v = target; v != -1; v = v == source ? -1 : paths.Parent[v]) path.Add(v);
        path.Reverse();
        return path;
    }

    public static long[] CountPaths(int n, IReadOnlyList<WeightedArc> arcs, int source, long mod)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(source);
        ArgumentOutOfRangeException.ThrowIfGreaterThanOrEqual(source, n);
        var order = Order(n, arcs);
        var outgoing = Outgoing(n, arcs);
        var ways = new long[n];
        ways[source] = 1 % mod;
        foreach (var v in order)
            foreach (var arc in outgoing[v]) ways[arc.To] = (ways[arc.To] + ways[v]) % mod;
        return ways;
    }

    private static List<WeightedArc>[] Outgoing(int n, IReadOnlyList<WeightedArc> arcs)
    {
        var outgoing = new List<WeightedArc>[n];
        for (var v = 0; v < n; v++) outgoing[v] = [];
        foreach (var arc in arcs) outgoing[arc.From].Add(arc);
        return outgoing;
    }

    private static DagPaths BestPaths(int n, IReadOnlyList<WeightedArc> arcs, int source, bool longest)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(source);
        ArgumentOutOfRangeException.ThrowIfGreaterThanOrEqual(source, n);
        var order = Order(n, arcs);
        var outgoing = Outgoing(n, arcs);
        var none = longest ? long.MinValue : long.MaxValue;
        var distance = Enumerable.Repeat(none, n).ToArray();
        var parent = Enumerable.Repeat(-1, n).ToArray();
        distance[source] = 0;
        foreach (var v in order)
        {
            if (distance[v] == none) continue;
            foreach (var arc in outgoing[v])
            {
                var candidate = distance[v] + arc.Weight;
                if (distance[arc.To] == none || (longest ? candidate > distance[arc.To] : candidate < distance[arc.To]))
                {
                    distance[arc.To] = candidate;
                    parent[arc.To] = v;
                }
            }
        }
        return new DagPaths(distance, parent);
    }
}
