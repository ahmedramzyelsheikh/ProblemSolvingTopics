using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.AdvancedTrees;

public static class SmallToLarge
{
    public static int[] SubtreeDistinctCounts(IReadOnlyList<List<int>> adjacency, IReadOnlyList<int> colours, int root)
    {
        var n = adjacency.Count;
        var tree = TreeTraversal.RootTree(adjacency, root);
        var sets = new HashSet<int>[n];
        for (var v = 0; v < n; v++) sets[v] = [];
        var answer = new int[n];
        for (var i = n - 1; i >= 0; i--)
        {
            var v = tree.Preorder[i];
            sets[v].Add(colours[v]);
            answer[v] = sets[v].Count;
            var p = tree.Parent[v];
            if (p < 0) continue;
            if (sets[p].Count < sets[v].Count) (sets[p], sets[v]) = (sets[v], sets[p]);
            sets[p].UnionWith(sets[v]);
            sets[v] = [];
        }
        return answer;
    }

    public static long[] SubtreeModeSums(IReadOnlyList<List<int>> adjacency, IReadOnlyList<int> colours, int root)
    {
        var n = adjacency.Count;
        var tree = TreeTraversal.RootTree(adjacency, root);
        var sorted = colours.Distinct().Order().ToArray();
        var ids = colours.Select(c => Array.BinarySearch(sorted, c)).ToArray();
        var tin = new int[n];
        for (var i = 0; i < n; i++) tin[tree.Preorder[i]] = i;
        var heavy = Enumerable.Repeat(-1, n).ToArray();
        for (var v = 0; v < n; v++)
            foreach (var c in adjacency[v])
                if (c != tree.Parent[v] && (heavy[v] < 0 || tree.SubtreeSize[c] > tree.SubtreeSize[heavy[v]])) heavy[v] = c;
        var count = new int[sorted.Length];
        long bestCount = 0, bestSum = 0;
        void AddVertex(int v)
        {
            long c = ++count[ids[v]];
            if (c > bestCount)
            {
                bestCount = c;
                bestSum = colours[v];
            }
            else if (c == bestCount)
            {
                bestSum += colours[v];
            }
        }
        var answer = new long[n];
        var stack = new Stack<(int V, bool Keep, int Stage)>();
        stack.Push((root, true, 0));
        while (stack.Count > 0)
        {
            var (v, keep, stage) = stack.Pop();
            if (stage == 0)
            {
                stack.Push((v, keep, 1));
                foreach (var c in adjacency[v])
                    if (c != tree.Parent[v] && c != heavy[v]) stack.Push((c, false, 0));
            }
            else if (stage == 1)
            {
                stack.Push((v, keep, 2));
                if (heavy[v] >= 0) stack.Push((heavy[v], true, 0));
            }
            else
            {
                AddVertex(v);
                foreach (var c in adjacency[v])
                {
                    if (c == tree.Parent[v] || c == heavy[v]) continue;
                    for (var i = tin[c]; i < tin[c] + tree.SubtreeSize[c]; i++) AddVertex(tree.Preorder[i]);
                }
                answer[v] = bestSum;
                if (!keep)
                {
                    for (var i = tin[v]; i < tin[v] + tree.SubtreeSize[v]; i++) count[ids[tree.Preorder[i]]]--;
                    bestCount = 0;
                    bestSum = 0;
                }
            }
        }
        return answer;
    }
}
