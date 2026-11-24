namespace ProblemSolving.Algorithms.CoreTechniques;

public static class TernarySearch
{
    public static long MinInt(long lo, long hi, Func<long, long> f)
    {
        if (lo >= hi) return lo;
        return BinarySearch.FirstTrue(lo, hi - 1, x => f(x) <= f(x + 1));
    }

    public static long MinIntThirds(long lo, long hi, Func<long, long> f)
    {
        while (hi - lo > 2)
        {
            var m1 = lo + (hi - lo) / 3;
            var m2 = hi - (hi - lo) / 3;
            if (f(m1) <= f(m2)) hi = m2 - 1;
            else lo = m1 + 1;
        }
        var best = lo;
        for (var x = lo + 1; x <= hi; x++)
        {
            if (f(x) < f(best)) best = x;
        }
        return best;
    }

    public static double MinReal(double lo, double hi, Func<double, double> f, int iterations = 200)
    {
        for (var i = 0; i < iterations; i++)
        {
            var m1 = lo + (hi - lo) / 3;
            var m2 = hi - (hi - lo) / 3;
            if (f(m1) < f(m2)) hi = m2;
            else lo = m1;
        }
        return lo + (hi - lo) / 2;
    }

    public static double GoldenSectionMin(double lo, double hi, Func<double, double> f, int iterations = 200)
    {
        var inversePhi = (Math.Sqrt(5) - 1) / 2;
        var m1 = hi - inversePhi * (hi - lo);
        var m2 = lo + inversePhi * (hi - lo);
        var f1 = f(m1);
        var f2 = f(m2);
        for (var i = 0; i < iterations; i++)
        {
            if (f1 < f2)
            {
                hi = m2;
                m2 = m1;
                f2 = f1;
                m1 = hi - inversePhi * (hi - lo);
                f1 = f(m1);
            }
            else
            {
                lo = m1;
                m1 = m2;
                f1 = f2;
                m2 = lo + inversePhi * (hi - lo);
                f2 = f(m2);
            }
        }
        return lo + (hi - lo) / 2;
    }
}
