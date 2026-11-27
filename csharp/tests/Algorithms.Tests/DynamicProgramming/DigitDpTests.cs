using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class DigitDpTests
{
    private static int DigitSum(long x) => x.ToString().Sum(ch => ch - '0');

    private static bool NoAdjacentEqual(long x)
    {
        var s = x.ToString();
        for (var i = 1; i < s.Length; i++)
            if (s[i] == s[i - 1]) return false;
        return true;
    }

    [Fact]
    public void CountsMatchEnumeration()
    {
        Assert.Equal(171, DigitDp.CountNoAdjacentEqual(123, 321));
        Assert.Equal(1, DigitDp.CountNoAdjacentEqual(0, 0));
        Assert.Equal(3, DigitDp.CountDigitSum(100, 1));
        Assert.Equal(51, DigitDp.TotalDigitSum(12));
        Assert.True(DigitDp.CountNoAdjacentEqual(0, 1_000_000_000_000_000_000L) > 0);
        long ok = 0, sum = 0;
        for (long x = 0; x <= 3000; x++)
        {
            if (NoAdjacentEqual(x)) ok++;
            sum += DigitSum(x);
            Assert.Equal(ok, DigitDp.CountNoAdjacentEqual(0, x));
            Assert.Equal(sum, DigitDp.TotalDigitSum(x));
        }
        var random = new Random(1003);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            long lo = random.Next(5000);
            var hi = lo + random.Next(5000);
            var s = random.Next(30);
            long good = 0, withSum = 0;
            for (var x = lo; x <= hi; x++)
                if (NoAdjacentEqual(x)) good++;
            for (long x = 0; x <= hi; x++)
                if (DigitSum(x) == s) withSum++;
            Assert.Equal(good, DigitDp.CountNoAdjacentEqual(lo, hi));
            Assert.Equal(withSum, DigitDp.CountDigitSum(hi, s));
        }
    }
}
