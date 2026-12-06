package algorithms.gametheory;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class GameStates {

    /** The value of a position for the player to move. */
    public enum Outcome { LOSE, WIN, DRAW }

    private GameStates() {
    }

    /** Subtraction game: win[i] = the player to move from i wins (who cannot move loses). */
    public static boolean[] subtractionGame(int n, int[] moves) {
        boolean[] win = new boolean[n + 1];
        for (int i = 0; i <= n; i++) {
            for (int m : moves) {
                if (m <= i && !win[i - m]) {
                    win[i] = true;
                    break;
                }
            }
        }
        return win;
    }

    /**
     * Retrograde analysis of a game graph (cycles allowed): a position with no moves is lost; win if some move reaches a
     * lost position, lose if every move reaches a won one; undecided positions are draws. O(V + E).
     */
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
            outcome[v] = Outcome.LOSE;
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
}
