namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class PersistentSegmentTree
{
    private readonly List<long> _sum = [0];
    private readonly List<int> _left = [0];
    private readonly List<int> _right = [0];

    public PersistentSegmentTree(int n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        Size = n;
    }

    public int Size { get; }
    public int NodeCount => _sum.Count;
    public int EmptyVersion => 0;

    public int Build(IReadOnlyList<long> values)
    {
        if (values.Count != Size) throw new ArgumentException("Size mismatch.");
        return Build(0, Size, values);
    }

    public int Add(int root, int index, long delta)
    {
        Check(index);
        return Update(root, 0, Size, index, delta, false);
    }

    public int Set(int root, int index, long value)
    {
        Check(index);
        return Update(root, 0, Size, index, value, true);
    }

    public long Query(int root, int left, int right)
    {
        if (left < 0 || right > Size || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
        return Query(root, 0, Size, left, right);
    }

    public int KthDifference(int older, int newer, long k)
    {
        int lo = 0, hi = Size;
        while (hi - lo > 1)
        {
            var mid = (lo + hi) / 2;
            var leftCount = _sum[_left[newer]] - _sum[_left[older]];
            if (k < leftCount)
            {
                older = _left[older];
                newer = _left[newer];
                hi = mid;
            }
            else
            {
                k -= leftCount;
                older = _right[older];
                newer = _right[newer];
                lo = mid;
            }
        }
        return lo;
    }

    private void Check(int index)
    {
        if (index < 0 || index >= Size) throw new ArgumentOutOfRangeException(nameof(index));
    }

    private int Create(long sum, int left, int right)
    {
        _sum.Add(sum);
        _left.Add(left);
        _right.Add(right);
        return _sum.Count - 1;
    }

    private int Build(int lo, int hi, IReadOnlyList<long> values)
    {
        if (hi - lo == 1) return Create(values[lo], 0, 0);
        var mid = (lo + hi) / 2;
        var left = Build(lo, mid, values);
        var right = Build(mid, hi, values);
        return Create(_sum[left] + _sum[right], left, right);
    }

    private int Update(int node, int lo, int hi, int index, long value, bool assign)
    {
        if (hi - lo == 1) return Create(assign ? value : _sum[node] + value, 0, 0);
        var mid = (lo + hi) / 2;
        int left = _left[node], right = _right[node];
        if (index < mid) left = Update(left, lo, mid, index, value, assign);
        else right = Update(right, mid, hi, index, value, assign);
        return Create(_sum[left] + _sum[right], left, right);
    }

    private long Query(int node, int lo, int hi, int left, int right)
    {
        if (node == 0 || right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return _sum[node];
        var mid = (lo + hi) / 2;
        return Query(_left[node], lo, mid, left, right) + Query(_right[node], mid, hi, left, right);
    }
}

public sealed class RangeKthSmallest
{
    private readonly long[] _sorted;
    private readonly PersistentSegmentTree _tree;
    private readonly List<int> _roots;

    public RangeKthSmallest(IReadOnlyList<long> values)
    {
        _sorted = values.Distinct().Order().ToArray();
        _tree = new PersistentSegmentTree(Math.Max(1, values.Count));
        _roots = [_tree.EmptyVersion];
        foreach (var v in values) _roots.Add(_tree.Add(_roots[^1], Array.BinarySearch(_sorted, v), 1));
    }

    public long Kth(int left, int right, int k)
    {
        Check(left, right);
        if (k < 0 || k >= right - left) throw new ArgumentOutOfRangeException(nameof(k), "Rank out of range.");
        return _sorted[_tree.KthDifference(_roots[left], _roots[right], k)];
    }

    public long CountLess(int left, int right, long x)
    {
        Check(left, right);
        var position = Array.BinarySearch(_sorted, x);
        var id = position < 0 ? ~position : position;
        if (id == 0) return 0;
        return _tree.Query(_roots[right], 0, id) - _tree.Query(_roots[left], 0, id);
    }

    private void Check(int left, int right)
    {
        if (left < 0 || right >= _roots.Count || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }
}
