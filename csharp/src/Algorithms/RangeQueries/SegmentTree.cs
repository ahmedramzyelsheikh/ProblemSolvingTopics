namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class SegmentTree<T>
{
    private readonly int _n;
    private readonly int _size;
    private readonly T _identity;
    private readonly Func<T, T, T> _op;
    private readonly T[] _tree;

    public SegmentTree(IReadOnlyList<T> values, T identity, Func<T, T, T> op)
    {
        _n = values.Count;
        _identity = identity;
        _op = op;
        _size = 1;
        while (_size < _n) _size <<= 1;
        _tree = Enumerable.Repeat(identity, 2 * _size).ToArray();
        for (var i = 0; i < _n; i++) _tree[_size + i] = values[i];
        for (var i = _size - 1; i >= 1; i--) _tree[i] = op(_tree[2 * i], _tree[2 * i + 1]);
    }

    public void Set(int index, T value)
    {
        Check(index);
        var i = _size + index;
        _tree[i] = value;
        for (i /= 2; i >= 1; i /= 2) _tree[i] = _op(_tree[2 * i], _tree[2 * i + 1]);
    }

    public T Get(int index)
    {
        Check(index);
        return _tree[_size + index];
    }

    public T Query(int left, int right)
    {
        if (left < 0 || right > _n || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
        T resultLeft = _identity, resultRight = _identity;
        for (int l = _size + left, r = _size + right; l < r; l /= 2, r /= 2)
        {
            if ((l & 1) == 1) resultLeft = _op(resultLeft, _tree[l++]);
            if ((r & 1) == 1) resultRight = _op(_tree[--r], resultRight);
        }
        return _op(resultLeft, resultRight);
    }

    public int MaxRight(int left, Func<T, bool> good)
    {
        if (left < 0 || left > _n) throw new ArgumentOutOfRangeException(nameof(left));
        if (left == _n) return left;
        var l = _size + left;
        var accumulated = _identity;
        do
        {
            while (l % 2 == 0) l /= 2;
            if (!good(_op(accumulated, _tree[l])))
            {
                while (l < _size)
                {
                    l *= 2;
                    if (!good(_op(accumulated, _tree[l]))) continue;
                    accumulated = _op(accumulated, _tree[l]);
                    l++;
                }
                return l - _size;
            }
            accumulated = _op(accumulated, _tree[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    private void Check(int index)
    {
        if (index < 0 || index >= _n) throw new ArgumentOutOfRangeException(nameof(index));
    }
}
