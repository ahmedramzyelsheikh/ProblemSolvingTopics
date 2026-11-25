package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.OptionalLong;
import org.junit.jupiter.api.Test;

class DiscreteLogTest {

    @Test
    void babyStepGiantStepFindsTheSmallestExponent() {
        assertEquals(OptionalLong.of(0), DiscreteLog.solve(2, 1, 5));
        assertEquals(OptionalLong.of(3), DiscreteLog.solve(2, 3, 5));
        assertEquals(OptionalLong.of(4), DiscreteLog.solve(3, 13, 17));
        assertEquals(OptionalLong.empty(), DiscreteLog.solve(4, 3, 7));
        assertEquals(OptionalLong.of(0), DiscreteLog.solve(5, 0, 1));
        assertEquals(OptionalLong.of(3), DiscreteLog.solve(2, 0, 8));
        assertEquals(OptionalLong.of(0), DiscreteLog.solve(6, 1, 9));
        assertEquals(OptionalLong.empty(), DiscreteLog.solve(6, 2, 9));
        long p = 1_000_000_007L;
        long target = ModularArithmetic.modPow(5, 123_456_789, p);
        OptionalLong found = DiscreteLog.solve(5, target, p);
        assertTrue(found.isPresent());
        assertEquals(target, ModularArithmetic.modPow(5, found.getAsLong(), p));
        for (long m = 1; m <= 60; m++) {
            for (long a = 0; a < m; a++) {
                for (long b = 0; b < m; b++) {
                    OptionalLong expected = OptionalLong.empty();
                    long value = 1 % m;
                    for (long e = 0; e <= 2 * m; e++) {
                        if (value == b) {
                            expected = OptionalLong.of(e);
                            break;
                        }
                        value = value * a % m;
                    }
                    assertEquals(expected, DiscreteLog.solve(a, b, m));
                }
            }
        }
    }
}
