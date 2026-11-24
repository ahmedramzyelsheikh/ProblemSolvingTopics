package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BinarySearchTest {

    private static int referenceLowerBound(long[] a, long x) {
        int i = 0;
        while (i < a.length && a[i] < x) i++;
        return i;
    }

    private static int referenceUpperBound(long[] a, long x) {
        int i = 0;
        while (i < a.length && a[i] <= x) i++;
        return i;
    }

    @Test
    void lowerAndUpperBoundMatchALinearScan() {
        Random random = new Random(3);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] a = new long[random.nextInt(30)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(15);
            Arrays.sort(a);
            for (long x = -1; x <= 16; x++) {
                assertEquals(referenceLowerBound(a, x), BinarySearch.lowerBound(a, x));
                assertEquals(referenceUpperBound(a, x), BinarySearch.upperBound(a, x));
            }
        }
    }

    @Test
    void lowerBoundExampleFromTheTrace() {
        long[] a = {1, 3, 3, 5, 7, 7, 9, 11};
        assertEquals(4, BinarySearch.lowerBound(a, 7));
        assertEquals(6, BinarySearch.upperBound(a, 7));
        assertEquals(a.length, BinarySearch.lowerBound(a, 12));
        assertEquals(0, BinarySearch.lowerBound(a, 0));
    }

    @Test
    void firstTrueAndLastTrueFindTheBoundary() {
        for (long boundary = -20; boundary <= 20; boundary++) {
            long b = boundary;
            assertEquals(Math.clamp(b, -10, 11), BinarySearch.firstTrue(-10, 10, x -> x >= b));
            assertEquals(Math.clamp(b, -11, 10), BinarySearch.lastTrue(-10, 10, x -> x <= b));
        }
    }

    @Test
    void firstTrueWorksOnTheFull64BitRange() {
        assertEquals(123, BinarySearch.firstTrue(Long.MIN_VALUE, Long.MAX_VALUE - 1, x -> x >= 123));
        assertEquals(Long.MIN_VALUE, BinarySearch.firstTrue(Long.MIN_VALUE, Long.MAX_VALUE - 1, x -> true));
    }

    @Test
    void integerSquareRoot() {
        assertEquals(0, BinarySearch.integerSqrt(0));
        assertEquals(3, BinarySearch.integerSqrt(15));
        assertEquals(4, BinarySearch.integerSqrt(16));
        assertEquals(1_000_000_000L, BinarySearch.integerSqrt(1_000_000_000_000_000_000L));
        assertEquals(3_037_000_499L, BinarySearch.integerSqrt(Long.MAX_VALUE));
        for (long n = 0; n < 5000; n++) {
            long r = BinarySearch.integerSqrt(n);
            assertTrue(r * r <= n && (r + 1) * (r + 1) > n);
        }
    }

    @Test
    void bisectionOnRealNumbers() {
        assertTrue(Math.abs(BinarySearch.bisect(0, 2, x -> x * x >= 2) - Math.sqrt(2)) < 1e-12);
        assertTrue(Math.abs(BinarySearch.bisect(-10, 10, x -> x * x * x >= -27) + 3) < 1e-12);
    }

    @Test
    void factoryMachines() {
        assertEquals(8, BinarySearch.factoryMachines(new long[] {3, 2, 5}, 7));
        assertEquals(1_000_000_000L, BinarySearch.factoryMachines(new long[] {1}, 1_000_000_000L));
        assertEquals(1_000_000_000_000_000_000L, BinarySearch.factoryMachines(new long[] {1_000_000_000L}, 1_000_000_000L));
        Random random = new Random(21);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] machines = new long[1 + random.nextInt(4)];
            for (int i = 0; i < machines.length; i++) machines[i] = 1 + random.nextInt(6);
            long products = 1 + random.nextInt(20);
            long time = 0;
            while (true) {
                long made = 0;
                for (long t : machines) made += time / t;
                if (made >= products) break;
                time++;
            }
            assertEquals(time, BinarySearch.factoryMachines(machines, products));
        }
    }
}
