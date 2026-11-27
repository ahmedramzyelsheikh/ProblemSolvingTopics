namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class ProbabilityDp
{
    public static double DiceProbability(int dice, int lo, int hi)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(dice);
        var probability = new double[6 * dice + 1];
        probability[0] = 1.0;
        for (var round = 1; round <= dice; round++)
        {
            var next = new double[probability.Length];
            for (var s = 0; s <= 6 * (round - 1); s++)
            {
                if (probability[s] == 0.0) continue;
                for (var face = 1; face <= 6; face++) next[s + face] += probability[s] / 6.0;
            }
            probability = next;
        }
        var total = 0.0;
        for (var s = Math.Max(lo, 0); s <= hi && s <= 6 * dice; s++) total += probability[s];
        return total;
    }

    public static double ExpectedMaximum(int draws, int k)
    {
        if (draws < 1 || k < 1) throw new ArgumentOutOfRangeException(nameof(draws), "Need at least one draw and one value.");
        var expected = 0.0;
        for (var x = 1; x <= k; x++) expected += x * (Math.Pow((double)x / k, draws) - Math.Pow((double)(x - 1) / k, draws));
        return expected;
    }

    public static double ExpectedRollsToReach(int target, int sides)
    {
        if (target < 0 || sides < 1) throw new ArgumentOutOfRangeException(nameof(target), "Invalid target or die.");
        var expected = new double[target + sides + 1];
        var window = 0.0;
        for (var s = target - 1; s >= 0; s--)
        {
            window += expected[s + 1] - expected[s + 1 + sides];
            expected[s] = 1.0 + window / sides;
        }
        return expected[0];
    }
}
