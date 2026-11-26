namespace ProblemSolving.Algorithms.RangeQueries;

public readonly record struct RangeSummary(long Sum, long Min, long Max);

public sealed class LazySegmentTree
{
    private readonly int _n;
    private readonly RangeSummary[] _node;
    private readonly long[] _length;
    private readonly long[] _add;
    private readonly long?[] _assign;

    public LazySegmentTree(IReadOnlyList<long> values)
    {
        _n = values.Count;
        var nodes = 4 * Math.Max(_n, 1);
        _node = new RangeSummary[nodes];
        _length = new long[nodes];
        _add = new long[nodes];
        _assign = new long?[nodes];
        if (_n > 0) Build(1, 0, _n, values);
    }

    public void RangeAdd(int left, int right, long delta)
    {
        Check(left, right);
        if (left < right) Update(1, 0, _n, left, right, null, delta);
    }

    public void RangeAssign(int left, int right, long value)
    {
        Check(left, right);
        if (left < right) Update(1, 0, _n, left, right, value, 0);
    }

    public RangeSummary Query(int left, int right)
    {
        Check(left, right);
        if (left == right) throw new ArgumentOutOfRangeException(nameof(right), "Empty range.");
        return Query(1, 0, _n, left, right);
    }

    public long Sum(int left, int right) => Query(left, right).Sum;
    public long Min(int left, int right) => Query(left, right).Min;
    public long Max(int left, int right) => Query(left, right).Max;

    private static RangeSummary Combine(RangeSummary a, RangeSummary b) => new(a.Sum + b.Sum, Math.Min(a.Min, b.Min), Math.Max(a.Max, b.Max));

    private void Check(int left, int right)
    {
        if (left < 0 || right > _n || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }

    private void Build(int v, int lo, int hi, IReadOnlyList<long> values)
    {
        _length[v] = hi - lo;
        if (hi - lo == 1)
        {
            _node[v] = new RangeSummary(values[lo], values[lo], values[lo]);
            return;
        }
        var mid = (lo + hi) / 2;
        Build(2 * v, lo, mid, values);
        Build(2 * v + 1, mid, hi, values);
        _node[v] = Combine(_node[2 * v], _node[2 * v + 1]);
    }

    private void Apply(int v, long? assign, long add)
    {
        if (assign is { } value)
        {
            _node[v] = new RangeSummary(value * _length[v], value, value);
            _assign[v] = value;
            _add[v] = 0;
        }
        if (add == 0) return;
        _node[v] = new RangeSummary(_node[v].Sum + add * _length[v], _node[v].Min + add, _node[v].Max + add);
        _add[v] += add;
    }

    private void Push(int v)
    {
        if (_assign[v] is null && _add[v] == 0) return;
        Apply(2 * v, _assign[v], _add[v]);
        Apply(2 * v + 1, _assign[v], _add[v]);
        _assign[v] = null;
        _add[v] = 0;
    }

    private void Update(int v, int lo, int hi, int left, int right, long? assign, long add)
    {
        if (right <= lo || hi <= left) return;
        if (left <= lo && hi <= right)
        {
            Apply(v, assign, add);
            return;
        }
        Push(v);
        var mid = (lo + hi) / 2;
        Update(2 * v, lo, mid, left, right, assign, add);
        Update(2 * v + 1, mid, hi, left, right, assign, add);
        _node[v] = Combine(_node[2 * v], _node[2 * v + 1]);
    }

    private RangeSummary Query(int v, int lo, int hi, int left, int right)
    {
        if (left <= lo && hi <= right) return _node[v];
        Push(v);
        var mid = (lo + hi) / 2;
        if (right <= mid) return Query(2 * v, lo, mid, left, right);
        if (left >= mid) return Query(2 * v + 1, mid, hi, left, right);
        return Combine(Query(2 * v, lo, mid, left, right), Query(2 * v + 1, mid, hi, left, right));
    }
}
