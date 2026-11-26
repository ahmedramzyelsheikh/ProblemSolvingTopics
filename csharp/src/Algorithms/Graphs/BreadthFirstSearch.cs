namespace ProblemSolving.Algorithms.Graphs;

public sealed record BfsResult(int[] Distance, int[] Parent, int[] Origin);

public static class BreadthFirstSearch
{
    public static BfsResult Run(IReadOnlyList<List<int>> graph, int source) => MultiSource(graph, [source]);

    public static BfsResult MultiSource(IReadOnlyList<List<int>> graph, IEnumerable<int> sources)
    {
        var n = graph.Count;
        var distance = Enumerable.Repeat(-1, n).ToArray();
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var origin = Enumerable.Repeat(-1, n).ToArray();
        var pending = new Queue<int>();
        foreach (var s in sources)
        {
            GraphBuilder.CheckVertex(n, s);
            if (distance[s] == 0) continue;
            distance[s] = 0;
            origin[s] = s;
            pending.Enqueue(s);
        }
        while (pending.Count > 0)
        {
            var u = pending.Dequeue();
            foreach (var v in graph[u])
            {
                if (distance[v] != -1) continue;
                distance[v] = distance[u] + 1;
                parent[v] = u;
                origin[v] = origin[u];
                pending.Enqueue(v);
            }
        }
        return new BfsResult(distance, parent, origin);
    }

    public static List<int> ReconstructPath(BfsResult result, int target)
    {
        var path = new List<int>();
        if (result.Distance[target] == -1) return path;
        for (var v = target; v != -1; v = result.Parent[v]) path.Add(v);
        path.Reverse();
        return path;
    }
}
