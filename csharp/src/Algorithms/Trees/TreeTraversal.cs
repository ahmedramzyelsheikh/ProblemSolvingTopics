namespace ProblemSolving.Algorithms.Trees;

public sealed record RootedTree(int[] Parent, int[] Depth, int[] SubtreeSize, int[] Preorder);

public sealed class BinaryTree(int[] left, int[] right, int root)
{
    public int[] Left { get; } = left;
    public int[] Right { get; } = right;
    public int Root { get; } = root;
}

public static class TreeTraversal
{
    public static List<int>[] AdjacencyFromEdges(int n, IEnumerable<(int U, int V)> edges)
    {
        var adjacency = new List<int>[n];
        for (var i = 0; i < n; i++) adjacency[i] = [];
        foreach (var (u, v) in edges)
        {
            adjacency[u].Add(v);
            adjacency[v].Add(u);
        }
        return adjacency;
    }

    public static RootedTree RootTree(IReadOnlyList<List<int>> adjacency, int root)
    {
        var n = adjacency.Count;
        var parent = Enumerable.Repeat(-1, n).ToArray();
        var depth = new int[n];
        var size = Enumerable.Repeat(1, n).ToArray();
        var preorder = new List<int>(n);
        var pending = new Stack<int>();
        pending.Push(root);
        while (pending.Count > 0)
        {
            var u = pending.Pop();
            preorder.Add(u);
            if (preorder.Count > n) throw new ArgumentException("The graph has a cycle.");
            var neighbours = adjacency[u];
            for (var i = neighbours.Count - 1; i >= 0; i--)
            {
                var v = neighbours[i];
                if (v == parent[u]) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                pending.Push(v);
            }
        }
        if (preorder.Count != n) throw new ArgumentException("The graph is not connected.");
        for (var i = n - 1; i > 0; i--) size[parent[preorder[i]]] += size[preorder[i]];
        return new RootedTree(parent, depth, size, [.. preorder]);
    }

    public static List<List<int>> LevelOrder(IReadOnlyList<List<int>> adjacency, int root)
    {
        var levels = new List<List<int>>();
        var parent = Enumerable.Repeat(-1, adjacency.Count).ToArray();
        var pending = new Queue<(int Node, int Level)>();
        pending.Enqueue((root, 0));
        while (pending.Count > 0)
        {
            var (u, level) = pending.Dequeue();
            if (level == levels.Count) levels.Add([]);
            levels[level].Add(u);
            foreach (var v in adjacency[u])
            {
                if (v == parent[u]) continue;
                parent[v] = u;
                pending.Enqueue((v, level + 1));
            }
        }
        return levels;
    }

    public static List<int> Preorder(BinaryTree tree)
    {
        var order = new List<int>();
        var pending = new Stack<int>();
        if (tree.Root >= 0) pending.Push(tree.Root);
        while (pending.Count > 0)
        {
            var u = pending.Pop();
            order.Add(u);
            if (tree.Right[u] >= 0) pending.Push(tree.Right[u]);
            if (tree.Left[u] >= 0) pending.Push(tree.Left[u]);
        }
        return order;
    }

    public static List<int> Inorder(BinaryTree tree)
    {
        var order = new List<int>();
        var pending = new Stack<int>();
        var u = tree.Root;
        while (u >= 0 || pending.Count > 0)
        {
            while (u >= 0)
            {
                pending.Push(u);
                u = tree.Left[u];
            }
            u = pending.Pop();
            order.Add(u);
            u = tree.Right[u];
        }
        return order;
    }

    public static List<int> Postorder(BinaryTree tree)
    {
        var order = new List<int>();
        var pending = new Stack<int>();
        if (tree.Root >= 0) pending.Push(tree.Root);
        while (pending.Count > 0)
        {
            var u = pending.Pop();
            order.Add(u);
            if (tree.Left[u] >= 0) pending.Push(tree.Left[u]);
            if (tree.Right[u] >= 0) pending.Push(tree.Right[u]);
        }
        order.Reverse();
        return order;
    }

    public static BinaryTree BuildFromPreorderInorder(IReadOnlyList<int> pre, IReadOnlyList<int> inorder)
    {
        var n = pre.Count;
        if (inorder.Count != n) throw new ArgumentException("Traversals have different lengths.");
        var left = Enumerable.Repeat(-1, n).ToArray();
        var right = Enumerable.Repeat(-1, n).ToArray();
        var path = new Stack<int>();
        if (n > 0) path.Push(pre[0]);
        var j = 0;
        for (var i = 1; i < n; i++)
        {
            var node = pre[i];
            var top = path.Peek();
            if (top != inorder[j])
            {
                left[top] = node;
            }
            else
            {
                while (path.Count > 0 && path.Peek() == inorder[j])
                {
                    top = path.Pop();
                    j++;
                }
                right[top] = node;
            }
            path.Push(node);
        }
        return new BinaryTree(left, right, n == 0 ? -1 : pre[0]);
    }
}
