using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class AliensTrickTests
{
    private static long Direct(long[] a, int k)
    {
        const long none = long.MinValue / 4;
        var outside = Enumerable.Repeat(none, k + 1).ToArray();
        var inside = Enumerable.Repeat(none, k + 1).ToArray();
        outside[0] = 0;
        foreach (var x in a)
        {
            var nextOutside = Enumerable.Repeat(none, k + 1).ToArray();
            var nextInside = Enumerable.Repeat(none, k + 1).ToArray();
            for (var c = 0; c <= k; c++)
            {
                nextOutside[c] = Math.Max(outside[c], inside[c]);
                if (inside[c] != none) nextInside[c] = Math.Max(nextInside[c], inside[c] + x);
                if (c > 0 && outside[c - 1] != none) nextInside[c] = Math.Max(nextInside[c], outside[c - 1] + x);
                if (c > 0 && inside[c - 1] != none) nextInside[c] = Math.Max(nextInside[c], inside[c - 1] + x);
            }
            outside = nextOutside;
            inside = nextInside;
        }
        return Math.Max(0, Math.Max(outside.Max(), inside.Max()));
    }

    [Fact]
    public void MatchesTheDirectDp()
    {
        long[] sample = [5, -2, 3, -10, 4, -1, 6];
        Assert.Equal(9, AliensTrick.MaxSumAtMostKSubarrays(sample, 1));
        Assert.Equal(15, AliensTrick.MaxSumAtMostKSubarrays(sample, 2));
        Assert.Equal(17, AliensTrick.MaxSumAtMostKSubarrays(sample, 3));
        Assert.Equal(0, AliensTrick.MaxSumAtMostKSubarrays([-3, -1], 2));
        var random = new Random(1106);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(30);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(41) - 20).ToArray();
            var k = random.Next(8);
            Assert.Equal(Direct(a, k), AliensTrick.MaxSumAtMostKSubarrays(a, k));
        }
    }
}
