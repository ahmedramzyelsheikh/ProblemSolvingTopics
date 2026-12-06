namespace ProblemSolving.Algorithms.Flows;

/// <summary>
/// A directed network stored as paired residual edges: edge id and id ^ 1 are each other's reverse.
/// Forward edges have even ids and are returned by AddEdge.
/// </summary>
public sealed class FlowNetwork(int n)
{
    private readonly List<int>[] _adjacency = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
    private readonly List<int> _to = [];
    private readonly List<long> _capacity = [];
    private readonly List<long> _flow = [];

    public int Size => _adjacency.Length;

    public int EdgeCount => _to.Count;

    public int AddEdge(int from, int to, long capacity)
    {
        var id = _to.Count;
        _adjacency[from].Add(id);
        _to.Add(to);
        _capacity.Add(capacity);
        _flow.Add(0);
        _adjacency[to].Add(id + 1);
        _to.Add(from);
        _capacity.Add(0);
        _flow.Add(0);
        return id;
    }

    public IReadOnlyList<int> Out(int v) => _adjacency[v];

    public int From(int id) => _to[id ^ 1];

    public int To(int id) => _to[id];

    public long Flow(int id) => _flow[id];

    public long Capacity(int id) => _capacity[id];

    public long Residual(int id) => _capacity[id] - _flow[id];

    public void Push(int id, long amount)
    {
        _flow[id] += amount;
        _flow[id ^ 1] -= amount;
    }

    public void ResetFlow()
    {
        for (var i = 0; i < _flow.Count; i++) _flow[i] = 0;
    }
}
