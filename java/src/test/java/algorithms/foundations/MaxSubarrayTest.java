package algorithms.foundations;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MaxSubarrayTest {

    @Test
    void classicExample() {
        long[] a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
        assertEquals(6, MaxSubarray.cubic(a));
        assertEquals(6, MaxSubarray.quadratic(a));
        assertEquals(6, MaxSubarray.divideAndConquer(a));
        assertEquals(6, MaxSubarray.kadane(a));
        assertEquals(new MaxSubarray.Result(6, 3, 6), MaxSubarray.kadaneRange(a));
    }

    @Test
    void allNegativePicksTheLargestElement() {
        long[] a = {-8, -3, -6, -2, -5, -4};
        assertEquals(-2, MaxSubarray.kadane(a));
        assertEquals(-2, MaxSubarray.divideAndConquer(a));
        assertEquals(new MaxSubarray.Result(-2, 3, 3), MaxSubarray.kadaneRange(a));
    }

    @Test
    void largeSumsNeed64Bits() {
        long[] a = new long[200_000];
        Arrays.fill(a, 1_000_000_000L);
        assertEquals(200_000_000_000_000L, MaxSubarray.kadane(a));
    }

    @Test
    void emptyInputIsRejected() {
        assertThrows(IllegalArgumentException.class, () -> MaxSubarray.kadane(new long[0]));
    }

    @Test
    void allAlgorithmsAgreeOnRandomArrays() {
        Random random = new Random(2026);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] a = new long[1 + random.nextInt(30)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(41) - 20;
            long expected = MaxSubarray.cubic(a);
            assertEquals(expected, MaxSubarray.quadratic(a));
            assertEquals(expected, MaxSubarray.divideAndConquer(a));
            assertEquals(expected, MaxSubarray.kadane(a));
            MaxSubarray.Result range = MaxSubarray.kadaneRange(a);
            assertEquals(expected, range.sum());
            assertEquals(expected, Arrays.stream(a, range.left(), range.right() + 1).sum());
        }
    }
}
