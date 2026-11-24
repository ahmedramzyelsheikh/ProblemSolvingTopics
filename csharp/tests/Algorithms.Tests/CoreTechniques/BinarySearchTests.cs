using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class BinarySearchTests
{
    private static int ReferenceLowerBound(long[] a, long x)
    {
        var i = 0;
        while (i < a.Length && a[i] < x) i++;
        return i;
    }

    private static int ReferenceUpperBound(long[] a, long x)
    {
        var i = 0;
        while (i < a.Length && a[i] <= x) i++;
        return i;
    }

    [Fact]
    public void LowerAndUpperBoundMatchALinearScan()
    {
        var random = new Random(3);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var a = new long[random.Next(30)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(15);
            Array.Sort(a);
            for (long x = -1; x <= 16; x++)
            {
                Assert.Equal(ReferenceLowerBound(a, x), BinarySearch.LowerBound(a, x));
                Assert.Equal(ReferenceUpperBound(a, x), BinarySearch.UpperBound(a, x));
            }
        }
    }

    [Fact]
    public void LowerBoundExampleFromTheTrace()
    {
        long[] a = [1, 3, 3, 5, 7, 7, 9, 11];
        Assert.Equal(4, BinarySearch.LowerBound(a, 7));
        Assert.Equal(6, BinarySearch.UpperBound(a, 7));
        Assert.Equal(a.Length, BinarySearch.LowerBound(a, 12));
        Assert.Equal(0, BinarySearch.LowerBound(a, 0));
    }

    [Fact]
    public void FirstTrueAndLastTrueFindTheBoundary()
    {
        for (long boundary = -20; boundary <= 20; boundary++)
        {
            var b = boundary;
            Assert.Equal(Math.Clamp(b, -10, 11), BinarySearch.FirstTrue(-10, 10, x => x >= b));
            Assert.Equal(Math.Clamp(b, -11, 10), BinarySearch.LastTrue(-10, 10, x => x <= b));
        }
    }

    [Fact]
    public void FirstTrueWorksOnTheFull64BitRange()
    {
        Assert.Equal(123, BinarySearch.FirstTrue(long.MinValue, long.MaxValue - 1, x => x >= 123));
        Assert.Equal(long.MinValue, BinarySearch.FirstTrue(long.MinValue, long.MaxValue - 1, _ => true));
    }

    [Fact]
    public void IntegerSquareRoot()
    {
        Assert.Equal(0, BinarySearch.IntegerSqrt(0));
        Assert.Equal(3, BinarySearch.IntegerSqrt(15));
        Assert.Equal(4, BinarySearch.IntegerSqrt(16));
        Assert.Equal(1_000_000_000, BinarySearch.IntegerSqrt(1_000_000_000_000_000_000L));
        Assert.Equal(3_037_000_499L, BinarySearch.IntegerSqrt(long.MaxValue));
        for (long n = 0; n < 5000; n++)
        {
            var r = BinarySearch.IntegerSqrt(n);
            Assert.True(r * r <= n && (r + 1) * (r + 1) > n);
        }
    }

    [Fact]
    public void BisectionOnRealNumbers()
    {
        Assert.True(Math.Abs(BinarySearch.Bisect(0, 2, x => x * x >= 2) - Math.Sqrt(2)) < 1e-12);
        Assert.True(Math.Abs(BinarySearch.Bisect(-10, 10, x => x * x * x >= -27) + 3) < 1e-12);
    }

    [Fact]
    public void FactoryMachines()
    {
        Assert.Equal(8, BinarySearch.FactoryMachines([3, 2, 5], 7));
        Assert.Equal(1_000_000_000, BinarySearch.FactoryMachines([1], 1_000_000_000));
        Assert.Equal(1_000_000_000_000_000_000L, BinarySearch.FactoryMachines([1_000_000_000], 1_000_000_000));
        var random = new Random(21);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var machines = new long[random.Next(1, 5)];
            for (var i = 0; i < machines.Length; i++) machines[i] = random.Next(1, 7);
            long products = random.Next(1, 21);
            long time = 0;
            while (machines.Sum(t => time / t) < products) time++;
            Assert.Equal(time, BinarySearch.FactoryMachines(machines, products));
        }
    }
}
