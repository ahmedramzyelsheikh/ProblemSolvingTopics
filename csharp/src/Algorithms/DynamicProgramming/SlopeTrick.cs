namespace ProblemSolving.Algorithms.DynamicProgramming;

public sealed class SlopeTrick
{
    private const long Infinity = long.MaxValue / 4;
    private PriorityQueue<long, long> _left = new();
    private PriorityQueue<long, long> _right = new();
    private long _addLeft;
    private long _addRight;

    public long MinValue { get; private set; }

    public void AddConstant(long c) => MinValue += c;

    public void AddXMinusA(long a)
    {
        MinValue += Math.Max(0, TopLeft() - a);
        PushLeft(a);
        PushRight(PopLeft());
    }

    public void AddAMinusX(long a)
    {
        MinValue += Math.Max(0, a - TopRight());
        PushRight(a);
        PushLeft(PopRight());
    }

    public void AddAbs(long a)
    {
        AddXMinusA(a);
        AddAMinusX(a);
    }

    public void ClearRight() => _right = new PriorityQueue<long, long>();

    public void ClearLeft() => _left = new PriorityQueue<long, long>();

    public void Shift(long a)
    {
        _addLeft += a;
        _addRight += a;
    }

    public long Evaluate(long x)
    {
        var value = MinValue;
        foreach (var (stored, _) in _left.UnorderedItems) value += Math.Max(0, stored + _addLeft - x);
        foreach (var (stored, _) in _right.UnorderedItems) value += Math.Max(0, x - (stored + _addRight));
        return value;
    }

    public static long MinCostNonDecreasing(IReadOnlyList<long> a)
    {
        var f = new SlopeTrick();
        foreach (var x in a)
        {
            f.AddAbs(x);
            f.ClearRight();
        }
        return f.MinValue;
    }

    public static long MinCostStrictlyIncreasing(IReadOnlyList<long> a) => MinCostNonDecreasing(a.Select((x, i) => x - i).ToArray());

    private long TopLeft() => _left.Count == 0 ? -Infinity : _left.Peek() + _addLeft;

    private long TopRight() => _right.Count == 0 ? Infinity : _right.Peek() + _addRight;

    private void PushLeft(long a) => _left.Enqueue(a - _addLeft, -(a - _addLeft));

    private void PushRight(long a) => _right.Enqueue(a - _addRight, a - _addRight);

    private long PopLeft()
    {
        var value = TopLeft();
        if (_left.Count > 0) _left.Dequeue();
        return value;
    }

    private long PopRight()
    {
        var value = TopRight();
        if (_right.Count > 0) _right.Dequeue();
        return value;
    }
}
