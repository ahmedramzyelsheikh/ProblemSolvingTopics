using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class HeavyLight
{
    private readonly int[] _parent;
    private readonly int[] _depth;
    private readonly int[] _size;
    private readonly int[] _head;
    private readonly int[] _position;
    private readonly int[] _order;

    public HeavyLight(IReadOnlyList<List<int>> adjacency, int root)
    {
        var tree = TreeTraversal.RootTree(adjacency, root);
        var n = adjacency.Count;
        _parent = tree.Parent;
        _depth = tree.Depth;
        _size = tree.SubtreeSize;
        var heavy = Enumerable.Repeat(-1, n).ToArray();
        for (var v = 0; v < n; v++)
            foreach (var c in adjacency[v])
                if (c != _parent[v] && (heavy[v] < 0 || _size[c] > _size[heavy[v]])) heavy[v] = c;
        _head = new int[n];
        _position = new int[n];
        _order = new int[n];
        var next = 0;
        var heads = new Stack<int>();
        heads.Push(root);
        while (heads.Count > 0)
        {
            var h = heads.Pop();
            for (var v = h; v >= 0; v = heavy[v])
            {
                _head[v] = h;
                _position[v] = next;
                _order[next++] = v;
                foreach (var c in adjacency[v])
                    if (c != _parent[v] && c != heavy[v]) heads.Push(c);
            }
        }
    }

    public int Position(int v) => _position[v];

    public int VertexAt(int position) => _order[position];

    public int Head(int v) => _head[v];

    public (int Left, int Right) SubtreeRange(int v) => (_position[v], _position[v] + _size[v]);

    public int Lca(int u, int v)
    {
        while (_head[u] != _head[v])
        {
            if (_depth[_head[u]] < _depth[_head[v]]) (u, v) = (v, u);
            u = _parent[_head[u]];
        }
        return _depth[u] < _depth[v] ? u : v;
    }

    public List<(int Left, int Right)> PathSegments(int u, int v, bool edgesOnly = false)
    {
        var segments = new List<(int, int)>();
        while (_head[u] != _head[v])
        {
            if (_depth[_head[u]] < _depth[_head[v]]) (u, v) = (v, u);
            segments.Add((_position[_head[u]], _position[u] + 1));
            u = _parent[_head[u]];
        }
        if (_depth[u] > _depth[v]) (u, v) = (v, u);
        var from = _position[u] + (edgesOnly ? 1 : 0);
        if (from <= _position[v]) segments.Add((from, _position[v] + 1));
        return segments;
    }
}

public sealed class PathQueries
{
    private readonly HeavyLight _hld;
    private readonly int _n;
    private readonly long[] _sum;
    private readonly long[] _max;

    public PathQueries(IReadOnlyList<List<int>> adjacency, IReadOnlyList<long> values, int root)
    {
        if (values.Count != adjacency.Count) throw new ArgumentException("One value per vertex.", nameof(values));
        _hld = new HeavyLight(adjacency, root);
        _n = adjacency.Count;
        _sum = new long[2 * _n];
        _max = Enumerable.Repeat(long.MinValue, 2 * _n).ToArray();
        for (var v = 0; v < _n; v++)
        {
            _sum[_n + _hld.Position(v)] = values[v];
            _max[_n + _hld.Position(v)] = values[v];
        }
        for (var i = _n - 1; i >= 1; i--) Pull(i);
    }

    public HeavyLight Decomposition => _hld;

    public void Set(int v, long value)
    {
        var i = _n + _hld.Position(v);
        _sum[i] = value;
        _max[i] = value;
        for (i /= 2; i >= 1; i /= 2) Pull(i);
    }

    public long PathSum(int u, int v) => _hld.PathSegments(u, v).Sum(s => Range(s.Left, s.Right).Sum);

    public long PathMax(int u, int v) => _hld.PathSegments(u, v).Max(s => Range(s.Left, s.Right).Max);

    public long SubtreeSum(int v)
    {
        var (l, r) = _hld.SubtreeRange(v);
        return Range(l, r).Sum;
    }

    private void Pull(int i)
    {
        _sum[i] = _sum[2 * i] + _sum[2 * i + 1];
        _max[i] = Math.Max(_max[2 * i], _max[2 * i + 1]);
    }

    private (long Sum, long Max) Range(int l, int r)
    {
        long s = 0, m = long.MinValue;
        for (l += _n, r += _n; l < r; l /= 2, r /= 2)
        {
            if ((l & 1) == 1)
            {
                s += _sum[l];
                m = Math.Max(m, _max[l++]);
            }
            if ((r & 1) == 1)
            {
                s += _sum[--r];
                m = Math.Max(m, _max[r]);
            }
        }
        return (s, m);
    }
}
