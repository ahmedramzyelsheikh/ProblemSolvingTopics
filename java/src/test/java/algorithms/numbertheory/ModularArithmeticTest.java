package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.OptionalLong;
import org.junit.jupiter.api.Test;

class ModularArithmeticTest {

    @Test
    void binaryExponentiationAndModularInverses() {
        long mod = 1_000_000_007L;
        assertEquals(1024, ModularArithmetic.modPow(2, 10, mod));
        assertEquals(0, ModularArithmetic.modPow(2, 0, 1));
        assertEquals(6, ModularArithmetic.modPow(-2, 3, 7));
        assertEquals(ModularArithmetic.modPow(3, 1_000_000_000_000_000_000L % (mod - 1), mod),
                ModularArithmetic.modPow(3, 1_000_000_000_000_000_000L, mod));
        assertEquals(ModularArithmetic.mulMod(999_999_999_988L, 999_999_999_988L, 999_999_999_989L), 1);
        for (long b = 0; b < 20; b++) {
            for (long e = 0; e < 20; e++) {
                long expected = 1 % 13;
                for (int k = 0; k < e; k++) expected = expected * b % 13;
                assertEquals(expected, ModularArithmetic.modPow(b, e, 13));
            }
        }
        assertEquals(OptionalLong.of(4), ModularArithmetic.modInverse(3, 11));
        assertFalse(ModularArithmetic.modInverse(6, 9).isPresent());
        for (long m = 1; m <= 60; m++) {
            for (long a = 0; a < m; a++) {
                OptionalLong inverse = ModularArithmetic.modInverse(a, m);
                assertEquals(Gcd.of(a, m) == 1, inverse.isPresent());
                if (inverse.isPresent()) assertEquals(1 % m, a * inverse.getAsLong() % m);
            }
        }
        assertEquals(500_000_004, ModularArithmetic.modInversePrime(2, mod));
        assertThrows(ArithmeticException.class, () -> ModularArithmetic.modInversePrime(mod, mod));
        long[] table = ModularArithmetic.inversesUpTo(100_000, mod);
        for (int i = 1; i <= 100_000; i++) assertEquals(1, table[i] * i % mod);
    }
}
