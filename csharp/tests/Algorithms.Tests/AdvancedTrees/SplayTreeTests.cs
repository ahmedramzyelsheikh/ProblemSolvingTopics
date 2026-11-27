using ProblemSolving.Algorithms.AdvancedTrees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class SplayTreeTests
{
    [Fact]
    public void BehavesLikeASortedSet()
    {
        var small = new SplayTree();
        foreach (var key in new long[] { 5, 1, 9, 3, 7 }) Assert.True(small.Add(key));
        Assert.False(small.Add(3));
        Assert.Equal(5, small.Kth(2));
        Assert.Equal(4, small.CountLess(8));
        Assert.Equal(7, small.LowerBound(6));
        Assert.Null(small.LowerBound(10));
        Assert.True(small.Remove(5));
        Assert.False(small.Contains(5));
        Assert.Throws<ArgumentOutOfRangeException>(() => small.Kth(4));
        var random = new Random(815);
        for (var iteration = 0; iteration < 60; iteration++)
        {
            var tree = new SplayTree();
            var plain = new SortedSet<long>();
            var range = 1 + random.Next(200);
            for (var step = 0; step < 500; step++)
            {
                long key = random.Next(range) - range / 2;
                switch (random.Next(6))
                {
                    case 0:
                    case 1:
                        Assert.Equal(plain.Add(key), tree.Add(key));
                        break;
                    case 2:
                        Assert.Equal(plain.Remove(key), tree.Remove(key));
                        break;
                    case 3:
                        Assert.Equal(plain.Contains(key), tree.Contains(key));
                        break;
                    case 4:
                        Assert.Equal(plain.Count(x => x < key), tree.CountLess(key));
                        var bound = plain.GetViewBetween(key, long.MaxValue);
                        Assert.Equal(bound.Count == 0 ? null : bound.Min, tree.LowerBound(key));
                        break;
                    default:
                        if (plain.Count > 0)
                        {
                            var k = random.Next(plain.Count);
                            Assert.Equal(plain.ElementAt(k), tree.Kth(k));
                        }
                        break;
                }
                Assert.Equal(plain.Count, tree.Count);
            }
        }
        var sorted = new SplayTree();
        for (long key = 0; key < 100000; key++) sorted.Add(key);
        for (long key = 0; key < 100000; key += 7) Assert.True(sorted.Contains(key));
    }
}
