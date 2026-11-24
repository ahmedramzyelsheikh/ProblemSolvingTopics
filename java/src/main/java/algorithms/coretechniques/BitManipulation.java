package algorithms.coretechniques;

import java.util.ArrayList;
import java.util.List;

public final class BitManipulation {

    private BitManipulation() {
    }

    public static int popCount(long x) {
        int count = 0;
        while (x != 0) {
            x &= x - 1;
            count++;
        }
        return count;
    }

    public static long lowestSetBit(long x) {
        return x & -x;
    }

    public static boolean isPowerOfTwo(long x) {
        return x != 0 && (x & (x - 1)) == 0;
    }

    public static int highestBitIndex(long x) {
        return x == 0 ? -1 : 63 - Long.numberOfLeadingZeros(x);
    }

    public static List<Integer> submasks(int mask) {
        List<Integer> result = new ArrayList<>();
        for (int sub = mask; ; sub = (sub - 1) & mask) {
            result.add(sub);
            if (sub == 0) break;
        }
        return result;
    }

    public static List<Integer> masksWithKBits(int n, int k) {
        if (n < 0 || n > 30 || k < 0 || k > n) throw new IllegalArgumentException("need 0 <= k <= n <= 30");
        List<Integer> result = new ArrayList<>();
        if (k == 0) {
            result.add(0);
            return result;
        }
        int limit = 1 << n;
        int x = (1 << k) - 1;
        while (x < limit && x > 0) {
            result.add(x);
            int lowest = x & -x;
            int ripple = x + lowest;
            x = (((ripple ^ x) >>> 2) / lowest) | ripple;
        }
        return result;
    }

    public static int[] grayCode(int n) {
        if (n < 0 || n > 30) throw new IllegalArgumentException("need 0 <= n <= 30");
        int[] result = new int[1 << n];
        for (int i = 0; i < result.length; i++) result[i] = i ^ (i >>> 1);
        return result;
    }

    public static long xorUpTo(long n) {
        return switch ((int) (n & 3)) {
            case 0 -> n;
            case 1 -> 1;
            case 2 -> n + 1;
            default -> 0;
        };
    }

    public static long minSubsetDifference(long[] weights) {
        int n = weights.length;
        if (n > 30) throw new IllegalArgumentException("at most 30 weights");
        long total = 0;
        for (long w : weights) total += w;
        long subset = 0;
        long best = Math.abs(total);
        int previous = 0;
        for (int i = 1; i < 1 << n; i++) {
            int code = i ^ (i >>> 1);
            int flipped = code ^ previous;
            int bit = Integer.numberOfTrailingZeros(flipped);
            subset += (code & flipped) != 0 ? weights[bit] : -weights[bit];
            best = Math.min(best, Math.abs(total - 2 * subset));
            previous = code;
        }
        return best;
    }
}
