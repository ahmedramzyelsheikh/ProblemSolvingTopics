package algorithms.coretechniques;

import algorithms.foundations.IntegerArithmetic;
import java.util.function.DoublePredicate;
import java.util.function.LongPredicate;

public final class BinarySearch {

    private BinarySearch() {
    }

    public static int lowerBound(long[] a, long x) {
        int lo = 0;
        int hi = a.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] < x) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        return lo;
    }

    public static int upperBound(long[] a, long x) {
        int lo = 0;
        int hi = a.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] <= x) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        return lo;
    }

    public static long firstTrue(long lo, long hi, LongPredicate predicate) {
        long answer = hi + 1;
        while (lo <= hi) {
            long mid = IntegerArithmetic.midpoint(lo, hi);
            if (predicate.test(mid)) {
                answer = mid;
                if (mid == lo) break;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return answer;
    }

    public static long lastTrue(long lo, long hi, LongPredicate predicate) {
        long answer = lo - 1;
        while (lo <= hi) {
            long mid = IntegerArithmetic.midpoint(lo, hi);
            if (predicate.test(mid)) {
                answer = mid;
                if (mid == hi) break;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return answer;
    }

    public static double bisect(double lo, double hi, DoublePredicate predicate) {
        return bisect(lo, hi, predicate, 100);
    }

    public static double bisect(double lo, double hi, DoublePredicate predicate, int iterations) {
        for (int i = 0; i < iterations; i++) {
            double mid = lo + (hi - lo) / 2;
            if (predicate.test(mid)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }
        return hi;
    }

    public static long integerSqrt(long n) {
        if (n < 0) throw new IllegalArgumentException("negative input");
        return lastTrue(0, Math.min(n, 3_037_000_499L), x -> x * x <= n);
    }

    public static long factoryMachines(long[] machineTimes, long products) {
        if (machineTimes.length == 0) throw new IllegalArgumentException("no machines");
        long fastest = Long.MAX_VALUE;
        for (long t : machineTimes) fastest = Math.min(fastest, t);
        return firstTrue(0, fastest * products, time -> {
            long made = 0;
            for (long t : machineTimes) {
                made += time / t;
                if (made >= products) return true;
            }
            return false;
        });
    }
}
