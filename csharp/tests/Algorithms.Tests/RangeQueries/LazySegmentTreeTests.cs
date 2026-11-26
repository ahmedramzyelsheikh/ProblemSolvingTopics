using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class LazySegmentTreeTests
{
    [Fact]
    public void RangeAddAndAssignMatchBruteForce()
    {
        var tree = new LazySegmentTree([1L, 2, 3, 4, 5]);
        tree.RangeAdd(1, 4, 10);
        Assert.Equal(45, tree.Sum(0, 5));
        tree.RangeAssign(2, 5, 7);
        Assert.Equal(1 + 12 + 21, tree.Sum(0, 5));
        Assert.Equal(1, tree.Min(0, 5));
        Assert.Equal(12, tree.Max(1, 3));
        Assert.Throws<ArgumentOutOfRangeException>(() => tree.Sum(2, 2));
        var random = new Random(707);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(21) - 10).ToArray();
            var t = new LazySegmentTree(a);
            for (var step = 0; step < 200; step++)
            {
                var l = random.Next(n);
                var r = l + 1 + random.Next(n - l);
                long v = random.Next(21) - 10;
                if (random.Next(2) == 0)
                {
                    t.RangeAdd(l, r, v);
                    for (var k = l; k < r; k++) a[k] += v;
                }
                else
                {
                    t.RangeAssign(l, r, v);
                    for (var k = l; k < r; k++) a[k] = v;
                }
                l = random.Next(n);
                r = l + 1 + random.Next(n - l);
                var summary = t.Query(l, r);
                Assert.Equal(a[l..r].Sum(), summary.Sum);
                Assert.Equal(a[l..r].Min(), summary.Min);
                Assert.Equal(a[l..r].Max(), summary.Max);
            }
        }
    }
}
