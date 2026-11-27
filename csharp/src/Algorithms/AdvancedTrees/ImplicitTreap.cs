namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class ImplicitTreap(int seed = 5489)
{
    private readonly Random _random = new(seed);
    private readonly List<int> _left = [0];
    private readonly List<int> _right = [0];
    private readonly List<int> _priority = [0];
    private readonly List<int> _size = [0];
    private readonly List<long> _value = [0];
    private readonly List<long> _sum = [0];
    private readonly List<long> _lazy = [0];
    private readonly List<bool> _reversed = [false];
    private int _root;

    public int Count => _size[_root];

    public void Insert(int position, long value)
    {
        if (position < 0 || position > Count) throw new ArgumentOutOfRangeException(nameof(position));
        _left.Add(0);
        _right.Add(0);
        _priority.Add(_random.Next());
        _size.Add(1);
        _value.Add(value);
        _sum.Add(value);
        _lazy.Add(0);
        _reversed.Add(false);
        var fresh = _size.Count - 1;
        var (a, b) = Split(_root, position);
        _root = Merge(Merge(a, fresh), b);
    }

    public void RemoveAt(int position)
    {
        Check(position, position + 1);
        var (a, rest) = Split(_root, position);
        var (_, b) = Split(rest, 1);
        _root = Merge(a, b);
    }

    public long Get(int position) => Sum(position, position + 1);

    public void Reverse(int left, int right)
    {
        Check(left, right);
        Apply(left, right, t => _reversed[t] = !_reversed[t]);
    }

    public void Add(int left, int right, long delta)
    {
        Check(left, right);
        Apply(left, right, t => AddTo(t, delta));
    }

    public long Sum(int left, int right)
    {
        Check(left, right);
        long result = 0;
        Apply(left, right, t => result = _sum[t]);
        return result;
    }

    public List<long> ToList()
    {
        var output = new List<long>(Count);
        var stack = new Stack<int>();
        var t = _root;
        while (t != 0 || stack.Count > 0)
        {
            while (t != 0)
            {
                Push(t);
                stack.Push(t);
                t = _left[t];
            }
            t = stack.Pop();
            output.Add(_value[t]);
            t = _right[t];
        }
        return output;
    }

    private void Check(int left, int right)
    {
        if (left < 0 || right > Count || left >= right) throw new ArgumentOutOfRangeException(nameof(left), "Empty or invalid range.");
    }

    private void Apply(int left, int right, Action<int> action)
    {
        var (a, rest) = Split(_root, left);
        var (middle, b) = Split(rest, right - left);
        action(middle);
        _root = Merge(Merge(a, middle), b);
    }

    private void AddTo(int t, long delta)
    {
        if (t == 0) return;
        _value[t] += delta;
        _sum[t] += delta * _size[t];
        _lazy[t] += delta;
    }

    private void Push(int t)
    {
        if (_reversed[t])
        {
            (_left[t], _right[t]) = (_right[t], _left[t]);
            if (_left[t] != 0) _reversed[_left[t]] = !_reversed[_left[t]];
            if (_right[t] != 0) _reversed[_right[t]] = !_reversed[_right[t]];
            _reversed[t] = false;
        }
        if (_lazy[t] != 0)
        {
            AddTo(_left[t], _lazy[t]);
            AddTo(_right[t], _lazy[t]);
            _lazy[t] = 0;
        }
    }

    private void Pull(int t)
    {
        _size[t] = 1 + _size[_left[t]] + _size[_right[t]];
        _sum[t] = _value[t] + _sum[_left[t]] + _sum[_right[t]];
    }

    private (int, int) Split(int t, int count)
    {
        if (t == 0) return (0, 0);
        Push(t);
        if (_size[_left[t]] >= count)
        {
            var (a, b) = Split(_left[t], count);
            _left[t] = b;
            Pull(t);
            return (a, t);
        }
        var (c, d) = Split(_right[t], count - _size[_left[t]] - 1);
        _right[t] = c;
        Pull(t);
        return (t, d);
    }

    private int Merge(int a, int b)
    {
        if (a == 0) return b;
        if (b == 0) return a;
        if (_priority[a] > _priority[b])
        {
            Push(a);
            _right[a] = Merge(_right[a], b);
            Pull(a);
            return a;
        }
        Push(b);
        _left[b] = Merge(a, _left[b]);
        Pull(b);
        return b;
    }
}
