namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class SegmentTreeBeats
{
    private const long None = long.MaxValue;
    private readonly int _n;
    private readonly long[] _sum, _max1, _max2, _maxCount, _min1, _min2, _minCount, _lazy, _length;

    public SegmentTreeBeats(IReadOnlyList<long> values)
    {
        _n = values.Count;
        if (_n == 0) throw new ArgumentException("Empty array.");
        var nodes = 4 * _n;
        _sum = new long[nodes];
        _max1 = new long[nodes];
        _max2 = new long[nodes];
        _maxCount = new long[nodes];
        _min1 = new long[nodes];
        _min2 = new long[nodes];
        _minCount = new long[nodes];
        _lazy = new long[nodes];
        _length = new long[nodes];
        Build(1, 0, _n, values);
    }

    public void Chmin(int left, int right, long x)
    {
        Check(left, right);
        Chmin(1, 0, _n, left, right, x);
    }

    public void Chmax(int left, int right, long x)
    {
        Check(left, right);
        Chmax(1, 0, _n, left, right, x);
    }

    public void Add(int left, int right, long x)
    {
        Check(left, right);
        Add(1, 0, _n, left, right, x);
    }

    public long Sum(int left, int right)
    {
        Check(left, right);
        return Sum(1, 0, _n, left, right);
    }

    public long Max(int left, int right)
    {
        Check(left, right);
        if (left == right) throw new ArgumentOutOfRangeException(nameof(right), "Empty range.");
        return Max(1, 0, _n, left, right);
    }

    public long Min(int left, int right)
    {
        Check(left, right);
        if (left == right) throw new ArgumentOutOfRangeException(nameof(right), "Empty range.");
        return Min(1, 0, _n, left, right);
    }

    private void Check(int left, int right)
    {
        if (left < 0 || right > _n || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }

    private void Pull(int v)
    {
        int a = 2 * v, b = 2 * v + 1;
        _sum[v] = _sum[a] + _sum[b];
        if (_max1[a] == _max1[b])
        {
            _max1[v] = _max1[a];
            _max2[v] = Math.Max(_max2[a], _max2[b]);
            _maxCount[v] = _maxCount[a] + _maxCount[b];
        }
        else if (_max1[a] > _max1[b])
        {
            _max1[v] = _max1[a];
            _max2[v] = Math.Max(_max2[a], _max1[b]);
            _maxCount[v] = _maxCount[a];
        }
        else
        {
            _max1[v] = _max1[b];
            _max2[v] = Math.Max(_max1[a], _max2[b]);
            _maxCount[v] = _maxCount[b];
        }
        if (_min1[a] == _min1[b])
        {
            _min1[v] = _min1[a];
            _min2[v] = Math.Min(_min2[a], _min2[b]);
            _minCount[v] = _minCount[a] + _minCount[b];
        }
        else if (_min1[a] < _min1[b])
        {
            _min1[v] = _min1[a];
            _min2[v] = Math.Min(_min2[a], _min1[b]);
            _minCount[v] = _minCount[a];
        }
        else
        {
            _min1[v] = _min1[b];
            _min2[v] = Math.Min(_min1[a], _min2[b]);
            _minCount[v] = _minCount[b];
        }
    }

    private void Build(int v, int lo, int hi, IReadOnlyList<long> values)
    {
        _length[v] = hi - lo;
        if (hi - lo == 1)
        {
            _sum[v] = _max1[v] = _min1[v] = values[lo];
            _max2[v] = -None;
            _min2[v] = None;
            _maxCount[v] = _minCount[v] = 1;
            return;
        }
        var mid = (lo + hi) / 2;
        Build(2 * v, lo, mid, values);
        Build(2 * v + 1, mid, hi, values);
        Pull(v);
    }

    private void ApplyChmin(int v, long x)
    {
        if (_max1[v] <= x) return;
        _sum[v] += (x - _max1[v]) * _maxCount[v];
        if (_max1[v] == _min1[v]) _max1[v] = _min1[v] = x;
        else if (_max1[v] == _min2[v]) _max1[v] = _min2[v] = x;
        else _max1[v] = x;
    }

    private void ApplyChmax(int v, long x)
    {
        if (_min1[v] >= x) return;
        _sum[v] += (x - _min1[v]) * _minCount[v];
        if (_min1[v] == _max1[v]) _min1[v] = _max1[v] = x;
        else if (_min1[v] == _max2[v]) _min1[v] = _max2[v] = x;
        else _min1[v] = x;
    }

    private void ApplyAdd(int v, long x)
    {
        _sum[v] += x * _length[v];
        _max1[v] += x;
        if (_max2[v] != -None) _max2[v] += x;
        _min1[v] += x;
        if (_min2[v] != None) _min2[v] += x;
        _lazy[v] += x;
    }

    private void Push(int v)
    {
        if (_lazy[v] != 0)
        {
            ApplyAdd(2 * v, _lazy[v]);
            ApplyAdd(2 * v + 1, _lazy[v]);
            _lazy[v] = 0;
        }
        ApplyChmin(2 * v, _max1[v]);
        ApplyChmin(2 * v + 1, _max1[v]);
        ApplyChmax(2 * v, _min1[v]);
        ApplyChmax(2 * v + 1, _min1[v]);
    }

    private void Chmin(int v, int lo, int hi, int left, int right, long x)
    {
        if (right <= lo || hi <= left || _max1[v] <= x) return;
        if (left <= lo && hi <= right && _max2[v] < x)
        {
            ApplyChmin(v, x);
            return;
        }
        Push(v);
        var mid = (lo + hi) / 2;
        Chmin(2 * v, lo, mid, left, right, x);
        Chmin(2 * v + 1, mid, hi, left, right, x);
        Pull(v);
    }

    private void Chmax(int v, int lo, int hi, int left, int right, long x)
    {
        if (right <= lo || hi <= left || _min1[v] >= x) return;
        if (left <= lo && hi <= right && _min2[v] > x)
        {
            ApplyChmax(v, x);
            return;
        }
        Push(v);
        var mid = (lo + hi) / 2;
        Chmax(2 * v, lo, mid, left, right, x);
        Chmax(2 * v + 1, mid, hi, left, right, x);
        Pull(v);
    }

    private void Add(int v, int lo, int hi, int left, int right, long x)
    {
        if (right <= lo || hi <= left) return;
        if (left <= lo && hi <= right)
        {
            ApplyAdd(v, x);
            return;
        }
        Push(v);
        var mid = (lo + hi) / 2;
        Add(2 * v, lo, mid, left, right, x);
        Add(2 * v + 1, mid, hi, left, right, x);
        Pull(v);
    }

    private long Sum(int v, int lo, int hi, int left, int right)
    {
        if (right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return _sum[v];
        Push(v);
        var mid = (lo + hi) / 2;
        return Sum(2 * v, lo, mid, left, right) + Sum(2 * v + 1, mid, hi, left, right);
    }

    private long Max(int v, int lo, int hi, int left, int right)
    {
        if (right <= lo || hi <= left) return -None;
        if (left <= lo && hi <= right) return _max1[v];
        Push(v);
        var mid = (lo + hi) / 2;
        return Math.Max(Max(2 * v, lo, mid, left, right), Max(2 * v + 1, mid, hi, left, right));
    }

    private long Min(int v, int lo, int hi, int left, int right)
    {
        if (right <= lo || hi <= left) return None;
        if (left <= lo && hi <= right) return _min1[v];
        Push(v);
        var mid = (lo + hi) / 2;
        return Math.Min(Min(2 * v, lo, mid, left, right), Min(2 * v + 1, mid, hi, left, right));
    }
}
