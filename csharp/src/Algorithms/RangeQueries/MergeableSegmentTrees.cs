using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class MergeableSegmentTrees
{
    private readonly int _universe;
    private readonly List<long> _count = [0];
    private readonly List<long> _bestCount = [0];
    private readonly List<int> _bestValue = [0];
    private readonly List<int> _left = [0];
    private readonly List<int> _right = [0];

    public MergeableSegmentTrees(int universe)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(universe, 1);
        _universe = universe;
    }

    public int NodeCount => _count.Count;

    public int Make(int value, long copies = 1) => Insert(0, value, copies);

    public int Insert(int root, int value, long copies = 1)
    {
        if (value < 0 || value >= _universe) throw new ArgumentOutOfRangeException(nameof(value), "Value outside the universe.");
        return Insert(root, 0, _universe, value, copies);
    }

    public int Merge(int a, int b) => Merge(a, b, 0, _universe);

    public long Count(int root, int low, int high) => Count(root, 0, _universe, low, high);

    public long Total(int root) => _count[root];

    public (int Value, long Count) Mode(int root)
    {
        if (root == 0) throw new InvalidOperationException("Empty set.");
        return (_bestValue[root], _bestCount[root]);
    }

    public static List<(int Value, long Count)> SubtreeModes(IReadOnlyList<List<int>> adjacency, IReadOnlyList<int> colours, int root)
    {
        var tree = TreeTraversal.RootTree(adjacency, root);
        var forest = new MergeableSegmentTrees(Math.Max(1, colours.Max() + 1));
        var n = adjacency.Count;
        var handle = new int[n];
        var answer = new (int Value, long Count)[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            handle[v] = forest.Insert(handle[v], colours[v]);
            answer[v] = forest.Mode(handle[v]);
            var parent = tree.Parent[v];
            if (parent >= 0) handle[parent] = forest.Merge(handle[parent], handle[v]);
        }
        return [.. answer];
    }

    private void Pull(int v)
    {
        int l = _left[v], r = _right[v];
        _count[v] = _count[l] + _count[r];
        if (l != 0 && (r == 0 || _bestCount[l] >= _bestCount[r]))
        {
            _bestCount[v] = _bestCount[l];
            _bestValue[v] = _bestValue[l];
        }
        else
        {
            _bestCount[v] = _bestCount[r];
            _bestValue[v] = _bestValue[r];
        }
    }

    private int Insert(int node, int lo, int hi, int value, long copies)
    {
        if (node == 0)
        {
            _count.Add(0);
            _bestCount.Add(0);
            _bestValue.Add(lo);
            _left.Add(0);
            _right.Add(0);
            node = _count.Count - 1;
        }
        if (hi - lo == 1)
        {
            _count[node] += copies;
            _bestCount[node] = _count[node];
            _bestValue[node] = lo;
            return node;
        }
        var mid = (lo + hi) / 2;
        if (value < mid) _left[node] = Insert(_left[node], lo, mid, value, copies);
        else _right[node] = Insert(_right[node], mid, hi, value, copies);
        Pull(node);
        return node;
    }

    private int Merge(int a, int b, int lo, int hi)
    {
        if (a == 0) return b;
        if (b == 0) return a;
        if (hi - lo == 1)
        {
            _count[a] += _count[b];
            _bestCount[a] = _count[a];
            return a;
        }
        var mid = (lo + hi) / 2;
        var left = Merge(_left[a], _left[b], lo, mid);
        var right = Merge(_right[a], _right[b], mid, hi);
        _left[a] = left;
        _right[a] = right;
        Pull(a);
        return a;
    }

    private long Count(int node, int lo, int hi, int low, int high)
    {
        if (node == 0 || high <= lo || hi <= low) return 0;
        if (low <= lo && hi <= high) return _count[node];
        var mid = (lo + hi) / 2;
        return Count(_left[node], lo, mid, low, high) + Count(_right[node], mid, hi, low, high);
    }
}
