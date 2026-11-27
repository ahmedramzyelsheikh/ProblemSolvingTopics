using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class TreeDp
{
    public static long MaxWeightIndependentSet(IReadOnlyList<List<int>> adjacency, IReadOnlyList<long> weight)
    {
        var n = adjacency.Count;
        if (n == 0) return 0;
        if (weight.Count != n) throw new ArgumentException("One weight per vertex.", nameof(weight));
        var tree = TreeTraversal.RootTree(adjacency, 0);
        var take = new long[n];
        var skip = new long[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            take[v] = weight[v];
            foreach (var c in adjacency[v])
            {
                if (c == tree.Parent[v]) continue;
                take[v] += skip[c];
                skip[v] += Math.Max(take[c], skip[c]);
            }
        }
        return Math.Max(take[0], skip[0]);
    }

    public static int MaxMatching(IReadOnlyList<List<int>> adjacency)
    {
        var n = adjacency.Count;
        if (n == 0) return 0;
        var tree = TreeTraversal.RootTree(adjacency, 0);
        var free = new int[n];
        var matched = new int[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            var bestGain = -1;
            foreach (var c in adjacency[v])
            {
                if (c == tree.Parent[v]) continue;
                var childBest = Math.Max(free[c], matched[c]);
                free[v] += childBest;
                bestGain = Math.Max(bestGain, free[c] + 1 - childBest);
            }
            matched[v] = bestGain < 0 ? 0 : free[v] + bestGain;
        }
        return Math.Max(free[0], matched[0]);
    }

    public static int MinVertexCover(IReadOnlyList<List<int>> adjacency)
    {
        var n = adjacency.Count;
        if (n == 0) return 0;
        var tree = TreeTraversal.RootTree(adjacency, 0);
        var inside = Enumerable.Repeat(1, n).ToArray();
        var outside = new int[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            foreach (var c in adjacency[v])
            {
                if (c == tree.Parent[v]) continue;
                inside[v] += Math.Min(inside[c], outside[c]);
                outside[v] += inside[c];
            }
        }
        return Math.Min(inside[0], outside[0]);
    }

    public static long CountIndependentSets(IReadOnlyList<List<int>> adjacency, long mod)
    {
        var n = adjacency.Count;
        if (n == 0) return 1 % mod;
        var tree = TreeTraversal.RootTree(adjacency, 0);
        var take = Enumerable.Repeat(1 % mod, n).ToArray();
        var skip = Enumerable.Repeat(1 % mod, n).ToArray();
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            foreach (var c in adjacency[v])
            {
                if (c == tree.Parent[v]) continue;
                take[v] = take[v] * skip[c] % mod;
                skip[v] = skip[v] * ((take[c] + skip[c]) % mod) % mod;
            }
        }
        return (take[0] + skip[0]) % mod;
    }
}
