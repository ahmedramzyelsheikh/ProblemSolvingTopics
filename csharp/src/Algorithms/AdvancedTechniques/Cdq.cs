namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class Cdq
{
    private sealed class Group(long a, long b, long c)
    {
        public long A { get; } = a;
        public long B { get; } = b;
        public long C { get; } = c;
        public long Weight { get; set; }
        public long Below { get; set; }
    }

    /// <summary>
    /// 3D dominance counting by CDQ divide and conquer, O(n log² n): result[i] = number of j ≠ i with
    /// a_j ≤ a_i, b_j ≤ b_i and c_j ≤ c_i.
    /// </summary>
    public static long[] CountDominated(IReadOnlyList<(long A, long B, long C)> points)
    {
        var n = points.Count;
        var result = new long[n];
        if (n == 0) return result;
        var order = Enumerable.Range(0, n).OrderBy(i => points[i].A).ThenBy(i => points[i].B).ThenBy(i => points[i].C).ToArray();
        var groups = new List<Group>();
        var groupOf = new int[n];
        foreach (var id in order)
        {
            var p = points[id];
            if (groups.Count == 0 || groups[^1].A != p.A || groups[^1].B != p.B || groups[^1].C != p.C) groups.Add(new Group(p.A, p.B, p.C));
            groups[^1].Weight++;
            groupOf[id] = groups.Count - 1;
        }
        var cs = groups.Select(g => g.C).Distinct().Order().ToArray();
        var tree = new long[cs.Length + 1];
        int Rank(long c) => Array.BinarySearch(cs, c) + 1;
        void Add(int i, long delta)
        {
            for (; i < tree.Length; i += i & -i) tree[i] += delta;
        }
        long Prefix(int i)
        {
            long s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        }
        var index = Enumerable.Range(0, groups.Count).ToArray();
        var buffer = new int[groups.Count];
        void Solve(int low, int high)
        {
            if (high - low <= 1) return;
            var mid = (low + high) / 2;
            Solve(low, mid);
            Solve(mid, high);
            var left = low;
            for (var right = mid; right < high; right++)
            {
                var g = groups[index[right]];
                for (; left < mid && groups[index[left]].B <= g.B; left++) Add(Rank(groups[index[left]].C), groups[index[left]].Weight);
                g.Below += Prefix(Rank(g.C));
            }
            for (var i = low; i < left; i++) Add(Rank(groups[index[i]].C), -groups[index[i]].Weight);
            int x = low, y = mid, k = 0;
            while (x < mid || y < high)
            {
                buffer[k++] = y >= high || (x < mid && groups[index[x]].B <= groups[index[y]].B) ? index[x++] : index[y++];
            }
            Array.Copy(buffer, 0, index, low, high - low);
        }
        Solve(0, groups.Count);
        for (var i = 0; i < n; i++) result[i] = groups[groupOf[i]].Below + groups[groupOf[i]].Weight - 1;
        return result;
    }
}
