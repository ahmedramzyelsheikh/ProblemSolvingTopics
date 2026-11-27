package algorithms.dp;

import java.util.Arrays;

public final class DigitDp {

    private DigitDp() {
    }

    public static long countNoAdjacentEqual(long lo, long hi) {
        return lo > hi ? 0 : countNoAdjacentEqualUpTo(hi) - countNoAdjacentEqualUpTo(lo - 1);
    }

    public static long countNoAdjacentEqualUpTo(long x) {
        if (x < 0) return 0;
        int[] digits = digits(x);
        long[][] memo = new long[digits.length + 1][11];
        for (long[] row : memo) Arrays.fill(row, -1);
        return noAdjacent(digits, memo, 0, -1, true, false);
    }

    private static long noAdjacent(int[] digits, long[][] memo, int pos, int last, boolean tight, boolean started) {
        if (pos == digits.length) return 1;
        int key = started ? last : 10;
        if (!tight && memo[pos][key] >= 0) return memo[pos][key];
        long total = 0;
        int limit = tight ? digits[pos] : 9;
        for (int d = 0; d <= limit; d++) {
            if (started && d == last) continue;
            boolean nowStarted = started || d != 0;
            total += noAdjacent(digits, memo, pos + 1, nowStarted ? d : -1, tight && d == limit, nowStarted);
        }
        if (!tight) memo[pos][key] = total;
        return total;
    }

    public static long countDigitSum(long n, int target) {
        if (n < 0 || target < 0) return 0;
        int[] digits = digits(n);
        if (target > 9 * digits.length) return 0;
        long[][] memo = new long[digits.length + 1][target + 1];
        for (long[] row : memo) Arrays.fill(row, -1);
        return digitSum(digits, memo, 0, target, true);
    }

    private static long digitSum(int[] digits, long[][] memo, int pos, int left, boolean tight) {
        if (left < 0) return 0;
        if (pos == digits.length) return left == 0 ? 1 : 0;
        if (!tight && memo[pos][left] >= 0) return memo[pos][left];
        long total = 0;
        int limit = tight ? digits[pos] : 9;
        for (int d = 0; d <= limit; d++) total += digitSum(digits, memo, pos + 1, left - d, tight && d == limit);
        if (!tight) memo[pos][left] = total;
        return total;
    }

    public static long totalDigitSum(long n) {
        if (n < 0) return 0;
        long total = 0;
        int length = digits(n).length;
        for (int s = 1; s <= 9 * length; s++) total += s * countDigitSum(n, s);
        return total;
    }

    private static int[] digits(long x) {
        return Long.toString(x).chars().map(ch -> ch - '0').toArray();
    }
}
