package algorithms.gametheory;

public final class Nim {

    private Nim() {
    }

    /** XOR of the heap sizes; the player to move wins exactly when it is non-zero (Bouton). */
    public static long nimSum(long[] heaps) {
        long x = 0;
        for (long h : heaps) x ^= h;
        return x;
    }

    public static boolean firstPlayerWins(long[] heaps) {
        return nimSum(heaps) != 0;
    }

    /** A winning move {heap index, new size} that makes the XOR zero, or null in a losing position. */
    public static long[] winningMove(long[] heaps) {
        long x = nimSum(heaps);
        if (x == 0) return null;
        for (int i = 0; i < heaps.length; i++) {
            long target = heaps[i] ^ x;
            if (target < heaps[i]) return new long[] {i, target};
        }
        return null;
    }

    /** Staircase Nim (stair 1 is out of play): Nim on the even stairs, 1-based. */
    public static boolean staircaseFirstPlayerWins(long[] stairs) {
        long x = 0;
        for (int i = 1; i < stairs.length; i += 2) x ^= stairs[i];
        return x != 0;
    }
}
