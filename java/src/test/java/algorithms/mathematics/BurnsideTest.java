package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.HashSet;
import java.util.Set;
import org.junit.jupiter.api.Test;

class BurnsideTest {

    private static final long MOD = 1_000_000_007L;

    @Test
    void necklacesAndBraceletsMatchOrbitEnumeration() {
        assertEquals(24, Burnside.countNecklaces(4, 3, MOD));
        assertEquals(21, Burnside.countBracelets(4, 3, MOD));
        assertEquals(14, Burnside.countNecklaces(6, 2, MOD));
        assertEquals(13, Burnside.countBracelets(6, 2, MOD));
        for (int n = 1; n <= 7; n++) {
            for (int colors = 1; colors <= 4; colors++) {
                if (colors == 4 && n > 6) continue;
                assertEquals(orbits(n, colors, false), Burnside.countNecklaces(n, colors, MOD));
                assertEquals(orbits(n, colors, true), Burnside.countBracelets(n, colors, MOD));
            }
        }
    }

    private static long orbits(int n, int colors, boolean reflections) {
        Set<String> seen = new HashSet<>();
        int total = (int) Math.pow(colors, n);
        for (int code = 0; code < total; code++) {
            int[] c = new int[n];
            int rest = code;
            for (int i = 0; i < n; i++) {
                c[i] = rest % colors;
                rest /= colors;
            }
            String best = null;
            for (int shift = 0; shift < n; shift++) {
                StringBuilder forward = new StringBuilder();
                StringBuilder backward = new StringBuilder();
                for (int i = 0; i < n; i++) {
                    forward.append(c[(i + shift) % n]);
                    backward.append(c[(n - 1 - i + shift) % n]);
                }
                if (best == null || forward.toString().compareTo(best) < 0) best = forward.toString();
                if (reflections && backward.toString().compareTo(best) < 0) best = backward.toString();
            }
            seen.add(best);
        }
        return seen.size();
    }
}
