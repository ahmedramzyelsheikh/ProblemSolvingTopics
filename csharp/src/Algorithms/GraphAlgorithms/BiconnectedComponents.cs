namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record VertexComponents(int Count, int[] Id);

public static class BiconnectedComponents
{
    public static VertexComponents TwoEdgeConnected(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var isBridge = new bool[edges.Count];
        foreach (var id in Bridges.Find(n, edges).Bridges) isBridge[id] = true;
        var graph = Bridges.Incidence(n, edges);
        var componentId = Enumerable.Repeat(-1, n).ToArray();
        var count = 0;
        var stack = new Stack<int>();
        for (var s = 0; s < n; s++)
        {
            if (componentId[s] != -1) continue;
            componentId[s] = count;
            stack.Push(s);
            while (stack.Count > 0)
            {
                var u = stack.Pop();
                foreach (var (v, id) in graph[u])
                {
                    if (isBridge[id] || componentId[v] != -1) continue;
                    componentId[v] = count;
                    stack.Push(v);
                }
            }
            count++;
        }
        return new VertexComponents(count, componentId);
    }

    public static List<List<int>> Blocks(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var graph = Bridges.Incidence(n, edges);
        var tin = Enumerable.Repeat(-1, n).ToArray();
        var low = new int[n];
        var parentEdge = Enumerable.Repeat(-1, n).ToArray();
        var next = new int[n];
        var used = new bool[edges.Count];
        var edgeStack = new Stack<int>();
        var blocks = new List<List<int>>();
        for (var id = 0; id < edges.Count; id++)
        {
            if (edges[id].U != edges[id].V) continue;
            blocks.Add([id]);
            used[id] = true;
        }
        var timer = 0;
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (tin[root] != -1) continue;
            tin[root] = low[root] = timer++;
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] < graph[u].Count)
                {
                    var (v, id) = graph[u][next[u]++];
                    if (id == parentEdge[u] || used[id]) continue;
                    used[id] = true;
                    edgeStack.Push(id);
                    if (tin[v] != -1)
                    {
                        low[u] = Math.Min(low[u], tin[v]);
                        continue;
                    }
                    parentEdge[v] = id;
                    tin[v] = low[v] = timer++;
                    path.Add(v);
                    continue;
                }
                path.RemoveAt(path.Count - 1);
                if (path.Count == 0) continue;
                var p = path[^1];
                low[p] = Math.Min(low[p], low[u]);
                if (low[u] < tin[p]) continue;
                var block = new List<int>();
                while (true)
                {
                    var id = edgeStack.Pop();
                    block.Add(id);
                    if (id == parentEdge[u]) break;
                }
                block.Sort();
                blocks.Add(block);
            }
        }
        return blocks;
    }
}
