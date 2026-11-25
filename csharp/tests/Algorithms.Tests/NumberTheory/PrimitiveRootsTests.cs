using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class PrimitiveRootsTests
{
    [Fact]
    public void MultiplicativeOrder()
    {
        Assert.Equal(3, PrimitiveRoots.MultiplicativeOrder(2, 7));
        Assert.Equal(6, PrimitiveRoots.MultiplicativeOrder(3, 7));
        Assert.Throws<ArgumentException>(() => PrimitiveRoots.MultiplicativeOrder(6, 9));
        for (long m = 2; m <= 300; m++)
            for (long a = 1; a < m; a++)
            {
                if (Gcd.Of(a, m) != 1) continue;
                long order = 1, value = a % m;
                while (value != 1 % m)
                {
                    value = value * a % m;
                    order++;
                }
                Assert.Equal(order, PrimitiveRoots.MultiplicativeOrder(a, m));
            }
    }

    [Fact]
    public void PrimitiveRootsExistForOneTwoFourPrimePowersAndTwicePrimePowers()
    {
        Assert.Equal(3, PrimitiveRoots.Find(7));
        Assert.Equal(3, PrimitiveRoots.Find(998_244_353L));
        Assert.Equal(5, PrimitiveRoots.Find(1_000_000_007L));
        Assert.Null(PrimitiveRoots.Find(8));
        Assert.Null(PrimitiveRoots.Find(15));
        for (long m = 2; m <= 400; m++)
        {
            var phi = Enumerable.Range(1, (int)m - 1).Count(a => Gcd.Of(a, m) == 1);
            long smallest = -1;
            for (long g = 1; g < m && smallest < 0; g++)
            {
                if (Gcd.Of(g, m) != 1) continue;
                var powers = new HashSet<long>();
                long value = 1;
                for (var e = 0; e < phi; e++)
                {
                    powers.Add(value);
                    value = value * g % m;
                }
                if (powers.Count == phi) smallest = g;
            }
            Assert.Equal(smallest >= 0, PrimitiveRoots.HasPrimitiveRoot(m));
            Assert.Equal(smallest >= 0 ? smallest : null, PrimitiveRoots.Find(m));
        }
    }
}
