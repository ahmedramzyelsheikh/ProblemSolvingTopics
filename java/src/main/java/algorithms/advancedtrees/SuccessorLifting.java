package algorithms.advancedtrees;

public final class SuccessorLifting {

    private final int[][] jump;
    private final long maxSteps;

    public SuccessorLifting(int[] next, long maxSteps) {
        if (maxSteps < 0) throw new IllegalArgumentException("negative step bound");
        int levels = Math.max(1, 64 - Long.numberOfLeadingZeros(maxSteps));
        jump = new int[levels][];
        jump[0] = next.clone();
        for (int k = 1; k < levels; k++) {
            jump[k] = new int[next.length];
            for (int v = 0; v < next.length; v++) jump[k][v] = jump[k - 1][jump[k - 1][v]];
        }
        this.maxSteps = maxSteps;
    }

    public int jump(int v, long steps) {
        if (steps < 0 || steps > maxSteps) throw new IndexOutOfBoundsException("steps outside the prepared range");
        for (int j = 0; steps > 0; j++, steps >>= 1) {
            if ((steps & 1) == 1) v = jump[j][v];
        }
        return v;
    }
}
