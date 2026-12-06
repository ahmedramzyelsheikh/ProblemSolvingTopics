namespace ProblemSolving.Algorithms.Flows;

public static class EdmondsKarp
{
    /// <summary>Augments along shortest residual paths (BFS), O(V·E²). Returns the flow added to g.</summary>
    public static long MaxFlow(FlowNetwork g, int source, int sink)
    {
        long total = 0;
        var parentEdge = new int[g.Size];
        while (true)
        {
            Array.Fill(parentEdge, -1);
            var seen = new bool[g.Size];
            seen[source] = true;
            var queue = new Queue<int>();
            queue.Enqueue(source);
            while (queue.Count > 0 && !seen[sink])
            {
                var v = queue.Dequeue();
                foreach (var id in g.Out(v))
                {
                    var u = g.To(id);
                    if (seen[u] || g.Residual(id) <= 0) continue;
                    seen[u] = true;
                    parentEdge[u] = id;
                    queue.Enqueue(u);
                }
            }
            if (!seen[sink]) break;
            var bottleneck = long.MaxValue;
            for (var v = sink; v != source; v = g.From(parentEdge[v])) bottleneck = Math.Min(bottleneck, g.Residual(parentEdge[v]));
            for (var v = sink; v != source; v = g.From(parentEdge[v])) g.Push(parentEdge[v], bottleneck);
            total += bottleneck;
        }
        return total;
    }

    /// <summary>Splits the flow leaving source into source → sink paths with amounts (cycles are ignored).</summary>
    public static List<(long Amount, List<int> Path)> Decompose(FlowNetwork g, int source, int sink)
    {
        var remaining = new long[g.EdgeCount];
        for (var id = 0; id < g.EdgeCount; id += 2) remaining[id] = Math.Max(0, g.Flow(id));
        var paths = new List<(long, List<int>)>();
        while (source != sink)
        {
            var parentEdge = Enumerable.Repeat(-1, g.Size).ToArray();
            var seen = new bool[g.Size];
            seen[source] = true;
            var stack = new Stack<int>();
            stack.Push(source);
            while (stack.Count > 0 && !seen[sink])
            {
                var v = stack.Pop();
                foreach (var id in g.Out(v))
                {
                    if (id % 2 != 0 || remaining[id] <= 0 || seen[g.To(id)]) continue;
                    seen[g.To(id)] = true;
                    parentEdge[g.To(id)] = id;
                    stack.Push(g.To(id));
                }
            }
            if (!seen[sink]) break;
            var amount = long.MaxValue;
            var path = new List<int> { sink };
            for (var v = sink; v != source; v = g.From(parentEdge[v]))
            {
                amount = Math.Min(amount, remaining[parentEdge[v]]);
                path.Add(g.From(parentEdge[v]));
            }
            for (var v = sink; v != source; v = g.From(parentEdge[v])) remaining[parentEdge[v]] -= amount;
            path.Reverse();
            paths.Add((amount, path));
        }
        return paths;
    }
}
