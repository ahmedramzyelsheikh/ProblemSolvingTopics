using ProblemSolving.Algorithms.Mathematics;
using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class BinomialTests
{
    private const long Mod = 1_000_000_007;

    [Fact]
    public void ChooseModuloAPrime()
    {
        var binomial = new Binomial(1_000_000, Mod);
        Assert.Equal(10, binomial.Choose(5, 2));
        Assert.Equal(0, binomial.Choose(5, 7));
        Assert.Equal(0, binomial.Choose(5, -1));
        Assert.Equal(996_692_777, binomial.Choose(1_000_000, 500_000));
        Assert.Equal(20, binomial.Arrangements(5, 2));
        Assert.Equal(4, binomial.StarsAndBars(3, 2));
        Assert.Equal(1, binomial.StarsAndBars(0, 0));
        Assert.Equal(0, binomial.StarsAndBars(5, 0));
        var pascal = Binomial.PascalTriangle(62);
        for (var n = 0; n <= 62; n++)
            for (var k = 0; k <= n; k++) Assert.Equal(pascal[n][k] % Mod, binomial.Choose(n, k));
        Assert.Equal(465428353255261088L, pascal[62][31]);
        Assert.Throws<ArgumentOutOfRangeException>(() => Binomial.PascalTriangle(63));
    }

    [Fact]
    public void LucasMatchesPascal()
    {
        var pascal = Binomial.PascalTriangle(60);
        foreach (var p in new long[] { 2, 3, 5, 7, 13 })
            for (var n = 0; n <= 60; n++)
                for (var k = 0; k <= n; k++) Assert.Equal(pascal[n][k] % p, Binomial.Lucas(n, k, p));
        Assert.Equal(1_000_000_000_000_000_000L % 7, Binomial.Lucas(1_000_000_000_000_000_000L, 1, 7));
        Assert.Equal(0, Binomial.Lucas(10, 3, 2));
        Assert.Equal(1, Binomial.Lucas(7, 3, 2));
        var random = new Random(161);
        const long prime = 1009;
        for (var iteration = 0; iteration < 200; iteration++)
        {
            long n = random.Next(3000);
            long k = random.Next((int)n + 1);
            long numerator = 1;
            long denominator = 1;
            for (long i = 0; i < k; i++) numerator = numerator * ((n - i) % prime) % prime;
            for (long i = 1; i <= k; i++) denominator = denominator * (i % prime) % prime;
            if (denominator != 0)
                Assert.Equal(numerator * ModularArithmetic.ModInversePrime(denominator, prime) % prime, Binomial.Lucas(n, k, prime));
        }
    }
}
