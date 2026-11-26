namespace ProblemSolving.Algorithms.Graphs;

public sealed record DfsResult(int[] Parent, int[] Tin, int[] Tout, List<int> Preorder, List<int> Postorder);

public sealed record Components(int Count, int[] Id);

public static class DepthFirstSearch
{
    public static DfsResult Run(IReadOnlyList<List<int>> graph)
    {
        var n = graph.Count;
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var tin = Enumerable.Repeat(-1, n).ToArray();
        var tout = Enumerable.Repeat(-1, n).ToArray();
        var preorder = new List<int>();
        var postorder = new List<int>();
        var next = new int[n];
        var timer = 0;
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (tin[root] != -1) continue;
            tin[root] = timer++;
            preorder.Add(root);
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] < graph[u].Count)
                {
                    var v = graph[u][next[u]++];
                    if (tin[v] != -1) continue;
                    parent[v] = u;
                    tin[v] = timer++;
                    preorder.Add(v);
                    path.Add(v);
                }
                else
                {
                    tout[u] = timer++;
                    postorder.Add(u);
                    path.RemoveAt(path.Count - 1);
                }
            }
        }
        return new DfsResult(parent, tin, tout, preorder, postorder);
    }

    public static Components ConnectedComponents(IReadOnlyList<List<int>> undirected)
    {
        var n = undirected.Count;
        var id = Enumerable.Repeat(-1, n).ToArray();
        var count = 0;
        var stack = new Stack<int>();
        for (var s = 0; s < n; s++)
        {
            if (id[s] != -1) continue;
            id[s] = count;
            stack.Push(s);
            while (stack.Count > 0)
            {
                var u = stack.Pop();
                foreach (var v in undirected[u])
                {
                    if (id[v] != -1) continue;
                    id[v] = count;
                    stack.Push(v);
                }
            }
            count++;
        }
        return new Components(count, id);
    }
}
