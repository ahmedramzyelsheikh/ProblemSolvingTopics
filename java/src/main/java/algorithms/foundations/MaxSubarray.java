package algorithms.foundations;

public final class MaxSubarray {

    public record Result(long sum, int left, int right) {
    }

    private MaxSubarray() {
    }

    public static long cubic(long[] a) {
        requireNonEmpty(a);
        long best = Long.MIN_VALUE;
        for (int l = 0; l < a.length; l++) {
            for (int r = l; r < a.length; r++) {
                long sum = 0;
                for (int k = l; k <= r; k++) sum += a[k];
                best = Math.max(best, sum);
            }
        }
        return best;
    }

    public static long quadratic(long[] a) {
        requireNonEmpty(a);
        long best = Long.MIN_VALUE;
        for (int l = 0; l < a.length; l++) {
            long sum = 0;
            for (int r = l; r < a.length; r++) {
                sum += a[r];
                best = Math.max(best, sum);
            }
        }
        return best;
    }

    public static long divideAndConquer(long[] a) {
        requireNonEmpty(a);
        return solve(a, 0, a.length - 1);
    }

    private static long solve(long[] a, int lo, int hi) {
        if (lo == hi) return a[lo];
        int mid = lo + (hi - lo) / 2;
        long left = solve(a, lo, mid);
        long right = solve(a, mid + 1, hi);

        long bestSuffix = Long.MIN_VALUE;
        long sum = 0;
        for (int i = mid; i >= lo; i--) {
            sum += a[i];
            bestSuffix = Math.max(bestSuffix, sum);
        }

        long bestPrefix = Long.MIN_VALUE;
        sum = 0;
        for (int i = mid + 1; i <= hi; i++) {
            sum += a[i];
            bestPrefix = Math.max(bestPrefix, sum);
        }

        return Math.max(Math.max(left, right), bestSuffix + bestPrefix);
    }

    public static long kadane(long[] a) {
        requireNonEmpty(a);
        long current = a[0];
        long best = a[0];
        for (int i = 1; i < a.length; i++) {
            current = Math.max(a[i], current + a[i]);
            best = Math.max(best, current);
        }
        return best;
    }

    public static Result kadaneRange(long[] a) {
        requireNonEmpty(a);
        long current = a[0];
        int start = 0;
        Result best = new Result(a[0], 0, 0);
        for (int i = 1; i < a.length; i++) {
            if (current < 0) {
                current = a[i];
                start = i;
            } else {
                current += a[i];
            }
            if (current > best.sum()) best = new Result(current, start, i);
        }
        return best;
    }

    private static void requireNonEmpty(long[] a) {
        if (a.length == 0) throw new IllegalArgumentException("array must not be empty");
    }
}
