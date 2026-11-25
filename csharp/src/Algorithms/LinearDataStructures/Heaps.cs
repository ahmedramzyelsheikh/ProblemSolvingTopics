namespace ProblemSolving.Algorithms.LinearDataStructures;

public sealed class BinaryHeap<T>
{
    private readonly List<T> _data;
    private readonly IComparer<T> _comparer;

    public BinaryHeap(IComparer<T>? comparer = null)
    {
        _data = [];
        _comparer = comparer ?? Comparer<T>.Default;
    }

    public BinaryHeap(IEnumerable<T> values, IComparer<T>? comparer = null)
    {
        _data = [.. values];
        _comparer = comparer ?? Comparer<T>.Default;
        for (var i = _data.Count / 2 - 1; i >= 0; i--) SiftDown(i);
    }

    public int Count => _data.Count;

    public IReadOnlyList<T> Raw => _data;

    public T Top => _data.Count == 0 ? throw new InvalidOperationException("Empty heap.") : _data[0];

    public void Push(T value)
    {
        _data.Add(value);
        SiftUp(_data.Count - 1);
    }

    public T Pop()
    {
        if (_data.Count == 0) throw new InvalidOperationException("Empty heap.");
        var top = _data[0];
        _data[0] = _data[^1];
        _data.RemoveAt(_data.Count - 1);
        if (_data.Count > 0) SiftDown(0);
        return top;
    }

    private bool Before(int a, int b) => _comparer.Compare(_data[a], _data[b]) < 0;

    private void SiftUp(int i)
    {
        while (i > 0)
        {
            var parent = (i - 1) / 2;
            if (!Before(i, parent)) return;
            (_data[i], _data[parent]) = (_data[parent], _data[i]);
            i = parent;
        }
    }

    private void SiftDown(int i)
    {
        while (true)
        {
            var best = i;
            var left = 2 * i + 1;
            var right = left + 1;
            if (left < _data.Count && Before(left, best)) best = left;
            if (right < _data.Count && Before(right, best)) best = right;
            if (best == i) return;
            (_data[i], _data[best]) = (_data[best], _data[i]);
            i = best;
        }
    }
}

public sealed class RunningMedian
{
    private readonly BinaryHeap<long> _lower = new(Comparer<long>.Create((a, b) => b.CompareTo(a)));
    private readonly BinaryHeap<long> _upper = new();

    public int Count => _lower.Count + _upper.Count;

    public void Add(long x)
    {
        if (_lower.Count == 0 || x <= _lower.Top) _lower.Push(x);
        else _upper.Push(x);
        if (_lower.Count > _upper.Count + 1) _upper.Push(_lower.Pop());
        if (_upper.Count > _lower.Count) _lower.Push(_upper.Pop());
    }

    public long LowerMedian => _lower.Count == 0 ? throw new InvalidOperationException("No values.") : _lower.Top;

    public double Median
    {
        get
        {
            if (_lower.Count == 0) throw new InvalidOperationException("No values.");
            return _lower.Count > _upper.Count ? _lower.Top : (_lower.Top + (double)_upper.Top) / 2;
        }
    }
}

public static class Heaps
{
    public static List<long> KLargest(IEnumerable<long> a, int k)
    {
        var heap = new BinaryHeap<long>();
        foreach (var x in a)
        {
            if (heap.Count < k) heap.Push(x);
            else if (k > 0 && x > heap.Top)
            {
                heap.Pop();
                heap.Push(x);
            }
        }
        var result = new List<long>();
        while (heap.Count > 0) result.Add(heap.Pop());
        result.Reverse();
        return result;
    }

    public static List<long> MergeKSorted(IReadOnlyList<IReadOnlyList<long>> lists)
    {
        var heap = new BinaryHeap<(long Value, int List, int Index)>();
        for (var i = 0; i < lists.Count; i++)
            if (lists[i].Count > 0) heap.Push((lists[i][0], i, 0));
        var merged = new List<long>();
        while (heap.Count > 0)
        {
            var (value, list, index) = heap.Pop();
            merged.Add(value);
            if (index + 1 < lists[list].Count) heap.Push((lists[list][index + 1], list, index + 1));
        }
        return merged;
    }

    public static long MinMergeCost(IEnumerable<long> sizes)
    {
        var heap = new BinaryHeap<long>(sizes);
        long total = 0;
        while (heap.Count > 1)
        {
            var merged = heap.Pop() + heap.Pop();
            total += merged;
            heap.Push(merged);
        }
        return total;
    }
}
