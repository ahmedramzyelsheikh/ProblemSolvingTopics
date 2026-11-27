package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class AliensTrickTest {

    private static long direct(long[] a, int k) {
        long none = Long.MIN_VALUE / 4;
        long[] outside = new long[k + 1];
        long[] inside = new long[k + 1];
        Arrays.fill(outside, none);
        Arrays.fill(inside, none);
        outside[0] = 0;
        for (long x : a) {
            long[] nextOutside = new long[k + 1];
            long[] nextInside = new long[k + 1];
            Arrays.fill(nextInside, none);
            for (int c = 0; c <= k; c++) {
                nextOutside[c] = Math.max(outside[c], inside[c]);
                if (inside[c] != none) nextInside[c] = Math.max(nextInside[c], inside[c] + x);
                if (c > 0 && outside[c - 1] != none) nextInside[c] = Math.max(nextInside[c], outside[c - 1] + x);
                if (c > 0 && inside[c - 1] != none) nextInside[c] = Math.max(nextInside[c], inside[c - 1] + x);
            }
            outside = nextOutside;
            inside = nextInside;
        }
        long best = 0;
        for (int c = 0; c <= k; c++) best = Math.max(best, Math.max(outside[c], inside[c]));
        return best;
    }

    @Test
    void matchesTheDirectDp() {
        long[] sample = {5, -2, 3, -10, 4, -1, 6};
        assertEquals(9, AliensTrick.maxSumAtMostKSubarrays(sample, 1));
        assertEquals(15, AliensTrick.maxSumAtMostKSubarrays(sample, 2));
        assertEquals(17, AliensTrick.maxSumAtMostKSubarrays(sample, 3));
        assertEquals(0, AliensTrick.maxSumAtMostKSubarrays(new long[] {-3, -1}, 2));
        Random random = new Random(1106);
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(30);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(41) - 20;
            int k = random.nextInt(8);
            assertEquals(direct(a, k), AliensTrick.maxSumAtMostKSubarrays(a, k));
        }
    }
}
