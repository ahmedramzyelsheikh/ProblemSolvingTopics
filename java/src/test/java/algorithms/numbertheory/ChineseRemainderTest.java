package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.numbertheory.ChineseRemainder.Congruence;
import java.util.ArrayList;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ChineseRemainderTest {

    @Test
    void chineseRemainderTheorem() {
        assertEquals(Optional.of(new Congruence(23, 105)),
                ChineseRemainder.solve(List.of(new Congruence(2, 3), new Congruence(3, 5), new Congruence(2, 7))));
        assertFalse(ChineseRemainder.solve(List.of(new Congruence(1, 4), new Congruence(2, 6))).isPresent());
        assertEquals(Optional.of(new Congruence(11, 12)), ChineseRemainder.solve(List.of(new Congruence(3, 4), new Congruence(5, 6))));
        assertEquals(Optional.of(new Congruence(0, 1)), ChineseRemainder.solve(List.of()));
        Optional<Congruence> big = ChineseRemainder.solve(List.of(new Congruence(1, 1_000_000_007L), new Congruence(2, 998_244_353L)));
        assertTrue(big.isPresent());
        assertEquals(1, big.get().remainder() % 1_000_000_007L);
        assertEquals(2, big.get().remainder() % 998_244_353L);
        Random random = new Random(124);
        for (int iteration = 0; iteration < 500; iteration++) {
            List<Congruence> system = new ArrayList<>();
            long product = 1;
            for (int k = 1 + random.nextInt(3); k > 0; k--) {
                Congruence c = new Congruence(random.nextInt(30) - 10, 1 + random.nextInt(12));
                system.add(c);
                product *= c.modulus();
            }
            long first = -1;
            for (long x = 0; x < product && first < 0; x++) {
                boolean ok = true;
                for (Congruence c : system) ok &= Math.floorMod(x - c.remainder(), c.modulus()) == 0;
                if (ok) first = x;
            }
            Optional<Congruence> result = ChineseRemainder.solve(system);
            assertEquals(first >= 0, result.isPresent());
            if (result.isPresent()) {
                assertEquals(first, result.get().remainder());
                long l = 1;
                for (Congruence c : system) l = Gcd.lcm(l, c.modulus());
                assertEquals(l, result.get().modulus());
            }
        }
    }
}
