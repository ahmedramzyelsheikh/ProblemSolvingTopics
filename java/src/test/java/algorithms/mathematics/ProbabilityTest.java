package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertEquals;

import org.junit.jupiter.api.Test;

class ProbabilityTest {

    private static final double EPS = 1e-9;

    @Test
    void fractionsModuloAPrime() {
        long mod = 998_244_353L;
        assertEquals(499_122_177L, Probability.fractionMod(1, 2, mod));
        assertEquals(mod - 1, Probability.fractionMod(-1, 3, mod) * 3 % mod);
    }

    @Test
    void couponCollector() {
        assertEquals(1.0, Probability.couponCollectorExpected(1), EPS);
        assertEquals(3.0, Probability.couponCollectorExpected(2), EPS);
        assertEquals(14.7, Probability.couponCollectorExpected(6), EPS);
        long mod = 1_000_000_007L;
        assertEquals(3, Probability.couponCollectorMod(2, mod));
        assertEquals(Probability.fractionMod(147, 10, mod), Probability.couponCollectorMod(6, mod));
    }

    @Test
    void expectedMaximumMatchesEnumeration() {
        assertEquals(3.5, Probability.expectedMaximumOfDice(6, 1), EPS);
        assertEquals(161.0 / 36.0, Probability.expectedMaximumOfDice(6, 2), EPS);
        for (int faces = 1; faces <= 6; faces++) {
            for (int dice = 1; dice <= 4; dice++) {
                int outcomes = (int) Math.pow(faces, dice);
                double total = 0;
                for (int code = 0; code < outcomes; code++) {
                    int rest = code;
                    int best = 0;
                    for (int d = 0; d < dice; d++) {
                        best = Math.max(best, rest % faces + 1);
                        rest /= faces;
                    }
                    total += best;
                }
                assertEquals(total / outcomes, Probability.expectedMaximumOfDice(faces, dice), EPS);
            }
        }
    }

    @Test
    void expectedInversions() {
        for (int n = 0; n <= 7; n++) {
            long[] totals = new long[2];
            walk(new int[n], new boolean[n], 0, totals);
            assertEquals((double) totals[0] / totals[1], Probability.expectedInversions(n), EPS);
        }
    }

    private static void walk(int[] p, boolean[] used, int position, long[] totals) {
        int n = p.length;
        if (position == n) {
            totals[1]++;
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j < n; j++)
                    if (p[i] > p[j]) totals[0]++;
            return;
        }
        for (int v = 0; v < n; v++) {
            if (used[v]) continue;
            used[v] = true;
            p[position] = v;
            walk(p, used, position + 1, totals);
            used[v] = false;
        }
    }
}
