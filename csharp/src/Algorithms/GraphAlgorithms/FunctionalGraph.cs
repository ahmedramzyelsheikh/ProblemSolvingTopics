namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed class FunctionalGraph
{
    private readonly int[] _next;
    private readonly int[] _cycle;
    private readonly int[] _position;
    private readonly int[] _distance;
    private readonly int[] _entry;
    private readonly List<int> _lengths = [];
    private readonly int[] _tin;
    private readonly int[] _tout;

    public FunctionalGraph(IReadOnlyList<int> next)
    {
        var n = next.Count;
        if (next.Any(x => x < 0 || x >= n)) throw new ArgumentOutOfRangeException(nameof(next), "Successor out of range.");
        _next = [.. next];
        _cycle = Enumerable.Repeat(-1, n).ToArray();
        _position = Enumerable.Repeat(-1, n).ToArray();
        _distance = new int[n];
        _entry = Enumerable.Repeat(-1, n).ToArray();
        var state = new int[n];
        for (var s = 0; s < n; s++)
        {
            if (state[s] != 0) continue;
            var walk = new List<int>();
            var v = s;
            while (state[v] == 0)
            {
                state[v] = 1;
                walk.Add(v);
                v = _next[v];
            }
            if (state[v] == 1)
            {
                var id = _lengths.Count;
                var length = 0;
                var x = v;
                do
                {
                    _cycle[x] = id;
                    _position[x] = length++;
                    _entry[x] = x;
                    x = _next[x];
                } while (x != v);
                _lengths.Add(length);
            }
            foreach (var w in walk) state[w] = 2;
        }
        var children = new List<int>[n];
        for (var i = 0; i < n; i++) children[i] = [];
        for (var v = 0; v < n; v++)
            if (_position[v] == -1) children[_next[v]].Add(v);
        _tin = new int[n];
        _tout = new int[n];
        var timer = 0;
        var stack = new List<(int Vertex, int Index)>();
        for (var root = 0; root < n; root++)
        {
            if (_position[root] == -1) continue;
            _tin[root] = timer++;
            stack.Add((root, 0));
            while (stack.Count > 0)
            {
                var (u, index) = stack[^1];
                if (index < children[u].Count)
                {
                    stack[^1] = (u, index + 1);
                    var c = children[u][index];
                    _distance[c] = _distance[u] + 1;
                    _entry[c] = _entry[u];
                    _cycle[c] = _cycle[u];
                    _tin[c] = timer++;
                    stack.Add((c, 0));
                }
                else
                {
                    _tout[u] = timer++;
                    stack.RemoveAt(stack.Count - 1);
                }
            }
        }
    }

    public int CycleCount => _lengths.Count;
    public int Successor(int v) => _next[v];
    public int CycleId(int v) => _cycle[v];
    public int CycleLength(int v) => _lengths[_cycle[v]];
    public bool OnCycle(int v) => _position[v] != -1;
    public int DistanceToCycle(int v) => _distance[v];
    public int CycleEntry(int v) => _entry[v];

    public long? Steps(int from, int to)
    {
        if (_cycle[from] != _cycle[to]) return null;
        if (OnCycle(to))
        {
            var length = CycleLength(to);
            var entryPosition = _position[_entry[from]];
            return _distance[from] + ((_position[to] - entryPosition) % length + length) % length;
        }
        if (_tin[to] <= _tin[from] && _tout[from] <= _tout[to]) return _distance[from] - _distance[to];
        return null;
    }
}
