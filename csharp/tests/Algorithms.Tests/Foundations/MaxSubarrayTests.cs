using ProblemSolving.Algorithms.Foundations;

namespace ProblemSolving.Algorithms.Tests.Foundations;

public class MaxSubarrayTests
{
    [Fact]
    public void ClassicExample()
    {
        long[] a = [-2, 1, -3, 4, -1, 2, 1, -5, 4];
        Assert.Equal(6, MaxSubarray.Cubic(a));
        Assert.Equal(6, MaxSubarray.Quadratic(a));
        Assert.Equal(6, MaxSubarray.DivideAndConquer(a));
        Assert.Equal(6, MaxSubarray.Kadane(a));
        Assert.Equal(new SubarrayResult(6, 3, 6), MaxSubarray.KadaneRange(a));
    }

    [Fact]
    public void AllNegativePicksTheLargestElement()
    {
        long[] a = [-8, -3, -6, -2, -5, -4];
        Assert.Equal(-2, MaxSubarray.Kadane(a));
        Assert.Equal(-2, MaxSubarray.DivideAndConquer(a));
        Assert.Equal(new SubarrayResult(-2, 3, 3), MaxSubarray.KadaneRange(a));
    }

    [Fact]
    public void LargeSumsNeed64Bits()
    {
        var a = Enumerable.Repeat(1_000_000_000L, 200_000).ToArray();
        Assert.Equal(200_000_000_000_000L, MaxSubarray.Kadane(a));
    }

    [Fact]
    public void EmptyInputIsRejected()
    {
        Assert.Throws<ArgumentException>(() => MaxSubarray.Kadane([]));
    }

    [Fact]
    public void AllAlgorithmsAgreeOnRandomArrays()
    {
        var random = new Random(2026);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var a = new long[random.Next(1, 31)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(-20, 21);
            var expected = MaxSubarray.Cubic(a);
            Assert.Equal(expected, MaxSubarray.Quadratic(a));
            Assert.Equal(expected, MaxSubarray.DivideAndConquer(a));
            Assert.Equal(expected, MaxSubarray.Kadane(a));
            var range = MaxSubarray.KadaneRange(a);
            Assert.Equal(expected, range.Sum);
            Assert.Equal(expected, a[range.Left..(range.Right + 1)].Sum());
        }
    }
}
