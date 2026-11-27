namespace ProblemSolving.Algorithms.RangeQueries;

public readonly record struct MoOperation(bool Update, int First, int Second);

public static class MoAlgorithm
{
    public static int[] Order(IReadOnlyList<(int Left, int Right)> queries, int block)
    {
        var order = Enumerable.Range(0, queries.Count).ToArray();
        Array.Sort(order, (a, b) =>
        {
            int ba = queries[a].Left / block, bb = queries[b].Left / block;
            if (ba != bb) return ba.CompareTo(bb);
            return (ba & 1) == 1 ? queries[b].Right.CompareTo(queries[a].Right) : queries[a].Right.CompareTo(queries[b].Right);
        });
        return order;
    }

    public static int[] DistinctInRanges(IReadOnlyList<int> values, IReadOnlyList<(int Left, int Right)> queries)
    {
        var n = values.Count;
        foreach (var (l, r) in queries)
            if (l < 0 || r > n || l > r) throw new ArgumentOutOfRangeException(nameof(queries), "Invalid range.");
        var sorted = values.Distinct().Order().ToArray();
        var ids = values.Select(v => Array.BinarySearch(sorted, v)).ToArray();
        var block = Math.Max(1, (int)(n / Math.Max(1.0, Math.Sqrt(queries.Count))));
        var count = new int[sorted.Length];
        var answer = new int[queries.Count];
        int distinct = 0, curL = 0, curR = 0;
        void Add(int i)
        {
            if (count[ids[i]]++ == 0) distinct++;
        }
        void Remove(int i)
        {
            if (--count[ids[i]] == 0) distinct--;
        }
        foreach (var q in Order(queries, block))
        {
            var (l, r) = queries[q];
            while (curR < r) Add(curR++);
            while (curL > l) Add(--curL);
            while (curR > r) Remove(--curR);
            while (curL < l) Remove(curL++);
            answer[q] = distinct;
        }
        return answer;
    }

    public static List<int> DistinctWithUpdates(IReadOnlyList<int> initial, IReadOnlyList<MoOperation> operations)
    {
        var n = initial.Count;
        var all = new List<int>(initial);
        foreach (var op in operations)
        {
            if (op.Update)
            {
                if (op.First < 0 || op.First >= n) throw new ArgumentOutOfRangeException(nameof(operations), "Update position out of range.");
                all.Add(op.Second);
            }
            else if (op.First < 0 || op.Second > n || op.First > op.Second)
            {
                throw new ArgumentOutOfRangeException(nameof(operations), "Invalid range.");
            }
        }
        var sorted = all.Distinct().Order().ToArray();
        int Id(int v) => Array.BinarySearch(sorted, v);
        var values = initial.Select(Id).ToArray();
        var current = (int[])values.Clone();
        var updates = new List<(int Position, int Before, int After)>();
        var queries = new List<(int L, int R, int Time, int Index)>();
        foreach (var op in operations)
        {
            if (op.Update)
            {
                var after = Id(op.Second);
                updates.Add((op.First, current[op.First], after));
                current[op.First] = after;
            }
            else
            {
                queries.Add((op.First, op.Second, updates.Count, queries.Count));
            }
        }
        var block = Math.Max(1, (int)Math.Cbrt((double)n * n));
        queries.Sort((a, b) =>
        {
            if (a.L / block != b.L / block) return (a.L / block).CompareTo(b.L / block);
            if (a.R / block != b.R / block) return (a.R / block).CompareTo(b.R / block);
            return a.Time.CompareTo(b.Time);
        });
        var count = new int[sorted.Length];
        var answer = new int[queries.Count];
        int distinct = 0, curL = 0, curR = 0, time = 0;
        void AddValue(int v)
        {
            if (count[v]++ == 0) distinct++;
        }
        void RemoveValue(int v)
        {
            if (--count[v] == 0) distinct--;
        }
        void Apply(int position, int value)
        {
            if (curL <= position && position < curR)
            {
                RemoveValue(values[position]);
                AddValue(value);
            }
            values[position] = value;
        }
        foreach (var q in queries)
        {
            while (time < q.Time)
            {
                Apply(updates[time].Position, updates[time].After);
                time++;
            }
            while (time > q.Time)
            {
                time--;
                Apply(updates[time].Position, updates[time].Before);
            }
            while (curR < q.R) AddValue(values[curR++]);
            while (curL > q.L) AddValue(values[--curL]);
            while (curR > q.R) RemoveValue(values[--curR]);
            while (curL < q.L) RemoveValue(values[curL++]);
            answer[q.Index] = distinct;
        }
        return [.. answer];
    }
}
