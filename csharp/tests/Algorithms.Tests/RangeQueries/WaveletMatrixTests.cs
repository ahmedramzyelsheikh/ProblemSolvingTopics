using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class WaveletMatrixTests
{
    [Fact]
    public void AccessRankKthAndCounts()
    {
        var wm = new WaveletMatrix([5L, 1, 4, 1, 9, 2, 6, 1]);
        Assert.Equal(9, wm.Access(4));
        Assert.Equal(3, wm.Rank(1, 8));
        Assert.Equal(2, wm.KthSmallest(0, 8, 3));
        Assert.Equal(3, wm.CountLess(2, 7, 5));
        Assert.Equal(4, wm.CountIn(0, 8, 2, 7));
        Assert.Throws<ArgumentException>(() => new WaveletMatrix([1L, -2]));
        var random = new Random(730);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var bound = 1 + random.Next(1000);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(bound)).ToArray();
            var w = new WaveletMatrix(a);
            for (var i = 0; i < n; i++) Assert.Equal(a[i], w.Access(i));
            for (var q = 0; q < 100; q++)
            {
                var l = random.Next(n);
                var r = l + 1 + random.Next(n - l);
                var part = a[l..r].Order().ToArray();
                var k = random.Next(part.Length);
                Assert.Equal(part[k], w.KthSmallest(l, r, k));
                long x = random.Next(bound + 5);
                Assert.Equal(part.Count(y => y < x), w.CountLess(l, r, x));
                long y2 = random.Next(bound + 5);
                Assert.Equal(a[..r].Count(v => v == y2), w.Rank(y2, r));
            }
        }
    }
}
