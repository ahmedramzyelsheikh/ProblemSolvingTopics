using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

internal static class TreeFixtures
{
    public static List<int>[] RandomTree(int n, Random random, bool pathLike = false)
    {
        var label = Enumerable.Range(0, n).ToArray();
        random.Shuffle(label);
        var adjacency = new List<int>[n];
        for (var v = 0; v < n; v++) adjacency[v] = [];
        for (var v = 1; v < n; v++)
        {
            var p = pathLike ? v - 1 - random.Next(Math.Min(v, 2)) : random.Next(v);
            adjacency[label[v]].Add(label[p]);
            adjacency[label[p]].Add(label[v]);
        }
        foreach (var list in adjacency)
        {
            var copy = list.ToArray();
            random.Shuffle(copy);
            list.Clear();
            list.AddRange(copy);
        }
        return adjacency;
    }

    public static List<int> Path(RootedTree tree, int u, int v)
    {
        var left = new List<int>();
        var right = new List<int>();
        while (u != v)
        {
            if (tree.Depth[u] >= tree.Depth[v])
            {
                left.Add(u);
                u = tree.Parent[u];
            }
            else
            {
                right.Add(v);
                v = tree.Parent[v];
            }
        }
        left.Add(u);
        right.Reverse();
        left.AddRange(right);
        return left;
    }

    public static bool InSubtree(RootedTree tree, int v, int x)
    {
        while (x != -1 && x != v) x = tree.Parent[x];
        return x == v;
    }
}
