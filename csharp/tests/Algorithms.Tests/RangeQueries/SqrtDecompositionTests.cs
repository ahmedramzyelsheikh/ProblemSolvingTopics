using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class SqrtDecompositionTests
{
    [Fact]
    public void RangeAddSumAndMin()
    {
        var blocks = new SqrtDecomposition([4L, 1, 7, 3, 8, 2, 6, 5, 9], 3);
        Assert.Equal(3, blocks.BlockSize);
        blocks.RangeAdd(2, 7, 10);
        Assert.Equal(95, blocks.RangeSum(0, 9));
        Assert.Equal(5, blocks.RangeMin(2, 9));
        var random = new Random(708);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(21) - 10).ToArray();
            var s = new SqrtDecomposition(a, 1 + random.Next(9));
            for (var step = 0; step < 200; step++)
            {
                var l = random.Next(n + 1);
                var r = l + random.Next(n - l + 1);
                long d = random.Next(21) - 10;
                s.RangeAdd(l, r, d);
                for (var k = l; k < r; k++) a[k] += d;
                l = random.Next(n);
                r = l + 1 + random.Next(n - l);
                Assert.Equal(a[l..r].Sum(), s.RangeSum(l, r));
                Assert.Equal(a[l..r].Min(), s.RangeMin(l, r));
            }
        }
    }
}
