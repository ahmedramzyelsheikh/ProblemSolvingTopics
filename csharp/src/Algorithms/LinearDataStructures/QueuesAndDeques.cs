namespace ProblemSolving.Algorithms.LinearDataStructures;

public sealed class RingDeque<T>
{
    private T[] _data = [];
    private int _head;

    public int Count { get; private set; }

    public int Capacity => _data.Length;

    public T this[int index]
    {
        get
        {
            if (index < 0 || index >= Count) throw new ArgumentOutOfRangeException(nameof(index));
            return _data[(_head + index) % _data.Length];
        }
    }

    public T Front => Count == 0 ? throw new InvalidOperationException("Empty deque.") : _data[_head];

    public T Back => Count == 0 ? throw new InvalidOperationException("Empty deque.") : _data[(_head + Count - 1) % _data.Length];

    public void PushBack(T value)
    {
        GrowIfFull();
        _data[(_head + Count) % _data.Length] = value;
        Count++;
    }

    public void PushFront(T value)
    {
        GrowIfFull();
        _head = (_head + _data.Length - 1) % _data.Length;
        _data[_head] = value;
        Count++;
    }

    public T PopFront()
    {
        if (Count == 0) throw new InvalidOperationException("Empty deque.");
        var value = _data[_head];
        _data[_head] = default!;
        _head = (_head + 1) % _data.Length;
        Count--;
        return value;
    }

    public T PopBack()
    {
        if (Count == 0) throw new InvalidOperationException("Empty deque.");
        Count--;
        var index = (_head + Count) % _data.Length;
        var value = _data[index];
        _data[index] = default!;
        return value;
    }

    private void GrowIfFull()
    {
        if (Count < _data.Length) return;
        var bigger = new T[_data.Length == 0 ? 4 : _data.Length * 2];
        for (var i = 0; i < Count; i++) bigger[i] = _data[(_head + i) % _data.Length];
        _data = bigger;
        _head = 0;
    }
}

public sealed class QueueFromStacks<T>
{
    private readonly Stack<T> _in = new();
    private readonly Stack<T> _out = new();

    public int Count => _in.Count + _out.Count;

    public long Transfers { get; private set; }

    public void Enqueue(T value) => _in.Push(value);

    public T Dequeue()
    {
        Refill();
        return _out.Pop();
    }

    public T Peek()
    {
        Refill();
        return _out.Peek();
    }

    private void Refill()
    {
        if (_out.Count > 0) return;
        if (_in.Count == 0) throw new InvalidOperationException("Empty queue.");
        while (_in.Count > 0)
        {
            _out.Push(_in.Pop());
            Transfers++;
        }
    }
}

public sealed class MinQueue
{
    private readonly Stack<(long Value, long Min)> _in = new();
    private readonly Stack<(long Value, long Min)> _out = new();

    public int Count => _in.Count + _out.Count;

    public void Enqueue(long value) => _in.Push((value, _in.Count == 0 ? value : Math.Min(value, _in.Peek().Min)));

    public long Dequeue()
    {
        if (_out.Count == 0)
        {
            if (_in.Count == 0) throw new InvalidOperationException("Empty queue.");
            while (_in.Count > 0)
            {
                var value = _in.Pop().Value;
                _out.Push((value, _out.Count == 0 ? value : Math.Min(value, _out.Peek().Min)));
            }
        }
        return _out.Pop().Value;
    }

    public long Min
    {
        get
        {
            if (Count == 0) throw new InvalidOperationException("Empty queue.");
            if (_in.Count == 0) return _out.Peek().Min;
            if (_out.Count == 0) return _in.Peek().Min;
            return Math.Min(_in.Peek().Min, _out.Peek().Min);
        }
    }
}

public static class Josephus
{
    public static List<int> Order(int n, int k)
    {
        if (n < 0 || k <= 0) throw new ArgumentOutOfRangeException(nameof(k), "Need n >= 0 and k > 0.");
        var circle = new RingDeque<int>();
        for (var i = 1; i <= n; i++) circle.PushBack(i);
        var order = new List<int>(n);
        while (circle.Count > 0)
        {
            var skips = (k - 1) % circle.Count;
            for (var s = 0; s < skips; s++) circle.PushBack(circle.PopFront());
            order.Add(circle.PopFront());
        }
        return order;
    }
}
