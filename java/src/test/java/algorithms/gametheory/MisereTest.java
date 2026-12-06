package algorithms.gametheory;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.gametheory.GameStates.Outcome;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.stream.IntStream;
import org.junit.jupiter.api.Test;

class MisereTest {

    private final Map<String, Boolean> memo = new HashMap<>();

    private boolean bruteNim(long[] heaps) {
        String key = Arrays.toString(heaps);
        Boolean known = memo.get(key);
        if (known != null) return known;
        boolean anyMove = false;
        boolean win = false;
        for (int i = 0; i < heaps.length && !win; i++) {
            for (long take = 1; take <= heaps[i] && !win; take++) {
                anyMove = true;
                long[] next = heaps.clone();
                next[i] -= take;
                win = !bruteNim(next);
            }
        }
        boolean result = !anyMove || win;
        memo.put(key, result);
        return result;
    }

    private static boolean bruteSubtraction(int n, int[] moves) {
        boolean anyMove = false;
        for (int m : moves) {
            if (m > n) continue;
            anyMove = true;
            if (!bruteSubtraction(n - m, moves)) return true;
        }
        return !anyMove;
    }

    private static Outcome[] fixedPoint(List<List<Integer>> moves) {
        Outcome[] value = new Outcome[moves.size()];
        for (int v = 0; v < moves.size(); v++) value[v] = moves.get(v).isEmpty() ? Outcome.WIN : Outcome.DRAW;
        boolean changed = true;
        while (changed) {
            changed = false;
            for (int v = 0; v < moves.size(); v++) {
                if (value[v] != Outcome.DRAW) continue;
                boolean anyLose = false;
                boolean allWin = true;
                for (int u : moves.get(v)) {
                    anyLose |= value[u] == Outcome.LOSE;
                    allWin &= value[u] == Outcome.WIN;
                }
                if (anyLose) value[v] = Outcome.WIN;
                else if (allWin) value[v] = Outcome.LOSE;
                changed |= value[v] != Outcome.DRAW;
            }
        }
        return value;
    }

    @Test
    void misereNim() {
        assertTrue(Misere.nimFirstPlayerWins(new long[] {1, 1}));
        assertFalse(Misere.nimFirstPlayerWins(new long[] {1, 1, 1}));
        assertFalse(Misere.nimFirstPlayerWins(new long[] {2, 2}));
        Random random = new Random(13301);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] heaps = new long[1 + random.nextInt(4)];
            for (int i = 0; i < heaps.length; i++) heaps[i] = random.nextInt(5);
            assertEquals(bruteNim(heaps), Misere.nimFirstPlayerWins(heaps));
        }
    }

    @Test
    void subtractionGamesAndRetrograde() {
        Random random = new Random(13302);
        for (int iteration = 0; iteration < 100; iteration++) {
            int[] moves = IntStream.rangeClosed(1, 5).filter(m -> random.nextBoolean()).toArray();
            boolean[] win = Misere.subtractionGame(18, moves);
            for (int i = 0; i <= 18; i++) assertEquals(bruteSubtraction(i, moves), win[i]);
        }
        for (int iteration = 0; iteration < 500; iteration++) {
            int n = 1 + random.nextInt(12);
            List<List<Integer>> moves = new ArrayList<>();
            for (int v = 0; v < n; v++) moves.add(new ArrayList<>());
            int m = random.nextInt(25);
            for (int i = 0; i < m; i++) moves.get(random.nextInt(n)).add(random.nextInt(n));
            assertArrayEquals(fixedPoint(moves), Misere.retrogradeAnalysis(moves));
        }
    }
}
