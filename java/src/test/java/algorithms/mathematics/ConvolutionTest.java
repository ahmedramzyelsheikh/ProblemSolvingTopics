package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ConvolutionTest {

    @Test
    void fftMatchesNaive() {
        assertArrayEquals(new long[] {4, 13, 22, 15}, Convolution.multiplyFft(new long[] {1, 2, 3}, new long[] {4, 5}));
        assertEquals(0, Convolution.multiplyFft(new long[0], new long[] {1}).length);
        Random random = new Random(191);
        for (int iteration = 0; iteration < 100; iteration++) {
            long[] a = randomArray(random, 1 + random.nextInt(300), 1000);
            long[] b = randomArray(random, 1 + random.nextInt(300), 1000);
            assertArrayEquals(naive(a, b, Long.MAX_VALUE), Convolution.multiplyFft(a, b));
        }
    }

    @Test
    void nttMatchesNaive() {
        long mod = Convolution.NTT_MODULUS;
        assertArrayEquals(new long[] {4, 13, 22, 15}, Convolution.multiplyNtt(new long[] {1, 2, 3}, new long[] {4, 5}));
        Random random = new Random(192);
        for (int iteration = 0; iteration < 100; iteration++) {
            long[] a = randomArray(random, 1 + random.nextInt(300), mod);
            long[] b = randomArray(random, 1 + random.nextInt(300), mod);
            assertArrayEquals(naive(a, b, mod), Convolution.multiplyNtt(a, b));
        }
        long[] ones = new long[200_000];
        Arrays.fill(ones, 1);
        long[] product = Convolution.multiplyNtt(ones, ones);
        assertEquals(399_999, product.length);
        assertEquals(200_000, product[199_999]);
        assertEquals(1, product[0]);
    }

    private static long[] randomArray(Random random, int length, long bound) {
        long[] values = new long[length];
        for (int i = 0; i < length; i++) values[i] = Math.floorMod(random.nextLong(), bound);
        return values;
    }

    private static long[] naive(long[] a, long[] b, long mod) {
        long[] c = new long[a.length + b.length - 1];
        for (int i = 0; i < a.length; i++)
            for (int j = 0; j < b.length; j++) c[i + j] = (c[i + j] + a[i] * b[j] % mod) % mod;
        return c;
    }
}
