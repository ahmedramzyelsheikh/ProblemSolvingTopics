using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record SpanningForest(long Weight, List<int> Edges, int Components);

public static class MinimumSpanningTree
{
    public static SpanningForest Kruskal(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var order = Enumerable.Range(0, edges.Count).OrderBy(id => edges[id].Weight).ThenBy(id => id);
        var dsu = new DisjointSetUnion(n);
        long weight = 0;
        var chosen = new List<int>();
        foreach (var id in order)
        {
            if (!dsu.Unite(edges[id].From, edges[id].To)) continue;
            weight += edges[id].Weight;
            chosen.Add(id);
        }
        return new SpanningForest(weight, chosen, dsu.Components);
    }

    public static SpanningForest Prim(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var incident = new List<(int To, int Id)>[n];
        for (var i = 0; i < n; i++) incident[i] = [];
        for (var id = 0; id < edges.Count; id++)
        {
            incident[edges[id].From].Add((edges[id].To, id));
            incident[edges[id].To].Add((edges[id].From, id));
        }
        var inTree = new bool[n];
        long weight = 0;
        var chosen = new List<int>();
        var components = 0;
        var heap = new PriorityQueue<(int Edge, int Vertex), (long Weight, int Edge)>();
        for (var root = 0; root < n; root++)
        {
            if (inTree[root]) continue;
            components++;
            heap.Enqueue((-1, root), (0, -1));
            while (heap.TryDequeue(out var item, out var priority))
            {
                if (inTree[item.Vertex]) continue;
                inTree[item.Vertex] = true;
                if (item.Edge >= 0)
                {
                    weight += priority.Weight;
                    chosen.Add(item.Edge);
                }
                foreach (var (to, id) in incident[item.Vertex])
                    if (!inTree[to]) heap.Enqueue((id, to), (edges[id].Weight, id));
            }
        }
        return new SpanningForest(weight, chosen, components);
    }

    public static long? PrimDense(long[,] weight)
    {
        var n = weight.GetLength(0);
        if (n == 0) return 0;
        var best = Enumerable.Repeat(Weighted.Unreachable, n).ToArray();
        var inTree = new bool[n];
        best[0] = 0;
        long total = 0;
        for (var round = 0; round < n; round++)
        {
            var u = -1;
            for (var v = 0; v < n; v++)
                if (!inTree[v] && (u == -1 || best[v] < best[u])) u = v;
            if (best[u] == Weighted.Unreachable) return null;
            inTree[u] = true;
            total += best[u];
            for (var v = 0; v < n; v++)
                if (!inTree[v] && weight[u, v] < best[v]) best[v] = weight[u, v];
        }
        return total;
    }

    public static SpanningForest Boruvka(int n, IReadOnlyList<WeightedEdge> edges)
    {
        var dsu = new DisjointSetUnion(n);
        long weight = 0;
        var chosen = new List<int>();
        bool Better(int a, int b) => b < 0 || edges[a].Weight < edges[b].Weight || (edges[a].Weight == edges[b].Weight && a < b);
        while (true)
        {
            var cheapest = Enumerable.Repeat(-1, n).ToArray();
            for (var id = 0; id < edges.Count; id++)
            {
                var a = dsu.Find(edges[id].From);
                var b = dsu.Find(edges[id].To);
                if (a == b) continue;
                if (Better(id, cheapest[a])) cheapest[a] = id;
                if (Better(id, cheapest[b])) cheapest[b] = id;
            }
            var merged = false;
            foreach (var id in cheapest)
            {
                if (id < 0 || !dsu.Unite(edges[id].From, edges[id].To)) continue;
                weight += edges[id].Weight;
                chosen.Add(id);
                merged = true;
            }
            if (!merged) break;
        }
        return new SpanningForest(weight, chosen, dsu.Components);
    }
}
