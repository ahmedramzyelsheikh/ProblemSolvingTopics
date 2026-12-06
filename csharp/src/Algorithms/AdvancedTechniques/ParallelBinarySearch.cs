namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class ParallelBinarySearch
{
    /// <summary>
    /// Meteors-style parallel binary search: owner[p] owns position p, updates[t] adds X to [L, R], need[i] is member i's
    /// target. Returns the smallest number of updates after which each member reaches its target, or −1.
    /// </summary>
    public static int[] EarliestCompletion(int m, IReadOnlyList<int> owner, IReadOnlyList<(int L, int R, long X)> updates, IReadOnlyList<long> need)
    {
        var q = need.Count;
        var k = updates.Count;
        var positions = Enumerable.Range(0, q).Select(_ => new List<int>()).ToArray();
        for (var p = 0; p < m; p++) positions[owner[p]].Add(p);
        var low = Enumerable.Repeat(1, q).ToArray();
        var high = Enumerable.Repeat(k + 1, q).ToArray();
        var tree = new long[m + 1];
        void RangeAdd(int l, int r, long x)
        {
            for (var i = l + 1; i <= m; i += i & -i) tree[i] += x;
            for (var i = r + 2; i <= m; i += i & -i) tree[i] -= x;
        }
        long Point(int p)
        {
            long s = 0;
            for (var i = p + 1; i > 0; i -= i & -i) s += tree[i];
            return s;
        }
        while (true)
        {
            var at = Enumerable.Range(0, k + 2).Select(_ => new List<int>()).ToArray();
            var active = false;
            for (var i = 0; i < q; i++)
            {
                if (low[i] >= high[i]) continue;
                at[(low[i] + high[i]) / 2].Add(i);
                active = true;
            }
            if (!active) break;
            Array.Clear(tree);
            for (var t = 1; t <= k; t++)
            {
                RangeAdd(updates[t - 1].L, updates[t - 1].R, updates[t - 1].X);
                foreach (var i in at[t])
                {
                    long total = 0;
                    foreach (var p in positions[i])
                    {
                        total += Point(p);
                        if (total >= need[i]) break;
                    }
                    if (total >= need[i]) high[i] = t;
                    else low[i] = t + 1;
                }
            }
        }
        return low.Select(v => v == k + 1 ? -1 : v).ToArray();
    }
}
