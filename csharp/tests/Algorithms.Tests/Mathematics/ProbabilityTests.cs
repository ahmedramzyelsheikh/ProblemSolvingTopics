using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class ProbabilityTests
{
    [Fact]
    public void FractionsModuloAPrime()
    {
        const long mod = 998_244_353;
        Assert.Equal(499_122_177, Probability.FractionMod(1, 2, mod));
        Assert.Equal(mod - 1, Probability.FractionMod(-1, 3, mod) * 3 % mod);
    }

    [Fact]
    public void CouponCollector()
    {
        Assert.Equal(1.0, Probability.CouponCollectorExpected(1), 9);
        Assert.Equal(3.0, Probability.CouponCollectorExpected(2), 9);
        Assert.Equal(14.7, Probability.CouponCollectorExpected(6), 9);
        const long mod = 1_000_000_007;
        Assert.Equal(3, Probability.CouponCollectorMod(2, mod));
        Assert.Equal(Probability.FractionMod(147, 10, mod), Probability.CouponCollectorMod(6, mod));
    }

    [Fact]
    public void ExpectedMaximumMatchesEnumeration()
    {
        Assert.Equal(3.5, Probability.ExpectedMaximumOfDice(6, 1), 9);
        Assert.Equal(161.0 / 36.0, Probability.ExpectedMaximumOfDice(6, 2), 9);
        for (var faces = 1; faces <= 6; faces++)
            for (var dice = 1; dice <= 4; dice++)
            {
                var outcomes = (int)Math.Pow(faces, dice);
                double total = 0;
                for (var code = 0; code < outcomes; code++)
                {
                    var rest = code;
                    var best = 0;
                    for (var d = 0; d < dice; d++)
                    {
                        best = Math.Max(best, rest % faces + 1);
                        rest /= faces;
                    }
                    total += best;
                }
                Assert.Equal(total / outcomes, Probability.ExpectedMaximumOfDice(faces, dice), 9);
            }
    }

    [Fact]
    public void ExpectedInversions()
    {
        for (var n = 0; n <= 7; n++)
        {
            long inversions = 0;
            long count = 0;
            void Walk(List<int> prefix, bool[] used)
            {
                if (prefix.Count == n)
                {
                    count++;
                    for (var i = 0; i < n; i++)
                        for (var j = i + 1; j < n; j++)
                            if (prefix[i] > prefix[j]) inversions++;
                    return;
                }
                for (var v = 0; v < n; v++)
                {
                    if (used[v]) continue;
                    used[v] = true;
                    prefix.Add(v);
                    Walk(prefix, used);
                    prefix.RemoveAt(prefix.Count - 1);
                    used[v] = false;
                }
            }
            Walk([], new bool[n]);
            Assert.Equal((double)inversions / count, Probability.ExpectedInversions(n), 9);
        }
    }
}
