using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class FenwickTreeTests
{
    [Fact]
    public void PointUpdatesPrefixSumsAndLowerBound()
    {
        var tree = new FenwickTree([3L, 1, 4, 1, 5]);
        Assert.Equal(8, tree.PrefixSum(3));
        Assert.Equal(6, tree.RangeSum(1, 4));
        tree.Add(2, 10);
        Assert.Equal(14, tree.RangeSum(2, 3));
        Assert.Equal(1, tree.LowerBound(4));
        Assert.Equal(5, tree.LowerBound(100));
        Assert.Throws<ArgumentOutOfRangeException>(() => tree.Add(5, 1));
        var random = new Random(703);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(50);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(10)).ToArray();
            var f = new FenwickTree(a);
            for (var step = 0; step < 200; step++)
            {
                var i = random.Next(n);
                if (random.Next(2) == 0)
                {
                    long d = random.Next(10);
                    f.Add(i, d);
                    a[i] += d;
                }
                var l = random.Next(n + 1);
                var r = l + random.Next(n - l + 1);
                Assert.Equal(a[l..r].Sum(), f.RangeSum(l, r));
                long target = random.Next(200);
                var expected = 0;
                long prefix = 0;
                while (expected < n && prefix + a[expected] < target) prefix += a[expected++];
                if (target <= 0) expected = 0;
                Assert.Equal(expected, f.LowerBound(target));
            }
        }
    }

    [Fact]
    public void RangeUpdateRangeQuery()
    {
        var random = new Random(704);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(50);
            var a = new long[n];
            var f = new RangeFenwickTree(n);
            for (var step = 0; step < 200; step++)
            {
                var l = random.Next(n + 1);
                var r = l + random.Next(n - l + 1);
                if (random.Next(2) == 0)
                {
                    long d = random.Next(21) - 10;
                    f.RangeAdd(l, r, d);
                    for (var k = l; k < r; k++) a[k] += d;
                }
                l = random.Next(n + 1);
                r = l + random.Next(n - l + 1);
                Assert.Equal(a[l..r].Sum(), f.RangeSum(l, r));
                var i = random.Next(n);
                Assert.Equal(a[i], f.PointValue(i));
            }
        }
    }

    [Fact]
    public void TwoDimensionalRectangleSums()
    {
        var random = new Random(705);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var rows = 1 + random.Next(12);
            var cols = 1 + random.Next(12);
            var g = new long[rows, cols];
            var f = new FenwickTree2D(rows, cols);
            for (var step = 0; step < 200; step++)
            {
                var r = random.Next(rows);
                var c = random.Next(cols);
                long d = random.Next(9) - 4;
                f.Add(r, c, d);
                g[r, c] += d;
                var r1 = random.Next(rows + 1);
                var r2 = r1 + random.Next(rows - r1 + 1);
                var c1 = random.Next(cols + 1);
                var c2 = c1 + random.Next(cols - c1 + 1);
                long s = 0;
                for (var x = r1; x < r2; x++)
                    for (var y = c1; y < c2; y++) s += g[x, y];
                Assert.Equal(s, f.RectangleSum(r1, c1, r2, c2));
            }
        }
    }
}
