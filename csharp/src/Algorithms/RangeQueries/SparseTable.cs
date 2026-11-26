using System.Numerics;

namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class SparseTable<T>
{
    private readonly Func<T, T, T> _op;
    private readonly List<T[]> _table = [];

    public SparseTable(IReadOnlyList<T> values, Func<T, T, T> op)
    {
        _op = op;
        var n = values.Count;
        _table.Add([.. values]);
        for (var length = 2; length <= n; length <<= 1)
        {
            var previous = _table[^1];
            var level = new T[n - length + 1];
            for (var i = 0; i + length <= n; i++) level[i] = op(previous[i], previous[i + length / 2]);
            _table.Add(level);
        }
    }

    public T Query(int left, int right)
    {
        if (left < 0 || right > _table[0].Length || left >= right) throw new ArgumentOutOfRangeException(nameof(right), "Empty or invalid range.");
        var k = BitOperations.Log2((uint)(right - left));
        return _op(_table[k][left], _table[k][right - (1 << k)]);
    }
}

public sealed class DisjointSparseTable<T>
{
    private readonly Func<T, T, T> _op;
    private readonly int _size;
    private readonly T[] _data;
    private readonly T[][] _table;

    public DisjointSparseTable(IReadOnlyList<T> values, Func<T, T, T> op)
    {
        _op = op;
        _size = values.Count;
        var padded = 1;
        while (padded < _size) padded <<= 1;
        var levels = BitOperations.Log2((uint)padded);
        _data = new T[padded];
        for (var i = 0; i < padded; i++) _data[i] = i < _size ? values[i] : values[^1];
        _table = new T[levels][];
        for (var level = 0; level < levels; level++)
        {
            _table[level] = new T[padded];
            var half = 1 << level;
            for (var mid = half; mid < padded; mid += 2 * half)
            {
                _table[level][mid - 1] = _data[mid - 1];
                for (var i = mid - 2; i >= mid - half; i--) _table[level][i] = op(_data[i], _table[level][i + 1]);
                _table[level][mid] = _data[mid];
                for (var i = mid + 1; i < mid + half; i++) _table[level][i] = op(_table[level][i - 1], _data[i]);
            }
        }
    }

    public T Query(int left, int right)
    {
        if (left < 0 || right > _size || left >= right) throw new ArgumentOutOfRangeException(nameof(right), "Empty or invalid range.");
        var r = right - 1;
        if (left == r) return _data[left];
        var level = BitOperations.Log2((uint)(left ^ r));
        return _op(_table[level][left], _table[level][r]);
    }
}
