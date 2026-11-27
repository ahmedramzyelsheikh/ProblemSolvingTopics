package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import org.junit.jupiter.api.Test;

class DigitDpTest {

    private static int digitSum(long x) {
        int s = 0;
        for (; x > 0; x /= 10) s += (int) (x % 10);
        return s;
    }

    private static boolean noAdjacentEqual(long x) {
        String s = Long.toString(x);
        for (int i = 1; i < s.length(); i++) if (s.charAt(i) == s.charAt(i - 1)) return false;
        return true;
    }

    @Test
    void countsMatchEnumeration() {
        assertEquals(171, DigitDp.countNoAdjacentEqual(123, 321));
        assertEquals(1, DigitDp.countNoAdjacentEqual(0, 0));
        assertEquals(3, DigitDp.countDigitSum(100, 1));
        assertEquals(51, DigitDp.totalDigitSum(12));
        assertTrue(DigitDp.countNoAdjacentEqual(0, 1_000_000_000_000_000_000L) > 0);
        long ok = 0;
        long sum = 0;
        for (long x = 0; x <= 3000; x++) {
            if (noAdjacentEqual(x)) ok++;
            sum += digitSum(x);
            assertEquals(ok, DigitDp.countNoAdjacentEqual(0, x));
            assertEquals(sum, DigitDp.totalDigitSum(x));
        }
        Random random = new Random(1003);
        for (int iteration = 0; iteration < 200; iteration++) {
            long lo = random.nextInt(5000);
            long hi = lo + random.nextInt(5000);
            int s = random.nextInt(30);
            long good = 0;
            long withSum = 0;
            for (long x = lo; x <= hi; x++) if (noAdjacentEqual(x)) good++;
            for (long x = 0; x <= hi; x++) if (digitSum(x) == s) withSum++;
            assertEquals(good, DigitDp.countNoAdjacentEqual(lo, hi));
            assertEquals(withSum, DigitDp.countDigitSum(hi, s));
        }
    }
}
