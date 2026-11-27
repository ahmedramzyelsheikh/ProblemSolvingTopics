namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class CentroidDecomposition
{
    private readonly int[] _parent;
    private readonly int[] _level;
    private readonly List<(int Centroid, int Distance)>[] _ancestors;

    public CentroidDecomposition(IReadOnlyList<List<int>> adjacency)
    {
        var n = adjacency.Count;
        _parent = Enumerable.Repeat(-1, n).ToArray();
        _level = new int[n];
        _ancestors = new List<(int, int)>[n];
        for (var v = 0; v < n; v++) _ancestors[v] = [];
        Root = -1;
        if (n == 0) return;
        var removed = new bool[n];
        var localParent = new int[n];
        var size = new int[n];
        var dist = new int[n];
        var pending = new Stack<(int Start, int Parent, int Level)>();
        pending.Push((0, -1, 0));
        var component = new List<int>();
        while (pending.Count > 0)
        {
            var (start, centroidParent, level) = pending.Pop();
            component.Clear();
            component.Add(start);
            localParent[start] = -1;
            for (var i = 0; i < component.Count; i++)
            {
                var v = component[i];
                size[v] = 1;
                foreach (var c in adjacency[v])
                {
                    if (removed[c] || c == localParent[v]) continue;
                    localParent[c] = v;
                    component.Add(c);
                }
            }
            for (var i = component.Count - 1; i > 0; i--) size[localParent[component[i]]] += size[component[i]];
            var total = component.Count;
            var centroid = start;
            for (var moved = true; moved;)
            {
                moved = false;
                foreach (var c in adjacency[centroid])
                {
                    if (!removed[c] && c != localParent[centroid] && size[c] * 2 > total)
                    {
                        centroid = c;
                        moved = true;
                        break;
                    }
                }
            }
            _parent[centroid] = centroidParent;
            _level[centroid] = level;
            if (centroidParent < 0) Root = centroid;
            var bfs = new Queue<int>();
            bfs.Enqueue(centroid);
            dist[centroid] = 0;
            localParent[centroid] = -1;
            while (bfs.Count > 0)
            {
                var u = bfs.Dequeue();
                _ancestors[u].Add((centroid, dist[u]));
                foreach (var c in adjacency[u])
                {
                    if (removed[c] || c == localParent[u]) continue;
                    localParent[c] = u;
                    dist[c] = dist[u] + 1;
                    bfs.Enqueue(c);
                }
            }
            removed[centroid] = true;
            foreach (var c in adjacency[centroid])
                if (!removed[c]) pending.Push((c, centroid, level + 1));
        }
    }

    public int Root { get; }

    public int Parent(int v) => _parent[v];

    public int Level(int v) => _level[v];

    public IReadOnlyList<(int Centroid, int Distance)> Ancestors(int v) => _ancestors[v];

    public static long CountPathsOfLength(IReadOnlyList<List<int>> adjacency, int length)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(length, 1);
        var n = adjacency.Count;
        var decomposition = new CentroidDecomposition(adjacency);
        var whole = new List<long>[n];
        var inner = new List<long>[n];
        for (var v = 0; v < n; v++)
        {
            whole[v] = [];
            inner[v] = [];
        }
        static void Bump(List<long> counts, int d)
        {
            while (counts.Count <= d) counts.Add(0);
            counts[d]++;
        }
        for (var u = 0; u < n; u++)
        {
            var list = decomposition.Ancestors(u);
            for (var i = 0; i < list.Count; i++)
            {
                Bump(whole[list[i].Centroid], list[i].Distance);
                if (i + 1 < list.Count) Bump(inner[list[i + 1].Centroid], list[i].Distance);
            }
        }
        long Pairs(List<long> counts)
        {
            long total = 0;
            for (var d = Math.Max(0, length - counts.Count + 1); d < counts.Count && d <= length; d++) total += counts[d] * counts[length - d];
            return total;
        }
        long ordered = 0;
        for (var c = 0; c < n; c++) ordered += Pairs(whole[c]) - Pairs(inner[c]);
        return ordered / 2;
    }
}

public sealed class NearestMarked(IReadOnlyList<List<int>> adjacency)
{
    private readonly CentroidDecomposition _decomposition = new(adjacency);
    private readonly int[] _best = Enumerable.Repeat(int.MaxValue, adjacency.Count).ToArray();

    public void Mark(int v)
    {
        foreach (var (c, d) in _decomposition.Ancestors(v)) _best[c] = Math.Min(_best[c], d);
    }

    public int Nearest(int v)
    {
        var answer = long.MaxValue;
        foreach (var (c, d) in _decomposition.Ancestors(v))
            if (_best[c] != int.MaxValue) answer = Math.Min(answer, (long)_best[c] + d);
        return answer == long.MaxValue ? -1 : (int)answer;
    }
}
