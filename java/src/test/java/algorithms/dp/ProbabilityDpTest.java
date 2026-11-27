package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import org.junit.jupiter.api.Test;

class ProbabilityDpTest {

    private static final double EPS = 1e-9;
    private double[] distribution;
    private double total;

    private void roll(int left, int sum, double p) {
        if (left == 0) {
            distribution[sum] += p;
            return;
        }
        for (int face = 1; face <= 6; face++) roll(left - 1, sum + face, p / 6.0);
    }

    private void pick(int left, int best, int k) {
        if (left == 0) {
            total += best;
            return;
        }
        for (int x = 1; x <= k; x++) pick(left - 1, Math.max(best, x), k);
    }

    private static double walk(int sum, double p, int rolls, int target, int sides) {
        if (sum >= target) return p * rolls;
        double result = 0.0;
        for (int face = 1; face <= sides; face++) result += walk(sum + face, p / sides, rolls + 1, target, sides);
        return result;
    }

    @Test
    void probabilitiesAndExpectationsMatchEnumeration() {
        assertEquals(7.0 / 36.0, ProbabilityDp.diceProbability(2, 9, 10), EPS);
        assertEquals(1.0, ProbabilityDp.diceProbability(0, 0, 0), EPS);
        assertEquals(22.0 / 9.0, ProbabilityDp.expectedMaximum(2, 3), EPS);
        assertEquals(1.5, ProbabilityDp.expectedRollsToReach(2, 2), EPS);
        assertEquals(10.0, ProbabilityDp.expectedRollsToReach(10, 1), EPS);
        for (int dice = 0; dice <= 4; dice++) {
            distribution = new double[25];
            roll(dice, 0, 1.0);
            for (int lo = 0; lo <= 24; lo += 3) {
                for (int hi = lo; hi <= 24; hi += 4) {
                    double expected = 0.0;
                    for (int s = lo; s <= hi; s++) expected += distribution[s];
                    assertEquals(expected, ProbabilityDp.diceProbability(dice, lo, hi), EPS);
                }
            }
        }
        for (int draws = 1; draws <= 4; draws++) {
            for (int k = 1; k <= 5; k++) {
                total = 0.0;
                pick(draws, 0, k);
                assertEquals(total / Math.pow(k, draws), ProbabilityDp.expectedMaximum(draws, k), EPS);
            }
        }
        for (int target = 0; target <= 9; target++) {
            for (int sides = 1; sides <= 4; sides++) {
                assertEquals(walk(0, 1.0, 0, target, sides), ProbabilityDp.expectedRollsToReach(target, sides), EPS);
            }
        }
    }
}
