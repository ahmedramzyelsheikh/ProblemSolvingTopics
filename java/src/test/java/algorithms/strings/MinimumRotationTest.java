package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import org.junit.jupiter.api.Test;

class MinimumRotationTest {

    @Test
    void examples() {
        assertEquals(2, MinimumRotation.index("bbaaccaadd"));
        assertEquals("aaccaaddbb", MinimumRotation.canonical("bbaaccaadd"));
        assertEquals(0, MinimumRotation.index("abab"));
        assertEquals(1, MinimumRotation.index("baba"));
        assertEquals(0, MinimumRotation.index(""));
        assertTrue(MinimumRotation.areRotations("abcde", "cdeab"));
        assertFalse(MinimumRotation.areRotations("abcde", "abced"));
    }

    @Test
    void matchesTryingEveryRotation() {
        Random random = new Random(9101);
        for (int iteration = 0; iteration < 500; iteration++) {
            String s = randomString(random, 1 + random.nextInt(30), 1 + random.nextInt(3));
            int best = 0;
            String bestRotation = s;
            for (int r = 1; r < s.length(); r++) {
                String rotation = s.substring(r) + s.substring(0, r);
                if (rotation.compareTo(bestRotation) < 0) {
                    bestRotation = rotation;
                    best = r;
                }
            }
            assertEquals(best, MinimumRotation.index(s));
            assertEquals(bestRotation, MinimumRotation.canonical(s));
            int shift = random.nextInt(s.length());
            assertTrue(MinimumRotation.areRotations(s, s.substring(shift) + s.substring(0, shift)));
        }
    }
}
