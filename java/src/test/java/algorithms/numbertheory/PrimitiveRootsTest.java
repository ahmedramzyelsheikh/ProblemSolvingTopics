package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.HashSet;
import java.util.OptionalLong;
import java.util.Set;
import org.junit.jupiter.api.Test;

class PrimitiveRootsTest {

    @Test
    void multiplicativeOrder() {
        assertEquals(3, PrimitiveRoots.multiplicativeOrder(2, 7));
        assertEquals(6, PrimitiveRoots.multiplicativeOrder(3, 7));
        assertThrows(IllegalArgumentException.class, () -> PrimitiveRoots.multiplicativeOrder(6, 9));
        for (long m = 2; m <= 300; m++) {
            for (long a = 1; a < m; a++) {
                if (Gcd.of(a, m) != 1) continue;
                long order = 1;
                long value = a % m;
                while (value != 1 % m) {
                    value = value * a % m;
                    order++;
                }
                assertEquals(order, PrimitiveRoots.multiplicativeOrder(a, m));
            }
        }
    }

    @Test
    void primitiveRootsExistForOneTwoFourPrimePowersAndTwicePrimePowers() {
        assertEquals(OptionalLong.of(3), PrimitiveRoots.find(7));
        assertEquals(OptionalLong.of(3), PrimitiveRoots.find(998_244_353L));
        assertEquals(OptionalLong.of(5), PrimitiveRoots.find(1_000_000_007L));
        assertEquals(OptionalLong.empty(), PrimitiveRoots.find(8));
        assertEquals(OptionalLong.empty(), PrimitiveRoots.find(15));
        for (long m = 2; m <= 400; m++) {
            long phi = 0;
            for (long a = 1; a < m; a++) if (Gcd.of(a, m) == 1) phi++;
            long smallest = -1;
            for (long g = 1; g < m && smallest < 0; g++) {
                if (Gcd.of(g, m) != 1) continue;
                Set<Long> powers = new HashSet<>();
                long value = 1;
                for (long e = 0; e < phi; e++) {
                    powers.add(value);
                    value = value * g % m;
                }
                if (powers.size() == phi) smallest = g;
            }
            assertEquals(smallest >= 0, PrimitiveRoots.hasPrimitiveRoot(m));
            assertEquals(smallest >= 0 ? OptionalLong.of(smallest) : OptionalLong.empty(), PrimitiveRoots.find(m));
        }
    }
}
