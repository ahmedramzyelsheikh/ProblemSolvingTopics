namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class OfflineQueries
{
    /// <summary>
    /// Distinct values in a[l..r] (inclusive) for every query, offline in O((n + q) log n): sweep the right end; a Fenwick
    /// tree marks only the last occurrence of every value seen so far.
    /// </summary>
    public static int[] DistinctInRanges(IReadOnlyList<int> a, IReadOnlyList<(int L, int R)> queries)
    {
        var tree = new int[a.Count + 1];
        void Add(int i, int delta)
        {
            for (i++; i < tree.Length; i += i & -i) tree[i] += delta;
        }
        int Prefix(int i)
        {
            var s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        }
        var last = new Dictionary<int, int>();
        var answer = new int[queries.Count];
        var right = -1;
        foreach (var id in Enumerable.Range(0, queries.Count).OrderBy(q => queries[q].R))
        {
            var (l, r) = queries[id];
            while (right < r)
            {
                right++;
                if (last.TryGetValue(a[right], out var previous)) Add(previous, -1);
                Add(right, 1);
                last[a[right]] = right;
            }
            answer[id] = Prefix(r + 1) - Prefix(l);
        }
        return answer;
    }

    /// <summary>For every query (u, v, limit): are u and v connected by edges of weight ≤ limit? Offline with a DSU.</summary>
    public static bool[] ThresholdConnectivity(int n, IEnumerable<(int U, int V, long W)> edges, IReadOnlyList<(int U, int V, long Limit)> queries)
    {
        var sorted = edges.OrderBy(e => e.W).ToList();
        var parent = Enumerable.Range(0, n).ToArray();
        int Find(int v)
        {
            while (parent[v] != v) v = parent[v] = parent[parent[v]];
            return v;
        }
        var answer = new bool[queries.Count];
        var next = 0;
        foreach (var id in Enumerable.Range(0, queries.Count).OrderBy(q => queries[q].Limit))
        {
            var (u, v, limit) = queries[id];
            for (; next < sorted.Count && sorted[next].W <= limit; next++) parent[Find(sorted[next].U)] = Find(sorted[next].V);
            answer[id] = Find(u) == Find(v);
        }
        return answer;
    }
}
