using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class SegmentTreeBeatsTests
{
    [Fact]
    public void ChminChmaxAddMatchBruteForce()
    {
        var tree = new SegmentTreeBeats([5L, 1, 7, 3, 9]);
        tree.Chmin(0, 5, 6);
        Assert.Equal(5 + 1 + 6 + 3 + 6, tree.Sum(0, 5));
        tree.Chmax(1, 4, 4);
        Assert.Equal(5 + 4 + 6 + 4 + 6, tree.Sum(0, 5));
        tree.Add(0, 2, -10);
        Assert.Equal(-6, tree.Min(0, 5));
        Assert.Equal(6, tree.Max(0, 5));
        var random = new Random(728);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(50);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(41) - 20).ToArray();
            var t = new SegmentTreeBeats(a);
            for (var step = 0; step < 200; step++)
            {
                var l = random.Next(n);
                var r = l + 1 + random.Next(n - l);
                long x = random.Next(41) - 20;
                switch (random.Next(3))
                {
                    case 0:
                        t.Chmin(l, r, x);
                        for (var k = l; k < r; k++) a[k] = Math.Min(a[k], x);
                        break;
                    case 1:
                        t.Chmax(l, r, x);
                        for (var k = l; k < r; k++) a[k] = Math.Max(a[k], x);
                        break;
                    default:
                        t.Add(l, r, x / 4);
                        for (var k = l; k < r; k++) a[k] += x / 4;
                        break;
                }
                l = random.Next(n);
                r = l + 1 + random.Next(n - l);
                Assert.Equal(a[l..r].Sum(), t.Sum(l, r));
                Assert.Equal(a[l..r].Max(), t.Max(l, r));
                Assert.Equal(a[l..r].Min(), t.Min(l, r));
            }
        }
    }
}
