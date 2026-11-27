using System.Numerics;
using ProblemSolving.Algorithms.RangeQueries;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class BinaryLifting
{
    private readonly int[] _depth;
    private readonly int[][] _up;

    public BinaryLifting(IReadOnlyList<List<int>> adjacency, int root)
    {
        var tree = TreeTraversal.RootTree(adjacency, root);
        var n = adjacency.Count;
        _depth = tree.Depth;
        var levels = 1;
        while ((1 << levels) < n) levels++;
        _up = new int[levels][];
        _up[0] = new int[n];
        for (var v = 0; v < n; v++) _up[0][v] = tree.Parent[v] < 0 ? v : tree.Parent[v];
        for (var k = 1; k < levels; k++)
        {
            _up[k] = new int[n];
            for (var v = 0; v < n; v++) _up[k][v] = _up[k - 1][_up[k - 1][v]];
        }
    }

    public int Depth(int v) => _depth[v];

    public int KthAncestor(int v, int k)
    {
        if (k < 0 || k > _depth[v]) return -1;
        for (var j = 0; k > 0; j++, k >>= 1)
            if ((k & 1) == 1) v = _up[j][v];
        return v;
    }

    public int Lca(int u, int v)
    {
        if (_depth[u] < _depth[v]) (u, v) = (v, u);
        u = KthAncestor(u, _depth[u] - _depth[v]);
        if (u == v) return u;
        for (var j = _up.Length - 1; j >= 0; j--)
        {
            if (_up[j][u] != _up[j][v])
            {
                u = _up[j][u];
                v = _up[j][v];
            }
        }
        return _up[0][u];
    }

    public int Distance(int u, int v) => _depth[u] + _depth[v] - 2 * _depth[Lca(u, v)];

    public int KthOnPath(int u, int v, int k)
    {
        var w = Lca(u, v);
        var upPart = _depth[u] - _depth[w];
        var total = upPart + _depth[v] - _depth[w];
        if (k < 0 || k > total) return -1;
        return k <= upPart ? KthAncestor(u, k) : KthAncestor(v, total - k);
    }
}

public sealed class EulerLca
{
    private readonly int[] _first;
    private readonly SparseTable<(int Depth, int Vertex)> _table;

    public EulerLca(IReadOnlyList<List<int>> adjacency, int root)
    {
        var depth = TreeTraversal.RootTree(adjacency, root).Depth;
        var walk = EulerTour.Walk(adjacency, root);
        _first = Enumerable.Repeat(-1, adjacency.Count).ToArray();
        var items = new (int, int)[walk.Count];
        for (var i = 0; i < walk.Count; i++)
        {
            var v = walk[i];
            if (_first[v] < 0) _first[v] = i;
            items[i] = (depth[v], v);
        }
        _table = new SparseTable<(int Depth, int Vertex)>(items, (a, b) => a.CompareTo(b) <= 0 ? a : b);
    }

    public int Lca(int u, int v)
    {
        int l = _first[u], r = _first[v];
        if (l > r) (l, r) = (r, l);
        return _table.Query(l, r + 1).Vertex;
    }
}

public sealed class SuccessorLifting
{
    private readonly int[][] _jump;
    private readonly long _maxSteps;

    public SuccessorLifting(IReadOnlyList<int> next, long maxSteps)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(maxSteps);
        var levels = Math.Max(1, 64 - BitOperations.LeadingZeroCount((ulong)maxSteps));
        _jump = new int[levels][];
        _jump[0] = [.. next];
        for (var k = 1; k < levels; k++)
        {
            _jump[k] = new int[next.Count];
            for (var v = 0; v < next.Count; v++) _jump[k][v] = _jump[k - 1][_jump[k - 1][v]];
        }
        _maxSteps = maxSteps;
    }

    public int Jump(int v, long steps)
    {
        if (steps < 0 || steps > _maxSteps) throw new ArgumentOutOfRangeException(nameof(steps));
        for (var j = 0; steps > 0; j++, steps >>= 1)
            if ((steps & 1) == 1) v = _jump[j][v];
        return v;
    }
}
