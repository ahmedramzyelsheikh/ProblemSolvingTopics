using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class PrefixSumsTests
{
    [Fact]
    public void OneDimensionalRangeSums()
    {
        var prefix = new PrefixSum([3, 2, 4, 5, 1, 1, 5, 3]);
        Assert.Equal(12, prefix.Sum(1, 4));
        Assert.Equal(24, prefix.Sum(0, 7));
        Assert.Equal(1, prefix.Sum(5, 5));
        Assert.Throws<ArgumentOutOfRangeException>(() => prefix.Sum(4, 3));
        Assert.Throws<ArgumentOutOfRangeException>(() => prefix.Sum(0, 8));
        var random = new Random(10);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var b = new long[random.Next(1, 31)];
            for (var i = 0; i < b.Length; i++) b[i] = random.Next(-100, 101);
            var p = new PrefixSum(b);
            for (var l = 0; l < b.Length; l++)
            {
                long sum = 0;
                for (var r = l; r < b.Length; r++)
                {
                    sum += b[r];
                    Assert.Equal(sum, p.Sum(l, r));
                }
            }
        }
    }

    [Fact]
    public void TwoDimensionalRectangleSums()
    {
        var prefix = new PrefixSum2D(new long[,] { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } });
        Assert.Equal(45, prefix.Sum(0, 0, 2, 2));
        Assert.Equal(28, prefix.Sum(1, 1, 2, 2));
        Assert.Equal(16, prefix.Sum(0, 1, 1, 2));
        Assert.Throws<ArgumentOutOfRangeException>(() => prefix.Sum(0, 0, 3, 0));
        var random = new Random(11);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            int rows = random.Next(1, 8), cols = random.Next(1, 8);
            var g = new long[rows, cols];
            for (var r = 0; r < rows; r++)
                for (var c = 0; c < cols; c++)
                    g[r, c] = random.Next(-10, 11);
            var p = new PrefixSum2D(g);
            for (var r1 = 0; r1 < rows; r1++)
                for (var c1 = 0; c1 < cols; c1++)
                    for (var r2 = r1; r2 < rows; r2++)
                        for (var c2 = c1; c2 < cols; c2++)
                        {
                            long sum = 0;
                            for (var r = r1; r <= r2; r++)
                                for (var c = c1; c <= c2; c++)
                                    sum += g[r, c];
                            Assert.Equal(sum, p.Sum(r1, c1, r2, c2));
                        }
        }
    }

    [Fact]
    public void DifferenceArrayAppliesRangeAdditions()
    {
        Assert.Equal([5L, 7, 2, 1, -1], DifferenceArrays.ApplyRangeAdds(5, [new(1, 3, 2), new(0, 1, 5), new(3, 4, -1)]));
        Assert.Throws<ArgumentOutOfRangeException>(() => DifferenceArrays.ApplyRangeAdds(3, [new(1, 3, 1)]));
        var random = new Random(12);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = random.Next(1, 21);
            var updates = new List<RangeAdd>();
            var expected = new long[n];
            for (var u = random.Next(10); u > 0; u--)
            {
                var left = random.Next(n);
                var right = random.Next(left, n);
                long delta = random.Next(-10, 11);
                updates.Add(new RangeAdd(left, right, delta));
                for (var i = left; i <= right; i++) expected[i] += delta;
            }
            Assert.Equal(expected, DifferenceArrays.ApplyRangeAdds(n, updates));
        }
    }

    [Fact]
    public void TwoDimensionalDifferenceArrayAppliesRectangleAdditions()
    {
        var random = new Random(13);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            int rows = random.Next(1, 7), cols = random.Next(1, 7);
            var updates = new List<RectAdd>();
            var expected = new long[rows, cols];
            for (var u = random.Next(8); u > 0; u--)
            {
                var r1 = random.Next(rows);
                var r2 = random.Next(r1, rows);
                var c1 = random.Next(cols);
                var c2 = random.Next(c1, cols);
                long delta = random.Next(-5, 6);
                updates.Add(new RectAdd(r1, c1, r2, c2, delta));
                for (var r = r1; r <= r2; r++)
                    for (var c = c1; c <= c2; c++)
                        expected[r, c] += delta;
            }
            Assert.Equal(expected, DifferenceArrays.ApplyRectAdds(rows, cols, updates));
        }
    }

    [Fact]
    public void CountSubarraysWithSumAnySign()
    {
        Assert.Equal(2, DifferenceArrays.CountSubarraysWithSumAnySign([1, 1, 1], 2));
        Assert.Equal(2, DifferenceArrays.CountSubarraysWithSumAnySign([2, -1, 3, 5, -2], 7));
        Assert.Equal(6, DifferenceArrays.CountSubarraysWithSumAnySign([0, 0, 0], 0));
        var random = new Random(14);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = new long[random.Next(20)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(-3, 4);
            long target = random.Next(-4, 5);
            long expected = 0;
            for (var l = 0; l < a.Length; l++)
            {
                long sum = 0;
                for (var r = l; r < a.Length; r++)
                {
                    sum += a[r];
                    if (sum == target) expected++;
                }
            }
            Assert.Equal(expected, DifferenceArrays.CountSubarraysWithSumAnySign(a, target));
        }
    }
}
