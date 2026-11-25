using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class SievesTests
{
    [Fact]
    public void PrimalityAndSievesAgree()
    {
        var isPrime = Sieves.Eratosthenes(10000);
        var linear = Sieves.Linear(10000);
        for (var n = 0; n <= 10000; n++)
        {
            Assert.Equal(Sieves.IsPrimeTrial(n), isPrime[n]);
            if (n < 2) continue;
            var p = linear.SmallestPrimeFactor[n];
            Assert.Equal(Sieves.IsPrimeTrial(n), p == n);
            Assert.Equal(0, n % p);
            Assert.True(Sieves.IsPrimeTrial(p));
        }
        Assert.Equal([2, 3, 5, 7, 11, 13, 17, 19, 23, 29], Sieves.PrimesUpTo(30));
        Assert.Equal(78498, Sieves.PrimesUpTo(1_000_000).Count);
        Assert.Equal(Sieves.PrimesUpTo(10000), linear.Primes);
        Assert.True(Sieves.IsPrimeTrial(1_000_000_007));
        Assert.False(Sieves.IsPrimeTrial(3_000_000_021));
    }

    [Fact]
    public void SegmentedSieve()
    {
        Assert.Equal([11L, 13, 17, 19, 23, 29], Sieves.Segmented(10, 30));
        Assert.Empty(Sieves.Segmented(0, 1));
        Assert.Equal([2L], Sieves.Segmented(2, 2));
        const long low = 1_000_000_000_000L;
        var primes = Sieves.Segmented(low, low + 1000).ToHashSet();
        for (var x = low; x <= low + 1000; x++) Assert.Equal(Sieves.IsPrimeTrial(x), primes.Contains(x));
    }
}
