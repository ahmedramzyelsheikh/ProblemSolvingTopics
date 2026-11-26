namespace ProblemSolving.Algorithms.GraphAlgorithms;

public static class EulerPath
{
    public static List<int>? Find(int n, IReadOnlyList<(int U, int V)> edges, bool directed, int start = -1)
    {
        var incident = new List<(int To, int Id)>[n];
        for (var i = 0; i < n; i++) incident[i] = [];
        var outDegree = new int[n];
        var inDegree = new int[n];
        for (var id = 0; id < edges.Count; id++)
        {
            var (u, v) = edges[id];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new ArgumentOutOfRangeException(nameof(edges), "Vertex out of range.");
            incident[u].Add((v, id));
            outDegree[u]++;
            inDegree[v]++;
            if (!directed) incident[v].Add((u, id));
        }
        int first = -1, odd = 0, plus = 0, minus = 0;
        for (var v = 0; v < n; v++)
        {
            if (directed)
            {
                var balance = outDegree[v] - inDegree[v];
                if (balance == 1)
                {
                    plus++;
                    first = v;
                }
                else if (balance == -1) minus++;
                else if (balance != 0) return null;
            }
            else if ((outDegree[v] + inDegree[v]) % 2 == 1)
            {
                odd++;
                if (first == -1) first = v;
            }
        }
        var valid = directed ? (plus == 0 && minus == 0) || (plus == 1 && minus == 1) : odd == 0 || odd == 2;
        if (!valid) return null;
        for (var v = 0; v < n && first == -1; v++)
            if (incident[v].Count > 0) first = v;
        if (start != -1)
        {
            if (start < 0 || start >= n) throw new ArgumentOutOfRangeException(nameof(start), "Vertex out of range.");
            var balanced = directed ? plus == 0 : odd == 0;
            var oddStart = (outDegree[start] + inDegree[start]) % 2 == 1;
            var allowed = balanced ? edges.Count == 0 || incident[start].Count > 0 : directed ? start == first : oddStart;
            if (!allowed) return null;
            first = start;
        }
        if (edges.Count == 0) return n == 0 ? [] : [first == -1 ? 0 : first];
        var usedEdge = new bool[edges.Count];
        var next = new int[n];
        var stack = new Stack<int>();
        stack.Push(first);
        var path = new List<int>();
        while (stack.Count > 0)
        {
            var u = stack.Peek();
            while (next[u] < incident[u].Count && usedEdge[incident[u][next[u]].Id]) next[u]++;
            if (next[u] == incident[u].Count)
            {
                path.Add(stack.Pop());
                continue;
            }
            var (to, edge) = incident[u][next[u]++];
            usedEdge[edge] = true;
            stack.Push(to);
        }
        if (path.Count != edges.Count + 1) return null;
        path.Reverse();
        return path;
    }
}
