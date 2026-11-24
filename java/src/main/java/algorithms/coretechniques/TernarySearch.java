package algorithms.coretechniques;

import java.util.function.DoubleUnaryOperator;
import java.util.function.LongUnaryOperator;

public final class TernarySearch {

    private TernarySearch() {
    }

    public static long minInt(long lo, long hi, LongUnaryOperator f) {
        if (lo >= hi) return lo;
        return BinarySearch.firstTrue(lo, hi - 1, x -> f.applyAsLong(x) <= f.applyAsLong(x + 1));
    }

    public static long minIntThirds(long lo, long hi, LongUnaryOperator f) {
        while (hi - lo > 2) {
            long m1 = lo + (hi - lo) / 3;
            long m2 = hi - (hi - lo) / 3;
            if (f.applyAsLong(m1) <= f.applyAsLong(m2)) {
                hi = m2 - 1;
            } else {
                lo = m1 + 1;
            }
        }
        long best = lo;
        for (long x = lo + 1; x <= hi; x++) {
            if (f.applyAsLong(x) < f.applyAsLong(best)) best = x;
        }
        return best;
    }

    public static double minReal(double lo, double hi, DoubleUnaryOperator f) {
        return minReal(lo, hi, f, 200);
    }

    public static double minReal(double lo, double hi, DoubleUnaryOperator f, int iterations) {
        for (int i = 0; i < iterations; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (f.applyAsDouble(m1) < f.applyAsDouble(m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }
        return lo + (hi - lo) / 2;
    }

    public static double goldenSectionMin(double lo, double hi, DoubleUnaryOperator f) {
        return goldenSectionMin(lo, hi, f, 200);
    }

    public static double goldenSectionMin(double lo, double hi, DoubleUnaryOperator f, int iterations) {
        double inversePhi = (Math.sqrt(5) - 1) / 2;
        double m1 = hi - inversePhi * (hi - lo);
        double m2 = lo + inversePhi * (hi - lo);
        double f1 = f.applyAsDouble(m1);
        double f2 = f.applyAsDouble(m2);
        for (int i = 0; i < iterations; i++) {
            if (f1 < f2) {
                hi = m2;
                m2 = m1;
                f2 = f1;
                m1 = hi - inversePhi * (hi - lo);
                f1 = f.applyAsDouble(m1);
            } else {
                lo = m1;
                m1 = m2;
                f1 = f2;
                m2 = lo + inversePhi * (hi - lo);
                f2 = f.applyAsDouble(m2);
            }
        }
        return lo + (hi - lo) / 2;
    }
}
