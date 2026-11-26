namespace ProblemSolving.Algorithms.Trees;

public sealed class EulerTour
{
    private EulerTour(int[] tin, int[] tout, int[] order)
    {
        Tin = tin;
        Tout = tout;
        Order = order;
    }

    public int[] Tin { get; }
    public int[] Tout { get; }
    public int[] Order { get; }

    public static EulerTour Build(IReadOnlyList<List<int>> adjacency, int root)
    {
        var tree = TreeTraversal.RootTree(adjacency, root);
        var n = adjacency.Count;
        var tin = new int[n];
        var tout = new int[n];
        for (var i = 0; i < n; i++) tin[tree.Preorder[i]] = i;
        for (var v = 0; v < n; v++) tout[v] = tin[v] + tree.SubtreeSize[v] - 1;
        return new EulerTour(tin, tout, tree.Preorder);
    }

    public bool IsAncestor(int ancestor, int v) => Tin[ancestor] <= Tin[v] && Tout[v] <= Tout[ancestor];

    public long[] SubtreeSums(IReadOnlyList<long> value)
    {
        var n = Order.Length;
        var prefix = new long[n + 1];
        for (var i = 0; i < n; i++) prefix[i + 1] = prefix[i] + value[Order[i]];
        var sums = new long[n];
        for (var v = 0; v < n; v++) sums[v] = prefix[Tout[v] + 1] - prefix[Tin[v]];
        return sums;
    }

    public static List<int> Walk(IReadOnlyList<List<int>> adjacency, int root)
    {
        var n = adjacency.Count;
        var walk = new List<int>(2 * n - 1) { root };
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var nextChild = new int[n];
        var path = new List<int> { root };
        while (path.Count > 0)
        {
            var u = path[^1];
            var neighbours = adjacency[u];
            while (nextChild[u] < neighbours.Count && neighbours[nextChild[u]] == parent[u]) nextChild[u]++;
            if (nextChild[u] == neighbours.Count)
            {
                path.RemoveAt(path.Count - 1);
                if (path.Count > 0) walk.Add(path[^1]);
                continue;
            }
            var v = neighbours[nextChild[u]++];
            parent[v] = u;
            path.Add(v);
            walk.Add(v);
        }
        return walk;
    }
}
