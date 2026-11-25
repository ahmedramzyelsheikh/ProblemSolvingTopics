using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class PrimalityTests
{
    [Fact]
    public void MillerRabinAgreesWithSieveAndKnownValues()
    {
        var sieve = Sieves.Eratosthenes(200_000);
        for (var n = 0; n <= 200_000; n++) Assert.Equal(sieve[n], Primality.IsPrime(n));
        Assert.True(Primality.IsPrime(1_000_000_007));
        Assert.True(Primality.IsPrime(999_999_999_999_999_989L));
        Assert.True(Primality.IsPrime(9_223_372_036_854_775_783L));
        Assert.False(Primality.IsPrime(long.MaxValue));
        Assert.False(Primality.IsPrime(3_215_031_751L));
        Assert.False(Primality.IsPrime(3_825_123_056_546_413_051L));
        var random = new Random(131);
        for (var iteration = 0; iteration < 3000; iteration++)
        {
            var n = random.NextInt64(1_000_000_000_000L);
            Assert.Equal(Sieves.IsPrimeTrial(n), Primality.IsPrime(n));
        }
    }

    [Fact]
    public void PollardRhoFactorises64BitNumbers()
    {
        Assert.Empty(Primality.FactorizeLarge(1));
        Assert.Equal([new PrimePower(998_244_353L, 1), new PrimePower(1_000_000_007L, 1)], Primality.FactorizeLarge(1_000_000_007L * 998_244_353L));
        Assert.Equal([new PrimePower(2_147_483_647L, 2)], Primality.FactorizeLarge(4_611_686_014_132_420_609L));
        Assert.Equal([new PrimePower(2, 62)], Primality.FactorizeLarge(1L << 62));
        var random = new Random(132);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = random.NextInt64(1, 1_000_000_000_000L);
            Assert.Equal(Factorization.Factorize(n), Primality.FactorizeLarge(n));
        }
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var n = random.NextInt64(1, long.MaxValue / 2);
            long product = 1;
            foreach (var (p, e) in Primality.FactorizeLarge(n))
            {
                Assert.True(Primality.IsPrime(p));
                for (var k = 0; k < e; k++) product *= p;
            }
            Assert.Equal(n, product);
        }
    }
}
