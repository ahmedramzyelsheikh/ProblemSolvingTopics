namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class LinkCutTree
{
    private readonly int[] _left;
    private readonly int[] _right;
    private readonly int[] _parent;
    private readonly bool[] _reversed;
    private readonly long[] _value;
    private readonly long[] _sum;
    private readonly List<int> _path = [];

    public LinkCutTree(IReadOnlyList<long> values)
    {
        var n = values.Count + 1;
        _left = new int[n];
        _right = new int[n];
        _parent = new int[n];
        _reversed = new bool[n];
        _value = new long[n];
        _sum = new long[n];
        for (var i = 0; i < values.Count; i++)
        {
            _value[i + 1] = values[i];
            _sum[i + 1] = values[i];
        }
    }

    public int Count => _value.Length - 1;

    public bool Connected(int u, int v)
    {
        Check(u);
        Check(v);
        return FindRoot(u + 1) == FindRoot(v + 1);
    }

    public bool Link(int u, int v)
    {
        if (Connected(u, v)) return false;
        MakeRoot(u + 1);
        _parent[u + 1] = v + 1;
        return true;
    }

    public bool Cut(int u, int v)
    {
        Check(u);
        Check(v);
        int x = u + 1, y = v + 1;
        MakeRoot(x);
        Access(y);
        Push(x);
        if (_left[y] != x || _right[x] != 0) return false;
        _left[y] = 0;
        _parent[x] = 0;
        Pull(y);
        return true;
    }

    public void Set(int v, long value)
    {
        Check(v);
        Access(v + 1);
        _value[v + 1] = value;
        Pull(v + 1);
    }

    public long PathSum(int u, int v)
    {
        if (!Connected(u, v)) throw new InvalidOperationException("The vertices are not connected.");
        MakeRoot(u + 1);
        Access(v + 1);
        return _sum[v + 1];
    }

    public int Lca(int root, int u, int v)
    {
        if (!Connected(root, u) || !Connected(root, v)) throw new InvalidOperationException("The vertices are not connected.");
        MakeRoot(root + 1);
        Access(u + 1);
        return Access(v + 1) - 1;
    }

    private void Check(int v)
    {
        if (v < 0 || v >= Count) throw new ArgumentOutOfRangeException(nameof(v));
    }

    private bool IsRoot(int x)
    {
        var p = _parent[x];
        return p == 0 || (_left[p] != x && _right[p] != x);
    }

    private void Pull(int x) => _sum[x] = _value[x] + _sum[_left[x]] + _sum[_right[x]];

    private void Push(int x)
    {
        if (!_reversed[x]) return;
        (_left[x], _right[x]) = (_right[x], _left[x]);
        if (_left[x] != 0) _reversed[_left[x]] = !_reversed[_left[x]];
        if (_right[x] != 0) _reversed[_right[x]] = !_reversed[_right[x]];
        _reversed[x] = false;
    }

    private void Rotate(int x)
    {
        int p = _parent[x], g = _parent[p];
        var isRight = _right[p] == x;
        if (!IsRoot(p))
        {
            if (_right[g] == p) _right[g] = x;
            else _left[g] = x;
        }
        _parent[x] = g;
        if (isRight)
        {
            _right[p] = _left[x];
            if (_left[x] != 0) _parent[_left[x]] = p;
            _left[x] = p;
        }
        else
        {
            _left[p] = _right[x];
            if (_right[x] != 0) _parent[_right[x]] = p;
            _right[x] = p;
        }
        _parent[p] = x;
        Pull(p);
        Pull(x);
    }

    private void Splay(int x)
    {
        _path.Clear();
        for (var y = x; ; y = _parent[y])
        {
            _path.Add(y);
            if (IsRoot(y)) break;
        }
        for (var i = _path.Count - 1; i >= 0; i--) Push(_path[i]);
        while (!IsRoot(x))
        {
            var p = _parent[x];
            if (!IsRoot(p))
            {
                var g = _parent[p];
                Rotate((_right[g] == p) == (_right[p] == x) ? p : x);
            }
            Rotate(x);
        }
    }

    private int Access(int x)
    {
        var last = 0;
        for (var y = x; y != 0; y = _parent[y])
        {
            Splay(y);
            _right[y] = last;
            Pull(y);
            last = y;
        }
        Splay(x);
        return last;
    }

    private void MakeRoot(int x)
    {
        Access(x);
        _reversed[x] = !_reversed[x];
        Push(x);
    }

    private int FindRoot(int x)
    {
        Access(x);
        Push(x);
        while (_left[x] != 0)
        {
            x = _left[x];
            Push(x);
        }
        Splay(x);
        return x;
    }
}
