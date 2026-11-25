using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class FactorizationTests
{
    [Fact]
    public void FactorizationAndDivisorFunctions()
    {
        Assert.Equal([new PrimePower(2, 3), new PrimePower(3, 2), new PrimePower(5, 1)], Factorization.Factorize(360));
        Assert.Empty(Factorization.Factorize(1));
        Assert.Equal([new PrimePower(999_999_999_989L, 1)], Factorization.Factorize(999_999_999_989L));
        Assert.Equal(24, Factorization.CountDivisors(Factorization.Factorize(360)));
        Assert.Equal(1170, Factorization.SumDivisors(Factorization.Factorize(360)));
        Assert.Equal([1L, 2, 3, 4, 6, 9, 12, 18, 36], Factorization.Divisors(36));
        var sieve = Sieves.Linear(5000);
        var counts = Factorization.DivisorCountsUpTo(5000);
        for (var n = 1; n <= 5000; n++)
        {
            var factors = Factorization.Factorize(n);
            Assert.Equal(factors, Factorization.FactorizeWithSpf(n, sieve.SmallestPrimeFactor));
            var divisors = Factorization.Divisors(n);
            Assert.Equal(divisors.Count, Factorization.CountDivisors(factors));
            Assert.Equal(divisors.Count, counts[n]);
            Assert.Equal(divisors.Sum(), Factorization.SumDivisors(factors));
            Assert.Equal(n, factors.Aggregate(1L, (product, f) => product * (long)Math.Pow(f.Prime, f.Exponent)));
        }
    }
}
