namespace ProblemSolving.Algorithms.Trees;

public sealed class RollbackDsu
{
    private readonly int[] _parent;
    private readonly int[] _size;
    private readonly List<int> _history = [];

    public RollbackDsu(int n)
    {
        _parent = Enumerable.Range(0, n).ToArray();
        _size = Enumerable.Repeat(1, n).ToArray();
        Components = n;
    }

    public int Components { get; private set; }

    public int Find(int x)
    {
        while (_parent[x] != x) x = _parent[x];
        return x;
    }

    public bool Unite(int a, int b)
    {
        a = Find(a);
        b = Find(b);
        if (a == b)
        {
            _history.Add(-1);
            return false;
        }
        if (_size[a] < _size[b]) (a, b) = (b, a);
        _parent[b] = a;
        _size[a] += _size[b];
        Components--;
        _history.Add(b);
        return true;
    }

    public int Snapshot() => _history.Count;

    public void Rollback(int snapshot)
    {
        while (_history.Count > snapshot)
        {
            var b = _history[^1];
            _history.RemoveAt(_history.Count - 1);
            if (b < 0) continue;
            var a = _parent[b];
            _size[a] -= _size[b];
            _parent[b] = b;
            Components++;
        }
    }

    public bool Same(int a, int b) => Find(a) == Find(b);

    public int Size(int x) => _size[Find(x)];
}

public sealed class WeightedDsu
{
    private readonly int[] _parent;
    private readonly int[] _size;
    private readonly long[] _offset;

    public WeightedDsu(int n)
    {
        _parent = Enumerable.Range(0, n).ToArray();
        _size = Enumerable.Repeat(1, n).ToArray();
        _offset = new long[n];
    }

    public int Find(int x)
    {
        var path = new List<int>();
        while (_parent[x] != x)
        {
            path.Add(x);
            x = _parent[x];
        }
        for (var i = path.Count - 1; i >= 0; i--)
        {
            var v = path[i];
            var p = _parent[v];
            if (p != x) _offset[v] += _offset[p];
            _parent[v] = x;
        }
        return x;
    }

    public long Potential(int x)
    {
        Find(x);
        return _offset[x];
    }

    public bool Unite(int a, int b, long difference)
    {
        var ra = Find(a);
        var rb = Find(b);
        var pa = _offset[a];
        var pb = _offset[b];
        if (ra == rb) return pb - pa == difference;
        var rootDifference = difference + pa - pb;
        if (_size[ra] >= _size[rb])
        {
            _parent[rb] = ra;
            _offset[rb] = rootDifference;
            _size[ra] += _size[rb];
        }
        else
        {
            _parent[ra] = rb;
            _offset[ra] = -rootDifference;
            _size[rb] += _size[ra];
        }
        return true;
    }

    public long? Difference(int a, int b)
    {
        if (Find(a) != Find(b)) return null;
        return _offset[b] - _offset[a];
    }
}

public sealed class ParityDsu
{
    private readonly int[] _parent;
    private readonly int[] _size;
    private readonly int[] _parity;

    public ParityDsu(int n)
    {
        _parent = Enumerable.Range(0, n).ToArray();
        _size = Enumerable.Repeat(1, n).ToArray();
        _parity = new int[n];
    }

    public int Find(int x)
    {
        var path = new List<int>();
        while (_parent[x] != x)
        {
            path.Add(x);
            x = _parent[x];
        }
        for (var i = path.Count - 1; i >= 0; i--)
        {
            var v = path[i];
            var p = _parent[v];
            if (p != x) _parity[v] ^= _parity[p];
            _parent[v] = x;
        }
        return x;
    }

    public bool Unite(int a, int b, bool different)
    {
        var ra = Find(a);
        var rb = Find(b);
        var relation = _parity[a] ^ _parity[b] ^ (different ? 1 : 0);
        if (ra == rb) return relation == 0;
        var keep = _size[ra] >= _size[rb] ? ra : rb;
        var attach = keep == ra ? rb : ra;
        _parent[attach] = keep;
        _parity[attach] = relation;
        _size[keep] += _size[attach];
        return true;
    }

    public bool? Different(int a, int b)
    {
        if (Find(a) != Find(b)) return null;
        return _parity[a] != _parity[b];
    }
}
