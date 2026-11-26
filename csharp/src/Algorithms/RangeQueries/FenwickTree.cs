namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class FenwickTree
{
    private readonly long[] _tree;

    public FenwickTree(int n) => _tree = new long[n + 1];

    public FenwickTree(IReadOnlyList<long> values)
    {
        _tree = new long[values.Count + 1];
        for (var i = 1; i < _tree.Length; i++)
        {
            _tree[i] += values[i - 1];
            var parent = i + (i & -i);
            if (parent < _tree.Length) _tree[parent] += _tree[i];
        }
    }

    public int Count => _tree.Length - 1;

    public void Add(int index, long delta)
    {
        if (index < 0 || index >= Count) throw new ArgumentOutOfRangeException(nameof(index));
        for (var i = index + 1; i < _tree.Length; i += i & -i) _tree[i] += delta;
    }

    public long PrefixSum(int count)
    {
        if (count < 0 || count > Count) throw new ArgumentOutOfRangeException(nameof(count));
        long sum = 0;
        for (var i = count; i > 0; i -= i & -i) sum += _tree[i];
        return sum;
    }

    public long RangeSum(int left, int right) => PrefixSum(right) - PrefixSum(left);

    public int LowerBound(long target)
    {
        if (target <= 0) return 0;
        var position = 0;
        var step = 1;
        while (step * 2 < _tree.Length) step *= 2;
        for (; step > 0; step /= 2)
        {
            if (position + step >= _tree.Length || _tree[position + step] >= target) continue;
            position += step;
            target -= _tree[position];
        }
        return position;
    }
}

public sealed class RangeFenwickTree(int n)
{
    private readonly FenwickTree _base = new(n);
    private readonly FenwickTree _slope = new(n);

    public void RangeAdd(int left, int right, long delta)
    {
        if (left < 0 || right > n || left > right) throw new ArgumentOutOfRangeException(nameof(right));
        Point(left, delta);
        Point(right, -delta);
    }

    public long PrefixSum(int count) => _slope.PrefixSum(count) * count + _base.PrefixSum(count);

    public long RangeSum(int left, int right) => PrefixSum(right) - PrefixSum(left);

    public long PointValue(int index) => RangeSum(index, index + 1);

    private void Point(int index, long delta)
    {
        if (index >= n) return;
        _slope.Add(index, delta);
        _base.Add(index, -delta * index);
    }
}

public sealed class FenwickTree2D(int rows, int cols)
{
    private readonly long[,] _tree = new long[rows + 1, cols + 1];

    public void Add(int row, int col, long delta)
    {
        if (row < 0 || row >= rows || col < 0 || col >= cols) throw new ArgumentOutOfRangeException(nameof(row));
        for (var r = row + 1; r <= rows; r += r & -r)
            for (var c = col + 1; c <= cols; c += c & -c) _tree[r, c] += delta;
    }

    public long PrefixSum(int rowCount, int colCount)
    {
        long sum = 0;
        for (var r = rowCount; r > 0; r -= r & -r)
            for (var c = colCount; c > 0; c -= c & -c) sum += _tree[r, c];
        return sum;
    }

    public long RectangleSum(int row1, int col1, int row2, int col2) =>
        PrefixSum(row2, col2) - PrefixSum(row1, col2) - PrefixSum(row2, col1) + PrefixSum(row1, col1);
}
