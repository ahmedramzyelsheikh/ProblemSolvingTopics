package algorithms.dp;

public final class ProbabilityDp {

    private ProbabilityDp() {
    }

    public static double diceProbability(int dice, int lo, int hi) {
        if (dice < 0) throw new IllegalArgumentException("negative number of dice");
        double[] probability = new double[6 * dice + 1];
        probability[0] = 1.0;
        for (int round = 1; round <= dice; round++) {
            double[] next = new double[probability.length];
            for (int s = 0; s <= 6 * (round - 1); s++) {
                if (probability[s] == 0.0) continue;
                for (int face = 1; face <= 6; face++) next[s + face] += probability[s] / 6.0;
            }
            probability = next;
        }
        double total = 0.0;
        for (int s = Math.max(lo, 0); s <= hi && s <= 6 * dice; s++) total += probability[s];
        return total;
    }

    public static double expectedMaximum(int draws, int k) {
        if (draws < 1 || k < 1) throw new IllegalArgumentException("need at least one draw and one value");
        double expected = 0.0;
        for (int x = 1; x <= k; x++) expected += x * (Math.pow((double) x / k, draws) - Math.pow((double) (x - 1) / k, draws));
        return expected;
    }

    public static double expectedRollsToReach(int target, int sides) {
        if (target < 0 || sides < 1) throw new IllegalArgumentException("invalid target or die");
        double[] expected = new double[target + sides + 1];
        double window = 0.0;
        for (int s = target - 1; s >= 0; s--) {
            window += expected[s + 1] - expected[s + 1 + sides];
            expected[s] = 1.0 + window / sides;
        }
        return expected[0];
    }
}
