package algorithms.coretechniques;

import java.util.Arrays;

public final class MeetInTheMiddle {

    private MeetInTheMiddle() {
    }

    public static long[] subsetSums(long[] a) {
        if (a.length > 25) throw new IllegalArgumentException("at most 25 elements");
        long[] sums = new long[1 << a.length];
        for (int mask = 1; mask < sums.length; mask++) {
            int bit = Integer.numberOfTrailingZeros(mask);
            sums[mask] = sums[mask & (mask - 1)] + a[bit];
        }
        return sums;
    }

    public static long countSubsetsWithSum(long[] a, long target) {
        long[][] halves = halfSums(a);
        long[] right = halves[1];
        Arrays.sort(right);
        long count = 0;
        for (long s : halves[0]) {
            count += BinarySearch.upperBound(right, target - s) - BinarySearch.lowerBound(right, target - s);
        }
        return count;
    }

    public static long closestSubsetSum(long[] a, long goal) {
        long[][] halves = halfSums(a);
        long[] left = halves[0];
        long[] right = halves[1];
        Arrays.sort(left);
        Arrays.sort(right);
        long best = Math.abs(goal);
        int i = 0;
        int j = right.length;
        while (i < left.length && j > 0) {
            long sum = left[i] + right[j - 1];
            best = Math.min(best, Math.abs(sum - goal));
            if (sum < goal) {
                i++;
            } else if (sum > goal) {
                j--;
            } else {
                return 0;
            }
        }
        return best;
    }

    public static long maxSubsetSumMod(long[] a, long m) {
        if (m <= 0) throw new IllegalArgumentException("modulus must be positive");
        long[][] halves = halfSums(a);
        long[] left = halves[0];
        long[] right = halves[1];
        for (int i = 0; i < left.length; i++) left[i] = Math.floorMod(left[i], m);
        for (int i = 0; i < right.length; i++) right[i] = Math.floorMod(right[i], m);
        Arrays.sort(right);
        long best = 0;
        for (long x : left) {
            int index = BinarySearch.lowerBound(right, m - x);
            if (index > 0) best = Math.max(best, x + right[index - 1]);
            best = Math.max(best, (x + right[right.length - 1]) % m);
        }
        return best;
    }

    private static long[][] halfSums(long[] a) {
        if (a.length > 50) throw new IllegalArgumentException("at most 50 elements");
        int middle = a.length / 2;
        return new long[][] {subsetSums(Arrays.copyOfRange(a, 0, middle)), subsetSums(Arrays.copyOfRange(a, middle, a.length))};
    }
}
