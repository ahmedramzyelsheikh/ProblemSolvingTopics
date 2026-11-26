namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record ShortestPaths(long[] Distance, int[] Parent);

public static class Dijkstra
{
    public static ShortestPaths Run(IReadOnlyList<List<(int To, long Weight)>> graph, int source)
    {
        var n = graph.Count;
        var distance = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var heap = new PriorityQueue<int, long>();
        distance[source] = 0;
        heap.Enqueue(source, 0);
        while (heap.TryDequeue(out var u, out var d))
        {
            if (d != distance[u]) continue;
            foreach (var (v, w) in graph[u])
            {
                if (w < 0) throw new ArgumentException("Dijkstra needs non-negative weights.");
                var candidate = d + w;
                if (candidate >= distance[v]) continue;
                distance[v] = candidate;
                parent[v] = u;
                heap.Enqueue(v, candidate);
            }
        }
        return new ShortestPaths(distance, parent);
    }

    public static long[] Dense(long[,] weight, int source)
    {
        var n = weight.GetLength(0);
        var distance = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
        var done = new bool[n];
        distance[source] = 0;
        for (var round = 0; round < n; round++)
        {
            var u = -1;
            for (var v = 0; v < n; v++)
                if (!done[v] && distance[v] != Weighted.Unreachable && (u == -1 || distance[v] < distance[u])) u = v;
            if (u == -1) break;
            done[u] = true;
            for (var v = 0; v < n; v++)
            {
                if (weight[u, v] == Weighted.Unreachable) continue;
                if (weight[u, v] < 0) throw new ArgumentException("Dijkstra needs non-negative weights.");
                distance[v] = Math.Min(distance[v], distance[u] + weight[u, v]);
            }
        }
        return distance;
    }

    public static List<int> PathTo(ShortestPaths paths, int target)
    {
        var path = new List<int>();
        if (paths.Distance[target] == Weighted.Unreachable) return path;
        for (var v = target; v != -1; v = paths.Parent[v]) path.Add(v);
        path.Reverse();
        return path;
    }
}
