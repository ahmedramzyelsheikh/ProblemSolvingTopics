package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MeetInTheMiddleTest {

    private static long[] bruteSums(long[] a) {
        long[] sums = new long[1 << a.length];
        for (int mask = 0; mask < sums.length; mask++) {
            long s = 0;
            for (int k = 0; k < a.length; k++) if ((mask >> k & 1) == 1) s += a[k];
            sums[mask] = s;
        }
        return sums;
    }

    private static long[] randomArray(Random random, int low, int high) {
        long[] a = new long[random.nextInt(13)];
        for (int i = 0; i < a.length; i++) a[i] = low + random.nextInt(high - low + 1);
        return a;
    }

    @Test
    void subsetSumsAreIndexedByMask() {
        assertArrayEquals(new long[] {0}, MeetInTheMiddle.subsetSums(new long[0]));
        assertArrayEquals(new long[] {0, 1, 2, 3, 4, 5, 6, 7}, MeetInTheMiddle.subsetSums(new long[] {1, 2, 4}));
        assertArrayEquals(new long[] {0, 5, -3, 2}, MeetInTheMiddle.subsetSums(new long[] {5, -3}));
    }

    @Test
    void countSubsetsWithAGivenSum() {
        assertEquals(3, MeetInTheMiddle.countSubsetsWithSum(new long[] {1, 2, 3, 2}, 5));
        assertEquals(1, MeetInTheMiddle.countSubsetsWithSum(new long[0], 0));
        long[] forty = new long[40];
        Arrays.fill(forty, 1);
        assertEquals(137846528820L, MeetInTheMiddle.countSubsetsWithSum(forty, 20));
        Random random = new Random(61);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, -3, 7);
            long target = random.nextInt(21) - 5;
            assertEquals(Arrays.stream(bruteSums(a)).filter(s -> s == target).count(), MeetInTheMiddle.countSubsetsWithSum(a, target));
        }
    }

    @Test
    void closestSubsetSum() {
        assertEquals(0, MeetInTheMiddle.closestSubsetSum(new long[] {5, -7, 3, 5}, 6));
        assertEquals(1, MeetInTheMiddle.closestSubsetSum(new long[] {7, -9, 15, -2}, -5));
        assertEquals(7, MeetInTheMiddle.closestSubsetSum(new long[] {1, 2, 3}, -7));
        Random random = new Random(62);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, -20, 20);
            long goal = random.nextInt(101) - 50;
            long best = Arrays.stream(bruteSums(a)).map(s -> Math.abs(s - goal)).min().orElseThrow();
            assertEquals(best, MeetInTheMiddle.closestSubsetSum(a, goal));
        }
    }

    @Test
    void maximumSubsetSumModulo() {
        assertEquals(3, MeetInTheMiddle.maxSubsetSumMod(new long[] {5, 2, 4, 1}, 4));
        assertEquals(19, MeetInTheMiddle.maxSubsetSumMod(new long[] {199, 41, 299}, 20));
        Random random = new Random(63);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, 0, 999);
            long m = 1 + random.nextInt(97);
            long best = Arrays.stream(bruteSums(a)).map(s -> s % m).max().orElseThrow();
            assertEquals(best, MeetInTheMiddle.maxSubsetSumMod(a, m));
        }
    }
}
