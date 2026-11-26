namespace ProblemSolving.Algorithms.Trees;

public sealed class DisjointSetUnion
{
    private readonly int[] _parent;
    private readonly int[] _size;

    public DisjointSetUnion(int n)
    {
        _parent = Enumerable.Range(0, n).ToArray();
        _size = Enumerable.Repeat(1, n).ToArray();
        Components = n;
    }

    public int Components { get; private set; }

    public int Find(int x)
    {
        var root = x;
        while (_parent[root] != root) root = _parent[root];
        while (_parent[x] != root)
        {
            var next = _parent[x];
            _parent[x] = root;
            x = next;
        }
        return root;
    }

    public bool Unite(int a, int b)
    {
        a = Find(a);
        b = Find(b);
        if (a == b) return false;
        if (_size[a] < _size[b]) (a, b) = (b, a);
        _parent[b] = a;
        _size[a] += _size[b];
        Components--;
        return true;
    }

    public bool Same(int a, int b) => Find(a) == Find(b);

    public int Size(int x) => _size[Find(x)];
}
