package algorithms.dp;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class Lis {

    public record Count(int length, long ways) {
    }

    private Lis() {
    }

    public static int length(long[] a) {
        return length(a, true);
    }

    public static int length(long[] a, boolean strict) {
        long[] tails = new long[a.length];
        int size = 0;
        for (long x : a) {
            int lo = 0;
            int hi = size;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (strict ? tails[mid] < x : tails[mid] <= x) lo = mid + 1;
                else hi = mid;
            }
            tails[lo] = x;
            if (lo == size) size++;
        }
        return size;
    }

    public static List<Integer> indices(long[] a) {
        int[] tailIndex = new int[a.length];
        int size = 0;
        int[] previous = new int[a.length];
        Arrays.fill(previous, -1);
        for (int i = 0; i < a.length; i++) {
            int lo = 0;
            int hi = size;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (a[tailIndex[mid]] < a[i]) lo = mid + 1;
                else hi = mid;
            }
            if (lo > 0) previous[i] = tailIndex[lo - 1];
            tailIndex[lo] = i;
            if (lo == size) size++;
        }
        List<Integer> result = new ArrayList<>();
        for (int i = size == 0 ? -1 : tailIndex[size - 1]; i >= 0; i = previous[i]) result.add(i);
        Collections.reverse(result);
        return result;
    }

    public static Count count(long[] a, long mod) {
        long[] sorted = Arrays.stream(a).distinct().sorted().toArray();
        int m = sorted.length;
        int[] treeLength = new int[m + 1];
        long[] treeWays = new long[m + 1];
        for (long x : a) {
            int id = Arrays.binarySearch(sorted, x);
            int bestLength = 0;
            long bestWays = 0;
            for (int i = id; i > 0; i -= i & -i) {
                if (treeLength[i] > bestLength) {
                    bestLength = treeLength[i];
                    bestWays = treeWays[i];
                } else if (treeLength[i] == bestLength) {
                    bestWays = (bestWays + treeWays[i]) % mod;
                }
            }
            int hereLength = bestLength + 1;
            long hereWays = bestLength == 0 ? 1 % mod : bestWays;
            for (int i = id + 1; i <= m; i += i & -i) {
                if (hereLength > treeLength[i]) {
                    treeLength[i] = hereLength;
                    treeWays[i] = hereWays;
                } else if (hereLength == treeLength[i]) {
                    treeWays[i] = (treeWays[i] + hereWays) % mod;
                }
            }
        }
        int length = 0;
        long ways = 0;
        for (int i = m; i > 0; i -= i & -i) {
            if (treeLength[i] > length) {
                length = treeLength[i];
                ways = treeWays[i];
            } else if (treeLength[i] == length) {
                ways = (ways + treeWays[i]) % mod;
            }
        }
        return new Count(length, ways);
    }
}
