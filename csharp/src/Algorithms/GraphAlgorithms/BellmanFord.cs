namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record BellmanFordResult(long[] Distance, int[] Parent, bool NegativeCycle);

public static class BellmanFord
{
    public static BellmanFordResult Run(int n, IReadOnlyList<WeightedEdge> edges, int source)
    {
        var distance = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
        var parent = Enumerable.Repeat(-1, n).ToArray();
        distance[source] = 0;
        for (var round = 0; round + 1 < n; round++)
        {
            var changed = false;
            foreach (var e in edges)
            {
                if (distance[e.From] == Weighted.Unreachable) continue;
                if (distance[e.From] + e.Weight >= distance[e.To]) continue;
                distance[e.To] = distance[e.From] + e.Weight;
                parent[e.To] = e.From;
                changed = true;
            }
            if (!changed) break;
        }
        var outgoing = new List<int>[n];
        for (var i = 0; i < n; i++) outgoing[i] = [];
        var marked = new bool[n];
        var spread = new Queue<int>();
        foreach (var e in edges)
        {
            outgoing[e.From].Add(e.To);
            if (distance[e.From] == Weighted.Unreachable) continue;
            if (distance[e.From] + e.Weight < distance[e.To] && !marked[e.To])
            {
                marked[e.To] = true;
                spread.Enqueue(e.To);
            }
        }
        var negativeCycle = spread.Count > 0;
        while (spread.Count > 0)
        {
            var u = spread.Dequeue();
            distance[u] = Weighted.NegativeInfinity;
            foreach (var v in outgoing[u])
            {
                if (marked[v]) continue;
                marked[v] = true;
                spread.Enqueue(v);
            }
        }
        return new BellmanFordResult(distance, parent, negativeCycle);
    }

    public static List<int>? FindNegativeCycle(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var distance = new long[n];
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var last = -1;
        for (var round = 0; round < n; round++)
        {
            last = -1;
            foreach (var e in edges)
            {
                if (distance[e.From] + e.Weight >= distance[e.To]) continue;
                distance[e.To] = distance[e.From] + e.Weight;
                parent[e.To] = e.From;
                last = e.To;
            }
            if (last == -1) return null;
        }
        var v = last;
        for (var i = 0; i < n; i++) v = parent[v];
        var cycle = new List<int> { v };
        for (var u = parent[v]; u != v; u = parent[u]) cycle.Add(u);
        cycle.Reverse();
        return cycle;
    }
}
