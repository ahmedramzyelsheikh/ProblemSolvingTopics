namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class DynamicSegmentTree
{
    private readonly long _low;
    private readonly long _high;
    private readonly List<long> _sum = [0];
    private readonly List<int> _left = [-1];
    private readonly List<int> _right = [-1];
    private readonly List<int> _path = [];

    public DynamicSegmentTree(long low, long high)
    {
        if (low >= high) throw new ArgumentException("Empty coordinate range.");
        _low = low;
        _high = high;
    }

    public int NodeCount => _sum.Count;

    public void Add(long position, long delta)
    {
        if (position < _low || position >= _high) throw new ArgumentOutOfRangeException(nameof(position));
        var node = 0;
        long lo = _low, hi = _high;
        _path.Clear();
        while (true)
        {
            _path.Add(node);
            if (hi - lo == 1) break;
            var mid = lo + (hi - lo) / 2;
            var goLeft = position < mid;
            var child = goLeft ? _left[node] : _right[node];
            if (child < 0)
            {
                _sum.Add(0);
                _left.Add(-1);
                _right.Add(-1);
                child = _sum.Count - 1;
                if (goLeft) _left[node] = child;
                else _right[node] = child;
            }
            node = child;
            if (goLeft) hi = mid;
            else lo = mid;
        }
        foreach (var v in _path) _sum[v] += delta;
    }

    public long Query(long left, long right)
    {
        if (left < _low || right > _high || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
        return Query(0, _low, _high, left, right);
    }

    public long LowerBound(long target)
    {
        if (target <= 0) return _low;
        if (_sum[0] < target) return _high;
        var node = 0;
        long lo = _low, hi = _high;
        while (hi - lo > 1)
        {
            var mid = lo + (hi - lo) / 2;
            var left = _left[node];
            var leftSum = left < 0 ? 0 : _sum[left];
            if (target <= leftSum)
            {
                node = left;
                hi = mid;
            }
            else
            {
                target -= leftSum;
                node = _right[node];
                lo = mid;
            }
        }
        return lo;
    }

    private long Query(int node, long lo, long hi, long left, long right)
    {
        if (node < 0 || right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return _sum[node];
        var mid = lo + (hi - lo) / 2;
        return Query(_left[node], lo, mid, left, right) + Query(_right[node], mid, hi, left, right);
    }
}
