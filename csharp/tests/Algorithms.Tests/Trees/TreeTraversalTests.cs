using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class TreeTraversalTests
{
    [Fact]
    public void RootingMatchesDistances()
    {
        var adjacency = TreeTraversal.AdjacencyFromEdges(6, [(0, 1), (0, 2), (1, 3), (1, 4), (2, 5)]);
        var tree = TreeTraversal.RootTree(adjacency, 0);
        Assert.Equal([-1, 0, 0, 1, 1, 2], tree.Parent);
        Assert.Equal([0, 1, 1, 2, 2, 2], tree.Depth);
        Assert.Equal([6, 3, 2, 1, 1, 1], tree.SubtreeSize);
        Assert.Equal([0, 1, 3, 4, 2, 5], tree.Preorder);
        var levels = TreeTraversal.LevelOrder(adjacency, 0);
        Assert.Equal([[0], [1, 2], [3, 4, 5]], levels);
        Assert.Throws<ArgumentException>(() => TreeTraversal.RootTree(TreeTraversal.AdjacencyFromEdges(3, [(0, 1)]), 0));
        Assert.Throws<ArgumentException>(() => TreeTraversal.RootTree(TreeTraversal.AdjacencyFromEdges(3, [(0, 1), (1, 2), (2, 0)]), 0));
        var random = new Random(401);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(40);
            var adj = TreeTraversal.AdjacencyFromEdges(n, TreeTestSupport.RandomTreeEdges(n, random));
            var root = random.Next(n);
            var rooted = TreeTraversal.RootTree(adj, root);
            var d = TreeTestSupport.AllPairsDistances(adj);
            for (var v = 0; v < n; v++)
            {
                Assert.Equal(d[root, v], rooted.Depth[v]);
                var size = Enumerable.Range(0, n).Count(u => d[root, u] == d[root, v] + d[v, u]);
                Assert.Equal(size, rooted.SubtreeSize[v]);
            }
            var lv = TreeTraversal.LevelOrder(adj, root);
            for (var level = 0; level < lv.Count; level++)
                foreach (var v in lv[level]) Assert.Equal(level, d[root, v]);
        }
    }

    [Fact]
    public void BinaryTraversalsAndReconstruction()
    {
        var tree = new BinaryTree([1, 3, -1, -1, -1], [2, 4, -1, -1, -1], 0);
        Assert.Equal([0, 1, 3, 4, 2], TreeTraversal.Preorder(tree));
        Assert.Equal([3, 1, 4, 0, 2], TreeTraversal.Inorder(tree));
        Assert.Equal([3, 4, 1, 2, 0], TreeTraversal.Postorder(tree));
        var random = new Random(402);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = random.Next(30);
            var left = Enumerable.Repeat(-1, n).ToArray();
            var right = Enumerable.Repeat(-1, n).ToArray();
            var label = Enumerable.Range(0, n).OrderBy(_ => random.Next()).ToArray();
            for (var i = 1; i < n; i++)
            {
                var u = label[0];
                while (true)
                {
                    var side = random.Next(2) == 0 ? left : right;
                    if (side[u] < 0)
                    {
                        side[u] = label[i];
                        break;
                    }
                    u = side[u];
                }
            }
            var randomTree = new BinaryTree(left, right, n == 0 ? -1 : label[0]);
            var pre = new List<int>();
            var inorder = new List<int>();
            var post = new List<int>();
            void Walk(int u)
            {
                if (u < 0) return;
                pre.Add(u);
                Walk(left[u]);
                inorder.Add(u);
                Walk(right[u]);
                post.Add(u);
            }
            Walk(randomTree.Root);
            Assert.Equal(pre, TreeTraversal.Preorder(randomTree));
            Assert.Equal(inorder, TreeTraversal.Inorder(randomTree));
            Assert.Equal(post, TreeTraversal.Postorder(randomTree));
            var rebuilt = TreeTraversal.BuildFromPreorderInorder(pre, inorder);
            Assert.Equal(randomTree.Root, rebuilt.Root);
            Assert.Equal(left, rebuilt.Left);
            Assert.Equal(right, rebuilt.Right);
        }
    }
}
