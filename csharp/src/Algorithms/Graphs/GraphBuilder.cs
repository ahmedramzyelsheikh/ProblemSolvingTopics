namespace ProblemSolving.Algorithms.Graphs;

public static class GraphBuilder
{
    public static List<int>[] FromEdges(int n, IEnumerable<(int U, int V)> edges, bool directed)
    {
        var graph = new List<int>[n];
        for (var i = 0; i < n; i++) graph[i] = [];
        foreach (var (u, v) in edges)
        {
            CheckVertex(n, u);
            CheckVertex(n, v);
            graph[u].Add(v);
            if (!directed) graph[v].Add(u);
        }
        return graph;
    }

    public static int[,] AdjacencyMatrix(int n, IEnumerable<(int U, int V)> edges, bool directed)
    {
        var matrix = new int[n, n];
        foreach (var (u, v) in edges)
        {
            CheckVertex(n, u);
            CheckVertex(n, v);
            matrix[u, v]++;
            if (!directed && u != v) matrix[v, u]++;
        }
        return matrix;
    }

    public static int[] InDegrees(IReadOnlyList<List<int>> graph)
    {
        var degree = new int[graph.Count];
        foreach (var neighbours in graph)
            foreach (var v in neighbours) degree[v]++;
        return degree;
    }

    internal static void CheckVertex(int n, int v)
    {
        if (v < 0 || v >= n) throw new ArgumentOutOfRangeException(nameof(v), "Vertex out of range.");
    }
}

public sealed class CompressedGraph
{
    private readonly int[] _start;
    private readonly int[] _target;

    public CompressedGraph(int n, IReadOnlyList<(int U, int V)> edges, bool directed)
    {
        _start = new int[n + 1];
        foreach (var (u, v) in edges)
        {
            GraphBuilder.CheckVertex(n, u);
            GraphBuilder.CheckVertex(n, v);
            _start[u + 1]++;
            if (!directed) _start[v + 1]++;
        }
        for (var i = 1; i <= n; i++) _start[i] += _start[i - 1];
        _target = new int[_start[n]];
        var fill = _start[..n];
        foreach (var (u, v) in edges)
        {
            _target[fill[u]++] = v;
            if (!directed) _target[fill[v]++] = u;
        }
    }

    public int VertexCount => _start.Length - 1;

    public ReadOnlySpan<int> Neighbours(int v) => _target.AsSpan(_start[v], _start[v + 1] - _start[v]);
}
