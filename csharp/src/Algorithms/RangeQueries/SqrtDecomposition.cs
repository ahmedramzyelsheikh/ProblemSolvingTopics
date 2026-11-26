namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class SqrtDecomposition
{
    private readonly long[] _values;
    private readonly long[] _sum;
    private readonly long[] _min;
    private readonly long[] _lazy;

    public SqrtDecomposition(IReadOnlyList<long> values, int blockSize = 0)
    {
        _values = [.. values];
        BlockSize = blockSize > 0 ? blockSize : Math.Max(1, (int)Math.Sqrt(values.Count));
        var blocks = (values.Count + BlockSize - 1) / BlockSize;
        _sum = new long[blocks];
        _min = new long[blocks];
        _lazy = new long[blocks];
        for (var b = 0; b < blocks; b++) Rebuild(b);
    }

    public int BlockSize { get; }

    public void RangeAdd(int left, int right, long delta)
    {
        Check(left, right);
        if (left == right) return;
        var first = left / BlockSize;
        var last = (right - 1) / BlockSize;
        if (first == last)
        {
            for (var i = left; i < right; i++) _values[i] += delta;
            Rebuild(first);
            return;
        }
        for (var i = left; i < (first + 1) * BlockSize; i++) _values[i] += delta;
        Rebuild(first);
        for (var b = first + 1; b < last; b++) _lazy[b] += delta;
        for (var i = last * BlockSize; i < right; i++) _values[i] += delta;
        Rebuild(last);
    }

    public long RangeSum(int left, int right)
    {
        Check(left, right);
        long total = 0;
        var l = left;
        while (l < right && l % BlockSize != 0) total += Value(l++);
        while (l + BlockSize <= right)
        {
            var b = l / BlockSize;
            total += _sum[b] + _lazy[b] * BlockSize;
            l += BlockSize;
        }
        while (l < right) total += Value(l++);
        return total;
    }

    public long RangeMin(int left, int right)
    {
        Check(left, right);
        if (left == right) throw new ArgumentOutOfRangeException(nameof(right), "Empty range.");
        var best = long.MaxValue;
        var l = left;
        while (l < right && l % BlockSize != 0) best = Math.Min(best, Value(l++));
        while (l + BlockSize <= right)
        {
            var b = l / BlockSize;
            best = Math.Min(best, _min[b] + _lazy[b]);
            l += BlockSize;
        }
        while (l < right) best = Math.Min(best, Value(l++));
        return best;
    }

    private long Value(int i) => _values[i] + _lazy[i / BlockSize];

    private void Rebuild(int b)
    {
        var begin = b * BlockSize;
        var end = Math.Min(_values.Length, begin + BlockSize);
        _sum[b] = 0;
        _min[b] = long.MaxValue;
        for (var i = begin; i < end; i++)
        {
            _sum[b] += _values[i];
            _min[b] = Math.Min(_min[b], _values[i]);
        }
    }

    private void Check(int left, int right)
    {
        if (left < 0 || right > _values.Length || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }
}
