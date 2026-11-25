using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class ConvolutionTests
{
    [Fact]
    public void FftMatchesNaive()
    {
        Assert.Equal([4L, 13, 22, 15], Convolution.MultiplyFft([1, 2, 3], [4, 5]));
        Assert.Empty(Convolution.MultiplyFft([], [1]));
        var random = new Random(191);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var a = RandomArray(random, 1 + random.Next(300), 1000);
            var b = RandomArray(random, 1 + random.Next(300), 1000);
            Assert.Equal(Naive(a, b, long.MaxValue), Convolution.MultiplyFft(a, b));
        }
    }

    [Fact]
    public void NttMatchesNaive()
    {
        const long mod = Convolution.NttModulus;
        Assert.Equal([4L, 13, 22, 15], Convolution.MultiplyNtt([1, 2, 3], [4, 5]));
        var random = new Random(192);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var a = RandomArray(random, 1 + random.Next(300), mod);
            var b = RandomArray(random, 1 + random.Next(300), mod);
            Assert.Equal(Naive(a, b, mod), Convolution.MultiplyNtt(a, b));
        }
        var ones = Enumerable.Repeat(1L, 200_000).ToArray();
        var product = Convolution.MultiplyNtt(ones, ones);
        Assert.Equal(399_999, product.Length);
        Assert.Equal(200_000, product[199_999]);
        Assert.Equal(1, product[0]);
    }

    private static long[] RandomArray(Random random, int length, long bound) =>
        Enumerable.Range(0, length).Select(_ => random.NextInt64(bound)).ToArray();

    private static long[] Naive(long[] a, long[] b, long mod)
    {
        var c = new long[a.Length + b.Length - 1];
        for (var i = 0; i < a.Length; i++)
            for (var j = 0; j < b.Length; j++) c[i + j] = (long)((c[i + j] + (Int128)a[i] * b[j]) % mod);
        return c;
    }
}
