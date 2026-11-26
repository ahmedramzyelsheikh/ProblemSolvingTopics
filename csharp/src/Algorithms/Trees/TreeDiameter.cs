namespace ProblemSolving.Algorithms.Trees;

public sealed record Diameter(long Length, List<int> Path);

public static class TreeDiameter
{
    public static List<(int To, long Weight)>[] UnitWeights(IReadOnlyList<List<int>> adjacency)
    {
        var weighted = new List<(int To, long Weight)>[adjacency.Count];
        for (var u = 0; u < adjacency.Count; u++) weighted[u] = adjacency[u].Select(v => (v, 1L)).ToList();
        return weighted;
    }

    public static long[] DistancesFrom(IReadOnlyList<List<(int To, long Weight)>> adjacency, int source) =>
        DistancesFrom(adjacency, source, out _);

    public static long[] DistancesFrom(IReadOnlyList<List<(int To, long Weight)>> adjacency, int source, out int[] parent)
    {
        var n = adjacency.Count;
        var distance = Enumerable.Repeat(-1L, n).ToArray();
        parent = Enumerable.Repeat(-1, n).ToArray();
        var pending = new Stack<int>();
        distance[source] = 0;
        pending.Push(source);
        while (pending.Count > 0)
        {
            var u = pending.Pop();
            foreach (var (v, w) in adjacency[u])
            {
                if (v == parent[u]) continue;
                if (w < 0) throw new ArgumentException("Edge weights must be non-negative.");
                parent[v] = u;
                distance[v] = distance[u] + w;
                pending.Push(v);
            }
        }
        return distance;
    }

    public static Diameter Find(IReadOnlyList<List<(int To, long Weight)>> adjacency)
    {
        if (adjacency.Count == 0) throw new ArgumentException("Empty tree.");
        var fromZero = DistancesFrom(adjacency, 0);
        var a = Array.IndexOf(fromZero, fromZero.Max());
        var fromA = DistancesFrom(adjacency, a, out var parent);
        var b = Array.IndexOf(fromA, fromA.Max());
        var path = new List<int>();
        for (var v = b; v != -1; v = parent[v]) path.Add(v);
        return new Diameter(fromA[b], path);
    }

    public static long[] Eccentricities(IReadOnlyList<List<(int To, long Weight)>> adjacency)
    {
        var diameter = Find(adjacency);
        var fromA = DistancesFrom(adjacency, diameter.Path[^1]);
        var fromB = DistancesFrom(adjacency, diameter.Path[0]);
        return fromA.Zip(fromB, Math.Max).ToArray();
    }

    public static List<int> Centers(IReadOnlyList<List<int>> adjacency)
    {
        var n = adjacency.Count;
        if (n == 0) throw new ArgumentException("Empty tree.");
        if (n == 1) return [0];
        var degree = new int[n];
        var layer = new List<int>();
        for (var v = 0; v < n; v++)
        {
            degree[v] = adjacency[v].Count;
            if (degree[v] == 1) layer.Add(v);
        }
        var remaining = n;
        while (remaining > 2)
        {
            remaining -= layer.Count;
            var next = new List<int>();
            foreach (var leaf in layer)
                foreach (var v in adjacency[leaf])
                    if (--degree[v] == 1) next.Add(v);
            layer = next;
        }
        layer.Sort();
        return layer;
    }
}
