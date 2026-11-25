using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class TotientTests
{
    [Fact]
    public void EulersTotient()
    {
        Assert.Equal(1, Totient.Phi(1));
        Assert.Equal(12, Totient.Phi(36));
        Assert.Equal(1_000_000_006L, Totient.Phi(1_000_000_007L));
        var table = Totient.PhiUpTo(1500);
        for (var n = 1; n <= 1500; n++)
        {
            var coprime = Enumerable.Range(1, n).Count(k => Gcd.Of(k, n) == 1);
            Assert.Equal(coprime, Totient.Phi(n));
            Assert.Equal(coprime, table[n]);
            Assert.Equal(Enumerable.Range(1, n).Sum(k => Gcd.Of(k, n)), Totient.GcdSum(n));
        }
        for (long a = 1; a < 50; a++)
            for (long n = 2; n < 50; n++)
                if (Gcd.Of(a, n) == 1) Assert.Equal(1, ModularArithmetic.ModPow(a, Totient.Phi(n), n));
    }
}
