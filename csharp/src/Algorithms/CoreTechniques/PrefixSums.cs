namespace ProblemSolving.Algorithms.CoreTechniques;

public sealed class PrefixSum
{
    private readonly long[] _prefix;

    public PrefixSum(IReadOnlyList<long> a)
    {
        _prefix = new long[a.Count + 1];
        for (var i = 0; i < a.Count; i++) _prefix[i + 1] = _prefix[i] + a[i];
    }

    public int Count => _prefix.Length - 1;

    public long Sum(int left, int right)
    {
        if (left < 0 || left > right || right >= Count) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
        return _prefix[right + 1] - _prefix[left];
    }
}

public sealed class PrefixSum2D
{
    private readonly long[,] _prefix;
    private readonly int _rows;
    private readonly int _cols;

    public PrefixSum2D(long[,] grid)
    {
        _rows = grid.GetLength(0);
        _cols = grid.GetLength(1);
        _prefix = new long[_rows + 1, _cols + 1];
        for (var r = 0; r < _rows; r++)
            for (var c = 0; c < _cols; c++)
                _prefix[r + 1, c + 1] = grid[r, c] + _prefix[r, c + 1] + _prefix[r + 1, c] - _prefix[r, c];
    }

    public long Sum(int r1, int c1, int r2, int c2)
    {
        if (r1 < 0 || c1 < 0 || r1 > r2 || c1 > c2 || r2 >= _rows || c2 >= _cols)
            throw new ArgumentOutOfRangeException(nameof(r2), "Invalid rectangle.");
        return _prefix[r2 + 1, c2 + 1] - _prefix[r1, c2 + 1] - _prefix[r2 + 1, c1] + _prefix[r1, c1];
    }
}

public readonly record struct RangeAdd(int Left, int Right, long Delta);

public readonly record struct RectAdd(int R1, int C1, int R2, int C2, long Delta);

public static class DifferenceArrays
{
    public static long[] ApplyRangeAdds(int n, IEnumerable<RangeAdd> updates)
    {
        var difference = new long[n + 1];
        foreach (var u in updates)
        {
            if (u.Left < 0 || u.Left > u.Right || u.Right >= n) throw new ArgumentOutOfRangeException(nameof(updates), "Invalid range.");
            difference[u.Left] += u.Delta;
            difference[u.Right + 1] -= u.Delta;
        }
        var result = new long[n];
        long running = 0;
        for (var i = 0; i < n; i++)
        {
            running += difference[i];
            result[i] = running;
        }
        return result;
    }

    public static long[,] ApplyRectAdds(int rows, int cols, IEnumerable<RectAdd> updates)
    {
        var difference = new long[rows + 1, cols + 1];
        foreach (var u in updates)
        {
            if (u.R1 < 0 || u.C1 < 0 || u.R1 > u.R2 || u.C1 > u.C2 || u.R2 >= rows || u.C2 >= cols)
                throw new ArgumentOutOfRangeException(nameof(updates), "Invalid rectangle.");
            difference[u.R1, u.C1] += u.Delta;
            difference[u.R1, u.C2 + 1] -= u.Delta;
            difference[u.R2 + 1, u.C1] -= u.Delta;
            difference[u.R2 + 1, u.C2 + 1] += u.Delta;
        }
        var result = new long[rows, cols];
        for (var r = 0; r < rows; r++)
        {
            for (var c = 0; c < cols; c++)
            {
                var value = difference[r, c];
                if (r > 0) value += result[r - 1, c];
                if (c > 0) value += result[r, c - 1];
                if (r > 0 && c > 0) value -= result[r - 1, c - 1];
                result[r, c] = value;
            }
        }
        return result;
    }

    public static long CountSubarraysWithSumAnySign(IEnumerable<long> a, long target)
    {
        var seen = new Dictionary<long, long> { [0] = 1 };
        long prefix = 0, count = 0;
        foreach (var x in a)
        {
            prefix += x;
            count += seen.GetValueOrDefault(prefix - target);
            seen[prefix] = seen.GetValueOrDefault(prefix) + 1;
        }
        return count;
    }
}
