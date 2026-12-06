package algorithms.advancedtechniques;

import java.util.function.BiPredicate;
import java.util.function.IntUnaryOperator;
import java.util.function.LongToIntFunction;

public final class Interactive {

    private Interactive() {
    }

    /** Guess a hidden number in [1, n]; ask(x) is −1 if it is smaller than x, 0 if x, 1 if larger. */
    public static long guessNumber(long n, LongToIntFunction ask) {
        long low = 1;
        long high = n;
        while (true) {
            long mid = low + (high - low) / 2;
            int answer = ask.applyAsInt(mid);
            if (answer == 0) return mid;
            if (answer < 0) high = mid - 1;
            else low = mid + 1;
        }
    }

    /** A local minimum (1-based) of a hidden permutation with a[0] = a[n + 1] = ∞, about 2·log₂ n questions. */
    public static int findLocalMinimum(int n, IntUnaryOperator value) {
        int low = 1;
        int high = n;
        while (low < high) {
            int mid = (low + high) / 2;
            if (value.applyAsInt(mid) < value.applyAsInt(mid + 1)) high = mid;
            else low = mid + 1;
        }
        return low;
    }

    /** Indices {min, max} with ⌈3n/2⌉ − 2 comparisons less(i, j) = "a[i] &lt; a[j]". */
    public static int[] minAndMax(int n, BiPredicate<Integer, Integer> less) {
        if (n == 1) return new int[] {0, 0};
        int lowest;
        int highest;
        int start;
        if (n % 2 == 0) {
            boolean firstSmaller = less.test(0, 1);
            lowest = firstSmaller ? 0 : 1;
            highest = firstSmaller ? 1 : 0;
            start = 2;
        } else {
            lowest = 0;
            highest = 0;
            start = 1;
        }
        for (int i = start; i + 1 < n; i += 2) {
            int small = i;
            int large = i + 1;
            if (less.test(large, small)) {
                small = i + 1;
                large = i;
            }
            if (less.test(small, lowest)) lowest = small;
            if (less.test(highest, large)) highest = large;
        }
        return new int[] {lowest, highest};
    }
}
