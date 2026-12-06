namespace ProblemSolving.Algorithms.Flows;

/// <summary>
/// Minimum-cost flow by successive shortest paths. Bellman–Ford sets the first potentials (negative edge costs are
/// allowed, negative cycles are not); every later shortest path uses Dijkstra on reduced costs.
/// </summary>
public sealed class MinCostFlow(int n)
{
    private const long Infinity = long.MaxValue / 4;
    private readonly List<int>[] _adjacency = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
    private readonly List<int> _to = [];
    private readonly List<long> _capacity = [];
    private readonly List<long> _flow = [];
    private readonly List<long> _cost = [];

    public int Size => _adjacency.Length;

    public int AddEdge(int from, int to, long capacity, long cost)
    {
        var id = _to.Count;
        _adjacency[from].Add(id);
        _to.Add(to);
        _capacity.Add(capacity);
        _flow.Add(0);
        _cost.Add(cost);
        _adjacency[to].Add(id + 1);
        _to.Add(from);
        _capacity.Add(0);
        _flow.Add(0);
        _cost.Add(-cost);
        return id;
    }

    public long Flow(int id) => _flow[id];

    /// <summary>Sends up to limit units from source to sink at minimum cost.</summary>
    public (long Flow, long Cost) Solve(int source, int sink, long limit = long.MaxValue)
    {
        var potential = new long[Size];
        var distance = new long[Size];
        Array.Fill(distance, Infinity);
        distance[source] = 0;
        for (var round = 0; round < Size; round++)
        {
            var changed = false;
            for (var v = 0; v < Size; v++)
            {
                if (distance[v] == Infinity) continue;
                foreach (var id in _adjacency[v])
                {
                    if (_capacity[id] - _flow[id] <= 0 || distance[v] + _cost[id] >= distance[_to[id]]) continue;
                    distance[_to[id]] = distance[v] + _cost[id];
                    changed = true;
                }
            }
            if (!changed) break;
        }
        for (var v = 0; v < Size; v++) potential[v] = distance[v] == Infinity ? 0 : distance[v];

        long totalFlow = 0, totalCost = 0;
        var parentEdge = new int[Size];
        while (totalFlow < limit)
        {
            Array.Fill(distance, Infinity);
            Array.Fill(parentEdge, -1);
            distance[source] = 0;
            var queue = new PriorityQueue<int, long>();
            queue.Enqueue(source, 0);
            while (queue.TryDequeue(out var v, out var d))
            {
                if (d != distance[v]) continue;
                foreach (var id in _adjacency[v])
                {
                    if (_capacity[id] - _flow[id] <= 0) continue;
                    var candidate = d + _cost[id] + potential[v] - potential[_to[id]];
                    if (candidate >= distance[_to[id]]) continue;
                    distance[_to[id]] = candidate;
                    parentEdge[_to[id]] = id;
                    queue.Enqueue(_to[id], candidate);
                }
            }
            if (distance[sink] == Infinity) break;
            for (var v = 0; v < Size; v++)
            {
                if (distance[v] != Infinity) potential[v] += distance[v];
            }
            var push = limit - totalFlow;
            for (var v = sink; v != source; v = _to[parentEdge[v] ^ 1]) push = Math.Min(push, _capacity[parentEdge[v]] - _flow[parentEdge[v]]);
            for (var v = sink; v != source; v = _to[parentEdge[v] ^ 1])
            {
                _flow[parentEdge[v]] += push;
                _flow[parentEdge[v] ^ 1] -= push;
            }
            totalFlow += push;
            totalCost += push * (potential[sink] - potential[source]);
        }
        return (totalFlow, totalCost);
    }

    /// <summary>Minimum-cost perfect assignment of n workers to n jobs (cost[i][j] = worker i on job j).</summary>
    public static long Assignment(long[][] cost)
    {
        var n = cost.Length;
        var f = new MinCostFlow(2 * n + 2);
        int source = 2 * n, sink = 2 * n + 1;
        for (var i = 0; i < n; i++)
        {
            f.AddEdge(source, i, 1, 0);
            f.AddEdge(n + i, sink, 1, 0);
            for (var j = 0; j < n; j++) f.AddEdge(i, n + j, 1, cost[i][j]);
        }
        return f.Solve(source, sink).Cost;
    }
}
