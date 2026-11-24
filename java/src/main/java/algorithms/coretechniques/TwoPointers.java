package algorithms.coretechniques;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;

public final class TwoPointers {

    public record Pair(int i, int j) {
    }

    public record Triplet(long a, long b, long c) {
    }

    private TwoPointers() {
    }

    public static Optional<Pair> pairWithSum(long[] sorted, long target) {
        int i = 0;
        int j = sorted.length - 1;
        while (i < j) {
            long sum = sorted[i] + sorted[j];
            if (sum == target) return Optional.of(new Pair(i, j));
            if (sum < target) {
                i++;
            } else {
                j--;
            }
        }
        return Optional.empty();
    }

    public static long countPairsWithSumAtMost(long[] sorted, long limit) {
        long count = 0;
        int i = 0;
        int j = sorted.length - 1;
        while (i < j) {
            if (sorted[i] + sorted[j] <= limit) {
                count += j - i;
                i++;
            } else {
                j--;
            }
        }
        return count;
    }

    public static long countSubarraysWithSumPositive(long[] positive, long target) {
        long count = 0;
        long sum = 0;
        int left = 0;
        for (int right = 0; right < positive.length; right++) {
            sum += positive[right];
            while (sum > target && left <= right) sum -= positive[left++];
            if (sum == target && left <= right) count++;
        }
        return count;
    }

    public static List<Triplet> threeSum(long[] values, long target) {
        long[] a = values.clone();
        Arrays.sort(a);
        List<Triplet> result = new ArrayList<>();
        for (int i = 0; i + 2 < a.length; i++) {
            if (i > 0 && a[i] == a[i - 1]) continue;
            int j = i + 1;
            int k = a.length - 1;
            while (j < k) {
                long sum = a[i] + a[j] + a[k];
                if (sum < target) {
                    j++;
                } else if (sum > target) {
                    k--;
                } else {
                    result.add(new Triplet(a[i], a[j], a[k]));
                    long leftValue = a[j];
                    long rightValue = a[k];
                    while (j < k && a[j] == leftValue) j++;
                    while (j < k && a[k] == rightValue) k--;
                }
            }
        }
        return result;
    }

    public static int dedupeSorted(long[] sorted) {
        if (sorted.length == 0) return 0;
        int slow = 1;
        for (int fast = 1; fast < sorted.length; fast++) {
            if (sorted[fast] != sorted[slow - 1]) sorted[slow++] = sorted[fast];
        }
        return slow;
    }
}
