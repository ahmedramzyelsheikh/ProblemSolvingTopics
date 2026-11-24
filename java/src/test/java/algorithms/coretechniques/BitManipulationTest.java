package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BitManipulationTest {

    @Test
    void singleBitTricks() {
        assertEquals(0, BitManipulation.popCount(0));
        assertEquals(5, BitManipulation.popCount(0b1011_0110));
        assertEquals(64, BitManipulation.popCount(-1L));
        assertEquals(0b100, BitManipulation.lowestSetBit(0b1011_0100));
        assertEquals(0, BitManipulation.lowestSetBit(0));
        assertTrue(BitManipulation.isPowerOfTwo(1));
        assertTrue(BitManipulation.isPowerOfTwo(Long.MIN_VALUE));
        assertFalse(BitManipulation.isPowerOfTwo(0));
        assertFalse(BitManipulation.isPowerOfTwo(12));
        assertEquals(-1, BitManipulation.highestBitIndex(0));
        assertEquals(7, BitManipulation.highestBitIndex(0b1011_0100));
        assertEquals(63, BitManipulation.highestBitIndex(-1L));
        Random random = new Random(41);
        for (int iteration = 0; iteration < 1000; iteration++) {
            long x = random.nextLong() >>> random.nextInt(64);
            assertEquals(Long.bitCount(x), BitManipulation.popCount(x));
            int highest = -1;
            for (int b = 0; b < 64; b++) if ((x >>> b & 1) == 1) highest = b;
            assertEquals(highest, BitManipulation.highestBitIndex(x));
        }
    }

    @Test
    void submasksAreEnumeratedOnceInDecreasingOrder() {
        assertEquals(List.of(0b1011, 0b1010, 0b1001, 0b1000, 0b0011, 0b0010, 0b0001, 0), BitManipulation.submasks(0b1011));
        assertEquals(List.of(0), BitManipulation.submasks(0));
        long total = 0;
        for (int mask = 0; mask < 1 << 10; mask++) {
            List<Integer> subs = BitManipulation.submasks(mask);
            assertEquals(1 << Integer.bitCount(mask), subs.size());
            for (int k = 0; k < subs.size(); k++) {
                assertEquals(0, subs.get(k) & ~mask);
                if (k > 0) assertTrue(subs.get(k) < subs.get(k - 1));
            }
            total += subs.size();
        }
        assertEquals(59049, total);
    }

    @Test
    void gospersHackListsEveryMaskWithKBits() {
        for (int n = 0; n <= 10; n++)
            for (int k = 0; k <= n; k++) {
                List<Integer> expected = new ArrayList<>();
                for (int mask = 0; mask < 1 << n; mask++) if (Integer.bitCount(mask) == k) expected.add(mask);
                assertEquals(expected, BitManipulation.masksWithKBits(n, k));
            }
        assertThrows(IllegalArgumentException.class, () -> BitManipulation.masksWithKBits(3, 4));
    }

    @Test
    void grayCodeChangesOneBitPerStep() {
        assertArrayEquals(new int[] {0, 1, 3, 2, 6, 7, 5, 4}, BitManipulation.grayCode(3));
        for (int n = 0; n <= 12; n++) {
            int[] code = BitManipulation.grayCode(n);
            assertEquals(code.length, Arrays.stream(code).distinct().count());
            for (int i = 1; i < code.length; i++) assertEquals(1, Integer.bitCount(code[i] ^ code[i - 1]));
        }
    }

    @Test
    void xorOfZeroToN() {
        long running = 0;
        for (long n = 0; n < 1000; n++) {
            running ^= n;
            assertEquals(running, BitManipulation.xorUpTo(n));
        }
    }

    @Test
    void appleDivisionInGrayCodeOrder() {
        assertEquals(1, BitManipulation.minSubsetDifference(new long[] {3, 2, 7, 4, 1}));
        assertEquals(0, BitManipulation.minSubsetDifference(new long[0]));
        assertEquals(1_000_000_000L, BitManipulation.minSubsetDifference(new long[] {1_000_000_000L}));
        Random random = new Random(42);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] w = new long[random.nextInt(12)];
            for (int i = 0; i < w.length; i++) w[i] = 1 + random.nextInt(100);
            long total = Arrays.stream(w).sum();
            long best = total;
            for (int mask = 0; mask < 1 << w.length; mask++) {
                long subset = 0;
                for (int k = 0; k < w.length; k++) if ((mask >> k & 1) == 1) subset += w[k];
                best = Math.min(best, Math.abs(total - 2 * subset));
            }
            assertEquals(best, BitManipulation.minSubsetDifference(w));
        }
    }
}
