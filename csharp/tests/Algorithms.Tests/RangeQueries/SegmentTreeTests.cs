using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class SegmentTreeTests
{
    [Fact]
    public void PointUpdatesQueriesAndMaxRight()
    {
        var sums = new SegmentTree<long>([5L, 3, 7, 1], 0, (x, y) => x + y);
        Assert.Equal(16, sums.Query(0, 4));
        sums.Set(2, 0);
        Assert.Equal(3, sums.Query(1, 3));
        Assert.Equal(3, sums.MaxRight(0, s => s <= 8));
        var random = new Random(706);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(20)).ToArray();
            var mins = new SegmentTree<long>(a, long.MaxValue, Math.Min);
            var s = new SegmentTree<long>(a, 0, (x, y) => x + y);
            for (var step = 0; step < 200; step++)
            {
                var i = random.Next(n);
                long v = random.Next(20);
                mins.Set(i, v);
                s.Set(i, v);
                a[i] = v;
                var l = random.Next(n + 1);
                var r = l + random.Next(n - l + 1);
                Assert.Equal(a[l..r].Sum(), s.Query(l, r));
                Assert.Equal(l == r ? long.MaxValue : a[l..r].Min(), mins.Query(l, r));
                Assert.Equal(v, s.Get(i));
                long limit = random.Next(100);
                var expected = l;
                long running = 0;
                while (expected < n && running + a[expected] <= limit) running += a[expected++];
                Assert.Equal(expected, s.MaxRight(l, x => x <= limit));
            }
        }
    }
}
