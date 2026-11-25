using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class MobiusTests
{
    [Fact]
    public void MobiusFunction()
    {
        var mu = Mobius.UpTo(10000);
        Assert.Equal(1, mu[1]);
        Assert.Equal(0, mu[4]);
        Assert.Equal(-1, mu[30]);
        for (var n = 1; n <= 10000; n++)
        {
            Assert.Equal(Mobius.Of(n), mu[n]);
            var divisorSum = Factorization.Divisors(n).Sum(d => mu[d]);
            Assert.Equal(n == 1 ? 1 : 0, divisorSum);
        }
    }

    [Fact]
    public void CountCoprimePairsInAnArray()
    {
        Assert.Equal(19, Mobius.CountCoprimePairs([5, 4, 20, 1, 16, 17, 5, 15]));
        Assert.Equal(0, Mobius.CountCoprimePairs([]));
        var random = new Random(151);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var values = Enumerable.Range(0, random.Next(30)).Select(_ => random.Next(1, 61)).ToArray();
            long expected = 0;
            for (var i = 0; i < values.Length; i++)
                for (var j = i + 1; j < values.Length; j++)
                    if (Gcd.Of(values[i], values[j]) == 1) expected++;
            Assert.Equal(expected, Mobius.CountCoprimePairs(values));
        }
    }

    [Fact]
    public void OrderedCoprimePairsUpToN()
    {
        for (var n = 1; n <= 120; n++)
        {
            long expected = 0;
            for (var i = 1; i <= n; i++)
                for (var j = 1; j <= n; j++)
                    if (Gcd.Of(i, j) == 1) expected++;
            Assert.Equal(expected, Mobius.CountCoprimeOrderedPairsUpTo(n));
        }
        var phiSum = Totient.PhiUpTo(1_000_000).Skip(1).Sum(x => (long)x);
        Assert.Equal(2 * phiSum - 1, Mobius.CountCoprimeOrderedPairsUpTo(1_000_000));
    }
}
