package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.function.DoubleUnaryOperator;
import java.util.function.LongUnaryOperator;
import org.junit.jupiter.api.Test;

class TernarySearchTest {

    @Test
    void integerTernarySearchOnAParabola() {
        LongUnaryOperator f = x -> (x - 37) * (x - 37) + 5;
        assertEquals(37, TernarySearch.minInt(-1000, 1000, f));
        assertEquals(37, TernarySearch.minIntThirds(-1000, 1000, f));
        assertEquals(37, TernarySearch.minInt(37, 37, f));
        assertEquals(40, TernarySearch.minInt(40, 90, f));
        assertEquals(10, TernarySearch.minInt(-90, 10, f));
    }

    @Test
    void integerTernarySearchReturnsTheFirstPointOfAFlatMinimum() {
        LongUnaryOperator f = x -> Math.max(Math.abs(x - 10), 3);
        assertEquals(7, TernarySearch.minInt(-100, 100, f));
        assertEquals(3, f.applyAsLong(TernarySearch.minIntThirds(-100, 100, f)));
    }

    @Test
    void integerTernarySearchMatchesBruteForceOnSumsOfDistances() {
        Random random = new Random(17);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] points = new long[1 + random.nextInt(8)];
            for (int i = 0; i < points.length; i++) points[i] = random.nextInt(41) - 20;
            LongUnaryOperator f = x -> {
                long sum = 0;
                for (long p : points) sum += Math.abs(p - x);
                return sum;
            };
            long best = Long.MAX_VALUE;
            for (long x = -25; x <= 25; x++) best = Math.min(best, f.applyAsLong(x));
            assertEquals(best, f.applyAsLong(TernarySearch.minInt(-25, 25, f)));
            assertEquals(best, f.applyAsLong(TernarySearch.minIntThirds(-25, 25, f)));
        }
    }

    @Test
    void realTernarySearchAndGoldenSection() {
        DoubleUnaryOperator f = x -> (x - Math.PI) * (x - Math.PI) + 1;
        assertTrue(Math.abs(TernarySearch.minReal(-10, 10, f) - Math.PI) < 1e-6);
        assertTrue(Math.abs(TernarySearch.goldenSectionMin(-10, 10, f) - Math.PI) < 1e-6);
        DoubleUnaryOperator g = x -> Math.abs(x + 2.5) + Math.abs(x - 1.5);
        assertEquals(4.0, g.applyAsDouble(TernarySearch.minReal(-100, 100, g)), 1e-9);
        DoubleUnaryOperator h = x -> Math.exp(x) - 2 * x;
        assertTrue(Math.abs(TernarySearch.goldenSectionMin(-5, 5, h) - Math.log(2)) < 1e-6);
    }
}
