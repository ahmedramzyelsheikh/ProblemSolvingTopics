using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed record EntryExitOrder(int[] Flat, int[] In, int[] Out);

public static class MoOnTrees
{
    public static EntryExitOrder EntryExit(IReadOnlyList<List<int>> adjacency, int root)
    {
        var n = adjacency.Count;
        var flat = new List<int>(2 * n);
        var tin = new int[n];
        var tout = new int[n];
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var nextChild = new int[n];
        var path = new List<int> { root };
        flat.Add(root);
        while (path.Count > 0)
        {
            var u = path[^1];
            var neighbours = adjacency[u];
            while (nextChild[u] < neighbours.Count && neighbours[nextChild[u]] == parent[u]) nextChild[u]++;
            if (nextChild[u] == neighbours.Count)
            {
                tout[u] = flat.Count;
                flat.Add(u);
                path.RemoveAt(path.Count - 1);
                continue;
            }
            var v = neighbours[nextChild[u]++];
            parent[v] = u;
            tin[v] = flat.Count;
            flat.Add(v);
            path.Add(v);
        }
        return new EntryExitOrder([.. flat], tin, tout);
    }

    public static int[] PathDistinct(IReadOnlyList<List<int>> adjacency, IReadOnlyList<int> colours, IReadOnlyList<(int U, int V)> queries)
    {
        var n = adjacency.Count;
        var sorted = colours.Distinct().Order().ToArray();
        var ids = colours.Select(c => Array.BinarySearch(sorted, c)).ToArray();
        var order = EntryExit(adjacency, 0);
        var lifting = new BinaryLifting(adjacency, 0);
        var ranges = new (int Left, int Right)[queries.Count];
        var extra = new int[queries.Count];
        for (var q = 0; q < queries.Count; q++)
        {
            var (u, v) = queries[q];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new ArgumentOutOfRangeException(nameof(queries));
            if (order.In[u] > order.In[v]) (u, v) = (v, u);
            var w = lifting.Lca(u, v);
            if (w == u)
            {
                ranges[q] = (order.In[u], order.In[v] + 1);
                extra[q] = -1;
            }
            else
            {
                ranges[q] = (order.Out[u], order.In[v] + 1);
                extra[q] = w;
            }
        }
        var block = Math.Max(1, (int)(2 * n / Math.Max(1.0, Math.Sqrt(queries.Count))));
        var count = new int[sorted.Length];
        var inside = new bool[n];
        var distinct = 0;
        void Toggle(int position)
        {
            var v = order.Flat[position];
            var c = ids[v];
            inside[v] = !inside[v];
            if (inside[v])
            {
                if (count[c]++ == 0) distinct++;
            }
            else if (--count[c] == 0)
            {
                distinct--;
            }
        }
        var answer = new int[queries.Count];
        int curL = 0, curR = 0;
        foreach (var q in MoAlgorithm.Order(ranges, block))
        {
            var (l, r) = ranges[q];
            while (curR < r) Toggle(curR++);
            while (curL > l) Toggle(--curL);
            while (curR > r) Toggle(--curR);
            while (curL < l) Toggle(curL++);
            var w = extra[q];
            answer[q] = distinct + (w >= 0 && count[ids[w]] == 0 ? 1 : 0);
        }
        return answer;
    }
}
