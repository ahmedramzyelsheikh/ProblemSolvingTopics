using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class ProbabilityDpTests
{
    [Fact]
    public void ProbabilitiesAndExpectationsMatchEnumeration()
    {
        Assert.Equal(7.0 / 36.0, ProbabilityDp.DiceProbability(2, 9, 10), 9);
        Assert.Equal(1.0, ProbabilityDp.DiceProbability(0, 0, 0), 9);
        Assert.Equal(22.0 / 9.0, ProbabilityDp.ExpectedMaximum(2, 3), 9);
        Assert.Equal(1.5, ProbabilityDp.ExpectedRollsToReach(2, 2), 9);
        Assert.Equal(10.0, ProbabilityDp.ExpectedRollsToReach(10, 1), 9);
        for (var dice = 0; dice <= 4; dice++)
        {
            var distribution = new double[25];
            void Roll(int left, int sum, double p)
            {
                if (left == 0)
                {
                    distribution[sum] += p;
                    return;
                }
                for (var face = 1; face <= 6; face++) Roll(left - 1, sum + face, p / 6.0);
            }
            Roll(dice, 0, 1.0);
            for (var lo = 0; lo <= 24; lo += 3)
                for (var hi = lo; hi <= 24; hi += 4)
                {
                    var expected = 0.0;
                    for (var s = lo; s <= hi; s++) expected += distribution[s];
                    Assert.Equal(expected, ProbabilityDp.DiceProbability(dice, lo, hi), 9);
                }
        }
        for (var draws = 1; draws <= 4; draws++)
            for (var k = 1; k <= 5; k++)
            {
                var total = 0.0;
                void Pick(int left, int best)
                {
                    if (left == 0)
                    {
                        total += best;
                        return;
                    }
                    for (var x = 1; x <= k; x++) Pick(left - 1, Math.Max(best, x));
                }
                Pick(draws, 0);
                Assert.Equal(total / Math.Pow(k, draws), ProbabilityDp.ExpectedMaximum(draws, k), 9);
            }
        for (var target = 0; target <= 9; target++)
            for (var sides = 1; sides <= 4; sides++)
            {
                double Walk(int sum, double p, int rolls)
                {
                    if (sum >= target) return p * rolls;
                    var total = 0.0;
                    for (var face = 1; face <= sides; face++) total += Walk(sum + face, p / sides, rolls + 1);
                    return total;
                }
                Assert.Equal(Walk(0, 1.0, 0), ProbabilityDp.ExpectedRollsToReach(target, sides), 9);
            }
    }
}
