package algorithms.gametheory;

import algorithms.gametheory.GameStates.Outcome;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class Misere {

    private Misere() {
    }

    /**
     * Misère Nim (whoever takes the last stone loses): with all heaps ≤ 1 the player to move wins exactly when the
     * number of 1-heaps is even; otherwise the normal rule (XOR ≠ 0) holds.
     */
    public static boolean nimFirstPlayerWins(long[] heaps) {
        long x = 0;
        long ones = 0;
        boolean big = false;
        for (long h : heaps) {
            x ^= h;
            if (h == 1) ones++;
            if (h > 1) big = true;
        }
        return big ? x != 0 : ones % 2 == 0;
    }

    /** Retrograde analysis under misère play: a position with no moves is a win for the player to move. */
    public static Outcome[] retrogradeAnalysis(List<List<Integer>> moves) {
        int n = moves.size();
        List<List<Integer>> back = new ArrayList<>();
        for (int v = 0; v < n; v++) back.add(new ArrayList<>());
        int[] remaining = new int[n];
        for (int v = 0; v < n; v++) {
            remaining[v] = moves.get(v).size();
            for (int u : moves.get(v)) back.get(u).add(v);
        }
        Outcome[] outcome = new Outcome[n];
        Arrays.fill(outcome, Outcome.DRAW);
        boolean[] decided = new boolean[n];
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int v = 0; v < n; v++) {
            if (remaining[v] != 0) continue;
            outcome[v] = Outcome.WIN;
            decided[v] = true;
            queue.add(v);
        }
        while (!queue.isEmpty()) {
            int v = queue.poll();
            for (int u : back.get(v)) {
                if (decided[u]) continue;
                if (outcome[v] == Outcome.LOSE) outcome[u] = Outcome.WIN;
                else if (--remaining[u] == 0) outcome[u] = Outcome.LOSE;
                else continue;
                decided[u] = true;
                queue.add(u);
            }
        }
        return outcome;
    }

    /** Misère subtraction game: win[i] for heap sizes 0 .. n (no move possible = win). */
    public static boolean[] subtractionGame(int n, int[] moves) {
        boolean[] win = new boolean[n + 1];
        for (int i = 0; i <= n; i++) {
            boolean anyMove = false;
            boolean wins = false;
            for (int m : moves) {
                if (m > i) continue;
                anyMove = true;
                if (!win[i - m]) wins = true;
            }
            win[i] = !anyMove || wins;
        }
        return win;
    }
}
