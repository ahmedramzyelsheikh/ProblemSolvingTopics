using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public static class Rerooting
{
    public static T[] Reroot<T>(IReadOnlyList<List<int>> adjacency, T identity, Func<T, T, T> merge, Func<T, int, int, T> addEdge, Func<T, int, T> addVertex)
    {
        var n = adjacency.Count;
        if (n == 0) return [];
        var tree = TreeTraversal.RootTree(adjacency, 0);
        var down = new T[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            var acc = identity;
            foreach (var c in adjacency[v])
                if (c != tree.Parent[v]) acc = merge(acc, addEdge(down[c], c, v));
            down[v] = addVertex(acc, v);
        }
        var up = new T[n];
        var answer = new T[n];
        foreach (var v in tree.Preorder)
        {
            var neighbours = adjacency[v];
            var parts = new T[neighbours.Count];
            for (var i = 0; i < neighbours.Count; i++)
            {
                var c = neighbours[i];
                parts[i] = c == tree.Parent[v] ? up[v] : addEdge(down[c], c, v);
            }
            var suffix = new T[parts.Length + 1];
            suffix[parts.Length] = identity;
            for (var i = parts.Length - 1; i >= 0; i--) suffix[i] = merge(parts[i], suffix[i + 1]);
            answer[v] = addVertex(suffix[0], v);
            var prefix = identity;
            for (var i = 0; i < parts.Length; i++)
            {
                var c = neighbours[i];
                if (c != tree.Parent[v]) up[c] = addEdge(addVertex(merge(prefix, suffix[i + 1]), v), v, c);
                prefix = merge(prefix, parts[i]);
            }
        }
        return answer;
    }

    public static long[] SumOfDistances(IReadOnlyList<List<int>> adjacency) =>
        Reroot<(long Count, long Sum)>(
            adjacency, (0, 0),
            (a, b) => (a.Count + b.Count, a.Sum + b.Sum),
            (child, _, _) => (child.Count, child.Sum + child.Count),
            (acc, _) => (acc.Count + 1, acc.Sum))
        .Select(item => item.Sum).ToArray();

    public static int[] FarthestDistances(IReadOnlyList<List<int>> adjacency) =>
        Reroot(adjacency, 0, Math.Max, (height, _, _) => height + 1, (acc, _) => acc);
}
