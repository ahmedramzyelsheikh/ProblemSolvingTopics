package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.math.BigInteger;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GcdTest {

    private static long reference(long a, long b) {
        return BigInteger.valueOf(a).gcd(BigInteger.valueOf(b)).longValue();
    }

    @Test
    void gcdAndLcm() {
        assertEquals(6, Gcd.of(12, 18));
        assertEquals(6, Gcd.of(-12, 18));
        assertEquals(7, Gcd.of(0, 7));
        assertEquals(0, Gcd.of(0, 0));
        assertEquals(12, Gcd.lcm(4, 6));
        assertEquals(0, Gcd.lcm(0, 5));
        assertEquals(1_000_000_007L * 998_244_353L, Gcd.lcm(1_000_000_007L, 998_244_353L));
        assertThrows(ArithmeticException.class, () -> Gcd.lcm(4_000_000_000_000_000_000L, 3));
        Random random = new Random(121);
        for (int iteration = 0; iteration < 2000; iteration++) {
            long a = random.nextInt(2_000_001) - 1_000_000;
            long b = random.nextInt(2_000_001) - 1_000_000;
            assertEquals(reference(a, b), Gcd.of(a, b));
        }
    }

    @Test
    void extendedEuclidGivesBezoutCoefficients() {
        Random random = new Random(122);
        for (int iteration = 0; iteration < 2000; iteration++) {
            long a = random.nextInt(2001) - 1000;
            long b = random.nextInt(2001) - 1000;
            Gcd.Extended e = Gcd.extended(a, b);
            assertEquals(reference(a, b), e.g());
            assertEquals(e.g(), a * e.x() + b * e.y());
        }
    }

    @Test
    void linearDiophantineEquations() {
        Optional<Gcd.DiophantineSolution> solution = Gcd.solveLinearDiophantine(6, 9, 15);
        assertTrue(solution.isPresent());
        assertEquals(15, 6 * solution.get().x() + 9 * solution.get().y());
        assertFalse(Gcd.solveLinearDiophantine(6, 9, 10).isPresent());
        assertFalse(Gcd.solveLinearDiophantine(0, 0, 3).isPresent());
        Random random = new Random(123);
        for (int iteration = 0; iteration < 500; iteration++) {
            long a = random.nextInt(41) - 20;
            long b = random.nextInt(41) - 20;
            long c = random.nextInt(201) - 100;
            boolean exists = false;
            for (long x = -200; x <= 200 && !exists; x++)
                for (long y = -200; y <= 200 && !exists; y++) exists = a * x + b * y == c;
            Optional<Gcd.DiophantineSolution> result = Gcd.solveLinearDiophantine(a, b, c);
            assertEquals(exists, result.isPresent());
            if (result.isPresent()) {
                Gcd.DiophantineSolution s = result.get();
                for (long t = -3; t <= 3; t++) assertEquals(c, a * (s.x() + t * s.stepX()) + b * (s.y() + t * s.stepY()));
            }
        }
    }
}
