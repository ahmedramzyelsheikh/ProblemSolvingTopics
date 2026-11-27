namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class MergeSortTree
{
    private readonly int _n;
    private readonly long[] _sortedValues;
    private readonly long[][] _nodes;

    public MergeSortTree(IReadOnlyList<long> values)
    {
        _n = values.Count;
        if (_n == 0) throw new ArgumentException("Empty array.");
        _nodes = new long[4 * _n][];
        Build(1, 0, _n, values);
        _sortedValues = values.Distinct().Order().ToArray();
    }

    public long CountLess(int left, int right, long x)
    {
        Check(left, right);
        return CountLess(1, 0, _n, left, right, x);
    }

    public long CountIn(int left, int right, long low, long high) =>
        low >= high ? 0 : CountLess(left, right, high) - CountLess(left, right, low);

    public long Kth(int left, int right, int k)
    {
        Check(left, right);
        if (k < 0 || k >= right - left) throw new ArgumentOutOfRangeException(nameof(k), "Rank out of range.");
        int lo = 0, hi = _sortedValues.Length - 1;
        while (lo < hi)
        {
            var mid = (lo + hi) / 2;
            if (CountLess(left, right, _sortedValues[mid] + 1) > k) hi = mid;
            else lo = mid + 1;
        }
        return _sortedValues[lo];
    }

    private void Check(int left, int right)
    {
        if (left < 0 || right > _n || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }

    private void Build(int v, int lo, int hi, IReadOnlyList<long> values)
    {
        if (hi - lo == 1)
        {
            _nodes[v] = [values[lo]];
            return;
        }
        var mid = (lo + hi) / 2;
        Build(2 * v, lo, mid, values);
        Build(2 * v + 1, mid, hi, values);
        long[] a = _nodes[2 * v], b = _nodes[2 * v + 1];
        var merged = new long[a.Length + b.Length];
        int i = 0, j = 0, k = 0;
        while (i < a.Length && j < b.Length) merged[k++] = a[i] <= b[j] ? a[i++] : b[j++];
        while (i < a.Length) merged[k++] = a[i++];
        while (j < b.Length) merged[k++] = b[j++];
        _nodes[v] = merged;
    }

    private long CountLess(int v, int lo, int hi, int left, int right, long x)
    {
        if (right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return LowerBound(_nodes[v], x);
        var mid = (lo + hi) / 2;
        return CountLess(2 * v, lo, mid, left, right, x) + CountLess(2 * v + 1, mid, hi, left, right, x);
    }

    private static int LowerBound(long[] sorted, long x)
    {
        int lo = 0, hi = sorted.Length;
        while (lo < hi)
        {
            var mid = (lo + hi) / 2;
            if (sorted[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
}
