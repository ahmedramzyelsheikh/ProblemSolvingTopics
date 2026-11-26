using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class BinarySearchTreeTests
{
    [Fact]
    public void OperationsMatchSortedSet()
    {
        var bst = new BinarySearchTree();
        foreach (var key in new long[] { 50, 30, 70, 20, 40, 60, 80 }) Assert.True(bst.Insert(key));
        Assert.False(bst.Insert(40));
        Assert.Equal(3, bst.Height());
        Assert.True(bst.Contains(60));
        Assert.Equal(50, bst.LowerBound(45));
        Assert.Null(bst.LowerBound(81));
        Assert.True(bst.Remove(50));
        Assert.Equal([20L, 30, 40, 60, 70, 80], bst.SortedKeys());
        Assert.False(bst.Remove(50));
        var chain = new BinarySearchTree();
        for (long key = 1; key <= 1000; key++) chain.Insert(key);
        Assert.Equal(1000, chain.Height());
        var random = new Random(411);
        var tree = new BinarySearchTree();
        var reference = new SortedSet<long>();
        for (var step = 0; step < 20000; step++)
        {
            long key = random.Next(500);
            switch (random.Next(4))
            {
                case 0:
                case 1:
                    Assert.Equal(reference.Add(key), tree.Insert(key));
                    break;
                case 2:
                    Assert.Equal(reference.Remove(key), tree.Remove(key));
                    break;
                default:
                    Assert.Equal(reference.Contains(key), tree.Contains(key));
                    var view = reference.GetViewBetween(key, long.MaxValue);
                    Assert.Equal(view.Count == 0 ? null : view.Min, tree.LowerBound(key));
                    break;
            }
            Assert.Equal(reference.Count, tree.Count);
        }
        Assert.Equal(reference.ToList(), tree.SortedKeys());
    }

    [Fact]
    public void Validation()
    {
        var tree = new BinaryTree([1, -1, -1], [2, -1, -1], 0);
        Assert.True(BinarySearchTree.IsValid(tree, [5, 3, 8]));
        Assert.False(BinarySearchTree.IsValid(tree, [5, 6, 8]));
        Assert.False(BinarySearchTree.IsValid(tree, [5, 3, 5]));
        var deep = new BinaryTree([1, -1, -1, -1], [-1, 2, -1, -1], 0);
        Assert.False(BinarySearchTree.IsValid(deep, [10, 5, 12, 0]));
    }
}
