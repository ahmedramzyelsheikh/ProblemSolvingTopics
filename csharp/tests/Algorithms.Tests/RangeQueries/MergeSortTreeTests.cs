using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class MergeSortTreeTests
{
    [Fact]
    public void CountsAndKthElements()
    {
        var tree = new MergeSortTree([5L, 1, 4, 1, 9, 2]);
        Assert.Equal(3, tree.CountLess(0, 6, 4));
        Assert.Equal(3, tree.CountIn(1, 5, 1, 5));
        Assert.Equal(4, tree.Kth(1, 5, 2));
        Assert.Throws<ArgumentOutOfRangeException>(() => tree.Kth(0, 2, 2));
        var random = new Random(729);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(50);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(30) - 10).ToArray();
            var t = new MergeSortTree(a);
            for (var q = 0; q < 100; q++)
            {
                var l = random.Next(n);
                var r = l + 1 + random.Next(n - l);
                var part = a[l..r].Order().ToArray();
                long x = random.Next(40) - 15;
                Assert.Equal(part.Count(y => y < x), t.CountLess(l, r, x));
                var k = random.Next(part.Length);
                Assert.Equal(part[k], t.Kth(l, r, k));
            }
        }
    }
}
