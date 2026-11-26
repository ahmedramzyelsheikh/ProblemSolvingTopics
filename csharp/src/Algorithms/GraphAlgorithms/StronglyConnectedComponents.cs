namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed record Condensation(int Count, int[] Component, List<int>[] Dag);

public static class StronglyConnectedComponents
{
    public static Condensation Tarjan(IReadOnlyList<List<int>> graph)
    {
        var n = graph.Count;
        var index = Enumerable.Repeat(-1, n).ToArray();
        var low = new int[n];
        var onStack = new bool[n];
        var component = Enumerable.Repeat(-1, n).ToArray();
        var stack = new Stack<int>();
        var call = new List<(int Vertex, int Next)>();
        int timer = 0, found = 0;
        for (var root = 0; root < n; root++)
        {
            if (index[root] != -1) continue;
            call.Add((root, 0));
            while (call.Count > 0)
            {
                var (u, next) = call[^1];
                if (next == 0 && index[u] == -1)
                {
                    index[u] = low[u] = timer++;
                    stack.Push(u);
                    onStack[u] = true;
                }
                if (next < graph[u].Count)
                {
                    call[^1] = (u, next + 1);
                    var v = graph[u][next];
                    if (index[v] == -1) call.Add((v, 0));
                    else if (onStack[v]) low[u] = Math.Min(low[u], index[v]);
                    continue;
                }
                if (low[u] == index[u])
                {
                    while (true)
                    {
                        var w = stack.Pop();
                        onStack[w] = false;
                        component[w] = found;
                        if (w == u) break;
                    }
                    found++;
                }
                call.RemoveAt(call.Count - 1);
                if (call.Count > 0)
                {
                    var parent = call[^1].Vertex;
                    low[parent] = Math.Min(low[parent], low[u]);
                }
            }
        }
        for (var v = 0; v < n; v++) component[v] = found - 1 - component[v];
        return Build(graph, component, found);
    }

    public static Condensation Kosaraju(IReadOnlyList<List<int>> graph)
    {
        var n = graph.Count;
        var reverse = new List<int>[n];
        for (var i = 0; i < n; i++) reverse[i] = [];
        for (var u = 0; u < n; u++)
            foreach (var v in graph[u]) reverse[v].Add(u);
        var seen = new bool[n];
        var finish = new List<int>();
        var path = new List<(int Vertex, int Next)>();
        for (var root = 0; root < n; root++)
        {
            if (seen[root]) continue;
            seen[root] = true;
            path.Add((root, 0));
            while (path.Count > 0)
            {
                var (u, next) = path[^1];
                if (next < graph[u].Count)
                {
                    path[^1] = (u, next + 1);
                    var v = graph[u][next];
                    if (seen[v]) continue;
                    seen[v] = true;
                    path.Add((v, 0));
                }
                else
                {
                    finish.Add(u);
                    path.RemoveAt(path.Count - 1);
                }
            }
        }
        var component = Enumerable.Repeat(-1, n).ToArray();
        var count = 0;
        var stack = new Stack<int>();
        for (var i = finish.Count - 1; i >= 0; i--)
        {
            if (component[finish[i]] != -1) continue;
            component[finish[i]] = count;
            stack.Push(finish[i]);
            while (stack.Count > 0)
            {
                var u = stack.Pop();
                foreach (var v in reverse[u])
                {
                    if (component[v] != -1) continue;
                    component[v] = count;
                    stack.Push(v);
                }
            }
            count++;
        }
        return Build(graph, component, count);
    }

    private static Condensation Build(IReadOnlyList<List<int>> graph, int[] component, int count)
    {
        var dag = new SortedSet<int>[count];
        for (var c = 0; c < count; c++) dag[c] = [];
        for (var u = 0; u < graph.Count; u++)
            foreach (var v in graph[u])
                if (component[u] != component[v]) dag[component[u]].Add(component[v]);
        return new Condensation(count, component, dag.Select(s => s.ToList()).ToArray());
    }
}
