package algorithms.foundations;

import static algorithms.foundations.IntegerArithmetic.addMod;
import static algorithms.foundations.IntegerArithmetic.addOverflows;
import static algorithms.foundations.IntegerArithmetic.ceilDiv;
import static algorithms.foundations.IntegerArithmetic.floorDiv;
import static algorithms.foundations.IntegerArithmetic.midpoint;
import static algorithms.foundations.IntegerArithmetic.mulMod;
import static algorithms.foundations.IntegerArithmetic.mulOverflows;
import static algorithms.foundations.IntegerArithmetic.normalizeMod;
import static algorithms.foundations.IntegerArithmetic.subMod;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

class IntegerArithmeticTest {

    @Test
    void floorAndCeilDivision() {
        long[][] cases = {{7, 2, 3, 4}, {-7, 2, -4, -3}, {7, -2, -4, -3}, {-7, -2, 3, 4}, {-6, 2, -3, -3}, {6, 3, 2, 2}};
        for (long[] c : cases) {
            assertEquals(c[2], floorDiv(c[0], c[1]));
            assertEquals(c[3], ceilDiv(c[0], c[1]));
        }
    }

    @Test
    void theatreSquareNeeds64Bits() {
        assertEquals(1_000_000_000_000_000_000L, ceilDiv(1_000_000_000L, 1) * ceilDiv(1_000_000_000L, 1));
    }

    @Test
    void midpointNeverOverflows() {
        assertEquals(5, midpoint(2, 9));
        assertEquals(-6, midpoint(-9, -2));
        assertEquals(Long.MAX_VALUE - 1, midpoint(Long.MAX_VALUE, Long.MAX_VALUE - 2));
        assertEquals(-1, midpoint(Long.MIN_VALUE, Long.MAX_VALUE));
        assertEquals(Long.MIN_VALUE, midpoint(Long.MIN_VALUE, Long.MIN_VALUE));
    }

    @Test
    void modularHelpersStayInRange() {
        long mod = 1_000_000_007L;
        assertEquals(mod - 1, normalizeMod(-1, mod));
        assertEquals(0, normalizeMod(-mod, mod));
        assertEquals(5, normalizeMod(3 * mod + 5, mod));
        assertEquals(mod - 2, addMod(mod - 1, mod - 1, mod));
        assertEquals(mod - 2, subMod(3, 5, mod));
        assertEquals(1, mulMod(mod - 1, mod - 1, mod));
        long big = 1_000_000_000_000_000_003L;
        assertEquals(1, mulMod(big - 1, big - 1, big));
    }

    @Test
    void overflowDetection() {
        assertTrue(addOverflows(Long.MAX_VALUE, 1));
        assertTrue(addOverflows(Long.MIN_VALUE, -1));
        assertFalse(addOverflows(Long.MAX_VALUE, -1));
        assertTrue(mulOverflows(3_037_000_500L, 3_037_000_500L));
        assertFalse(mulOverflows(3_037_000_499L, 3_037_000_499L));
        assertTrue(mulOverflows(Long.MIN_VALUE, -1));
    }
}
