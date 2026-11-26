namespace ProblemSolving.Algorithms.Graphs;

public static class TopologicalSort
{
    public static List<int>? Kahn(IReadOnlyList<List<int>> dag)
    {
        var degree = GraphBuilder.InDegrees(dag);
        var ready = new Queue<int>();
        for (var v = 0; v < dag.Count; v++)
            if (degree[v] == 0) ready.Enqueue(v);
        var order = new List<int>();
        while (ready.Count > 0)
        {
            var u = ready.Dequeue();
            order.Add(u);
            foreach (var v in dag[u])
                if (--degree[v] == 0) ready.Enqueue(v);
        }
        return order.Count == dag.Count ? order : null;
    }

    public static List<int>? Smallest(IReadOnlyList<List<int>> dag)
    {
        var degree = GraphBuilder.InDegrees(dag);
        var ready = new PriorityQueue<int, int>();
        for (var v = 0; v < dag.Count; v++)
            if (degree[v] == 0) ready.Enqueue(v, v);
        var order = new List<int>();
        while (ready.Count > 0)
        {
            var u = ready.Dequeue();
            order.Add(u);
            foreach (var v in dag[u])
                if (--degree[v] == 0) ready.Enqueue(v, v);
        }
        return order.Count == dag.Count ? order : null;
    }

    public static List<int>? ByDfs(IReadOnlyList<List<int>> dag)
    {
        var n = dag.Count;
        var state = new int[n];
        var next = new int[n];
        var postorder = new List<int>();
        var path = new List<int>();
        for (var root = 0; root < n; root++)
        {
            if (state[root] != 0) continue;
            state[root] = 1;
            path.Add(root);
            while (path.Count > 0)
            {
                var u = path[^1];
                if (next[u] < dag[u].Count)
                {
                    var v = dag[u][next[u]++];
                    if (state[v] == 1) return null;
                    if (state[v] == 0)
                    {
                        state[v] = 1;
                        path.Add(v);
                    }
                }
                else
                {
                    state[u] = 2;
                    postorder.Add(u);
                    path.RemoveAt(path.Count - 1);
                }
            }
        }
        postorder.Reverse();
        return postorder;
    }
}
