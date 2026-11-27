using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed record VirtualTree(int[] Vertices, int[] Parent);

public sealed class VirtualTreeBuilder(IReadOnlyList<List<int>> adjacency, int root)
{
    private readonly EulerTour _tour = EulerTour.Build(adjacency, root);
    private readonly BinaryLifting _lifting = new(adjacency, root);

    public VirtualTree Build(IEnumerable<int> keys)
    {
        var sorted = keys.Distinct().OrderBy(v => _tour.Tin[v]).ToList();
        if (sorted.Count == 0) return new VirtualTree([], []);
        var count = sorted.Count;
        for (var i = 0; i + 1 < count; i++) sorted.Add(_lifting.Lca(sorted[i], sorted[i + 1]));
        var vertices = sorted.Distinct().OrderBy(v => _tour.Tin[v]).ToArray();
        var parent = Enumerable.Repeat(-1, vertices.Length).ToArray();
        var stack = new List<int>();
        for (var i = 0; i < vertices.Length; i++)
        {
            while (stack.Count > 0 && !IsAncestor(vertices[stack[^1]], vertices[i])) stack.RemoveAt(stack.Count - 1);
            if (stack.Count > 0) parent[i] = stack[^1];
            stack.Add(i);
        }
        return new VirtualTree(vertices, parent);
    }

    public long SteinerEdges(IEnumerable<int> keys)
    {
        var tree = Build(keys);
        long edges = 0;
        for (var i = 0; i < tree.Vertices.Length; i++)
            if (tree.Parent[i] >= 0) edges += _lifting.Depth(tree.Vertices[i]) - _lifting.Depth(tree.Vertices[tree.Parent[i]]);
        return edges;
    }

    private bool IsAncestor(int a, int v) => _tour.Tin[a] <= _tour.Tin[v] && _tour.Tout[v] <= _tour.Tout[a];
}
