namespace ProblemSolving.Algorithms.Graphs;

public static class ZeroOneBfs
{
    public static int[] Run(IReadOnlyList<List<(int To, int Weight)>> graph, int source)
    {
        var n = graph.Count;
        GraphBuilder.CheckVertex(n, source);
        var distance = Enumerable.Repeat(-1, n).ToArray();
        var done = new bool[n];
        var pending = new LinkedList<int>();
        distance[source] = 0;
        pending.AddLast(source);
        while (pending.Count > 0)
        {
            var u = pending.First!.Value;
            pending.RemoveFirst();
            if (done[u]) continue;
            done[u] = true;
            foreach (var (v, w) in graph[u])
            {
                if (w != 0 && w != 1) throw new ArgumentException("Weights must be 0 or 1.");
                var candidate = distance[u] + w;
                if (distance[v] != -1 && distance[v] <= candidate) continue;
                distance[v] = candidate;
                if (w == 0) pending.AddFirst(v);
                else pending.AddLast(v);
            }
        }
        return distance;
    }
}
