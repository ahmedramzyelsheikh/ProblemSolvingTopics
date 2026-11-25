using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class ModularArithmeticTests
{
    [Fact]
    public void BinaryExponentiationAndModularInverses()
    {
        const long mod = 1_000_000_007;
        Assert.Equal(1024, ModularArithmetic.ModPow(2, 10, mod));
        Assert.Equal(0, ModularArithmetic.ModPow(2, 0, 1));
        Assert.Equal(6, ModularArithmetic.ModPow(-2, 3, 7));
        Assert.Equal(ModularArithmetic.ModPow(3, 1_000_000_000_000_000_000L % (mod - 1), mod), ModularArithmetic.ModPow(3, 1_000_000_000_000_000_000L, mod));
        for (long b = 0; b < 20; b++)
            for (long e = 0; e < 20; e++)
            {
                long expected = 1 % 13;
                for (var k = 0; k < e; k++) expected = expected * b % 13;
                Assert.Equal(expected, ModularArithmetic.ModPow(b, e, 13));
            }
        Assert.Equal(4, ModularArithmetic.ModInverse(3, 11));
        Assert.Null(ModularArithmetic.ModInverse(6, 9));
        for (long m = 1; m <= 60; m++)
            for (long a = 0; a < m; a++)
            {
                var inverse = ModularArithmetic.ModInverse(a, m);
                Assert.Equal(Gcd.Of(a, m) == 1, inverse.HasValue);
                if (inverse is { } inv) Assert.Equal(1 % m, a * inv % m);
            }
        Assert.Equal(500_000_004, ModularArithmetic.ModInversePrime(2, mod));
        Assert.Throws<DivideByZeroException>(() => ModularArithmetic.ModInversePrime(mod, mod));
        var table = ModularArithmetic.InversesUpTo(100_000, mod);
        for (var i = 1; i <= 100_000; i++) Assert.Equal(1, table[i] * i % mod);
    }
}
