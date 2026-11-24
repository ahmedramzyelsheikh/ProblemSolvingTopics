using ProblemSolving.Algorithms.Foundations;

namespace ProblemSolving.Algorithms.CoreTechniques;

public static class BinarySearch
{
    public static int LowerBound(IReadOnlyList<long> a, long x)
    {
        int lo = 0, hi = a.Count;
        while (lo < hi)
        {
            var mid = lo + (hi - lo) / 2;
            if (a[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    public static int UpperBound(IReadOnlyList<long> a, long x)
    {
        int lo = 0, hi = a.Count;
        while (lo < hi)
        {
            var mid = lo + (hi - lo) / 2;
            if (a[mid] <= x) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    public static long FirstTrue(long lo, long hi, Func<long, bool> predicate)
    {
        var answer = hi + 1;
        while (lo <= hi)
        {
            var mid = IntegerArithmetic.Midpoint(lo, hi);
            if (predicate(mid))
            {
                answer = mid;
                if (mid == lo) break;
                hi = mid - 1;
            }
            else
            {
                lo = mid + 1;
            }
        }
        return answer;
    }

    public static long LastTrue(long lo, long hi, Func<long, bool> predicate)
    {
        var answer = lo - 1;
        while (lo <= hi)
        {
            var mid = IntegerArithmetic.Midpoint(lo, hi);
            if (predicate(mid))
            {
                answer = mid;
                if (mid == hi) break;
                lo = mid + 1;
            }
            else
            {
                hi = mid - 1;
            }
        }
        return answer;
    }

    public static double Bisect(double lo, double hi, Func<double, bool> predicate, int iterations = 100)
    {
        for (var i = 0; i < iterations; i++)
        {
            var mid = lo + (hi - lo) / 2;
            if (predicate(mid)) hi = mid;
            else lo = mid;
        }
        return hi;
    }

    public static long IntegerSqrt(long n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        return LastTrue(0, Math.Min(n, 3_037_000_499L), x => x * x <= n);
    }

    public static long FactoryMachines(IReadOnlyList<long> machineTimes, long products)
    {
        if (machineTimes.Count == 0) throw new ArgumentException("No machines.", nameof(machineTimes));
        var fastest = machineTimes.Min();
        return FirstTrue(0, fastest * products, time =>
        {
            long made = 0;
            foreach (var t in machineTimes)
            {
                made += time / t;
                if (made >= products) return true;
            }
            return false;
        });
    }
}
