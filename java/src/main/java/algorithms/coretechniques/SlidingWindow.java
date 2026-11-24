package algorithms.coretechniques;

import java.util.ArrayDeque;
import java.util.Deque;
import java.util.HashMap;
import java.util.Map;

public final class SlidingWindow {

    private SlidingWindow() {
    }

    public static long[] max(long[] a, int k) {
        return extremes(a, k, true);
    }

    public static long[] min(long[] a, int k) {
        return extremes(a, k, false);
    }

    public static int longestUniqueSubstring(String s) {
        Map<Character, Integer> nextAllowed = new HashMap<>();
        int left = 0;
        int best = 0;
        for (int right = 0; right < s.length(); right++) {
            Integer allowed = nextAllowed.get(s.charAt(right));
            if (allowed != null) left = Math.max(left, allowed);
            nextAllowed.put(s.charAt(right), right + 1);
            best = Math.max(best, right - left + 1);
        }
        return best;
    }

    public static int shortestSubarrayWithSumAtLeast(long[] positive, long target) {
        int best = Integer.MAX_VALUE;
        long sum = 0;
        int left = 0;
        for (int right = 0; right < positive.length; right++) {
            sum += positive[right];
            while (left <= right && sum >= target) {
                best = Math.min(best, right - left + 1);
                sum -= positive[left++];
            }
        }
        return best == Integer.MAX_VALUE ? 0 : best;
    }

    public static int longestSubarrayWithRangeAtMost(long[] a, long limit) {
        Deque<Integer> maxima = new ArrayDeque<>();
        Deque<Integer> minima = new ArrayDeque<>();
        int left = 0;
        int best = 0;
        for (int right = 0; right < a.length; right++) {
            while (!maxima.isEmpty() && a[maxima.peekLast()] <= a[right]) maxima.pollLast();
            maxima.addLast(right);
            while (!minima.isEmpty() && a[minima.peekLast()] >= a[right]) minima.pollLast();
            minima.addLast(right);
            while (a[maxima.peekFirst()] - a[minima.peekFirst()] > limit) {
                left++;
                if (maxima.peekFirst() < left) maxima.pollFirst();
                if (minima.peekFirst() < left) minima.pollFirst();
            }
            best = Math.max(best, right - left + 1);
        }
        return best;
    }

    public static long countSubarraysWithAtMostKDistinct(long[] a, int k) {
        Map<Long, Integer> count = new HashMap<>();
        int distinct = 0;
        int left = 0;
        long total = 0;
        for (int right = 0; right < a.length; right++) {
            if (count.merge(a[right], 1, Integer::sum) == 1) distinct++;
            while (distinct > k) {
                if (count.merge(a[left], -1, Integer::sum) == 0) distinct--;
                left++;
            }
            total += right + 1 - left;
        }
        return total;
    }

    public static long countSubarraysWithExactlyKDistinct(long[] a, int k) {
        if (k == 0) return 0;
        return countSubarraysWithAtMostKDistinct(a, k) - countSubarraysWithAtMostKDistinct(a, k - 1);
    }

    private static long[] extremes(long[] a, int k, boolean maximum) {
        if (k <= 0 || k > a.length) throw new IllegalArgumentException("window size must be in [1, n]");
        Deque<Integer> window = new ArrayDeque<>();
        long[] result = new long[a.length - k + 1];
        for (int i = 0; i < a.length; i++) {
            while (!window.isEmpty() && (maximum ? a[window.peekLast()] <= a[i] : a[window.peekLast()] >= a[i])) {
                window.pollLast();
            }
            window.addLast(i);
            if (window.peekFirst() + k <= i) window.pollFirst();
            if (i + 1 >= k) result[i + 1 - k] = a[window.peekFirst()];
        }
        return result;
    }
}
